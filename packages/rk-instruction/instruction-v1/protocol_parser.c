/**
* Copyright (C) 2022-2023 RockEnergy Technology
* NULL
* Authors:wei_Fang <fanghm@rockenergy.cn>
* creat time:2025/07/21 13:24:45
*/
#include "protocol_parser.h"
#include <string.h>

/**
 * @brief  CRC16 MODBUS 标准算法
 */
static uint16_t crc16_modbus(const uint8_t *data, uint16_t len)
{
    uint16_t crc = 0xFFFF;
    for (uint16_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (uint8_t j = 0; j < 8; j++) {
            if (crc & 0x0001)
                crc = (crc >> 1) ^ 0xA001;
            else
                crc >>= 1;
        }
    }
    return crc;
}

/**
 * @brief  解析串口协议帧（粘包、拆包、CRC校验处理）
 */
rt_err_t protocol_parse_frame(const uint8_t *buffer, uint16_t buffer_len,
                              ProtocolFrame *frame_out, uint16_t *consumed_len)
{
    *consumed_len = 0;

    if (buffer_len < PROTOCOL_MIN_FRAME_LEN){
        rt_kprintf("Buffer too short for protocol frame.\n");
        return -RT_EEMPTY;
    }
        

    // 查找帧头
    uint16_t i = 0;
    while ((i + 3 < buffer_len) &&
           !(buffer[i] == PROTOCOL_HEADER_1 && buffer[i + 1] == PROTOCOL_HEADER_2)) {
        i++;
    }

    if (i + 3 >= buffer_len){
        rt_kprintf("No valid protocol header found.\n");
        return -RT_EEMPTY;
    }

    uint8_t len = buffer[i + 2];                // 帧体长度
    uint16_t total_len = 2 + 1 + len + 2 + 1;   // 头2 + len1 + 内容len + CRC2 + 尾1

    if ((i + total_len) > buffer_len){
        rt_kprintf("Not enough data for complete frame. Expected %d, got %d.\n", total_len, buffer_len - i);
        return -RT_EEMPTY;
    }

    // 帧尾校验
    if (buffer[i + total_len - 1] != PROTOCOL_TAIL){
        rt_kprintf("Invalid protocol tail byte: 0x%02X\n", buffer[i + total_len - 1]);
        return -RT_ERROR;
    }

    // CRC 校验
    uint16_t crc_received = buffer[i + total_len - 3] | (buffer[i + total_len - 2] << 8);
    uint16_t crc_calculated = crc16_modbus(&buffer[i + 3], len);
    if (crc_received != crc_calculated){
        rt_kprintf("CRC mismatch: received 0x%04X, calculated 0x%04X\n", crc_received, crc_calculated);
        return -RT_ERROR;
    }

    // 拷贝结构体内容
    const uint8_t *p = &buffer[i + 3];
    frame_out->op          = (OperationType)p[0];
    frame_out->target_type = p[1];
    frame_out->target_id   = p[2];
    frame_out->attribute   = p[3];
    frame_out->data_len    = p[4];

    if (frame_out->data_len > PROTOCOL_MAX_DATA_LEN)
        return -RT_ERROR;

    memcpy(frame_out->data, &p[5], frame_out->data_len);
    *consumed_len = total_len;

    return RT_EOK;
}

/**
 * @brief  构建协议帧为原始数据流
 */
rt_err_t protocol_build_frame(const ProtocolFrame *frame, uint8_t *out_buf, uint16_t *out_len)
{
    if (frame->data_len > PROTOCOL_MAX_DATA_LEN)
        return -RT_ERROR;

    uint8_t len = 1 + 1 + 1 + 1 + 1 + frame->data_len;  // op + type + id + attr + datalen + data

    uint8_t *p = out_buf;
    // rt_kprintf("p addr:%p\n", p);
    rt_thread_mdelay(100); 
    *p++ = PROTOCOL_HEADER_1;
    *p++ = PROTOCOL_HEADER_2;
    *p++ = len;

    *p++ = frame->op;
    *p++ = frame->target_type;
    *p++ = frame->target_id;
    *p++ = frame->attribute;
    *p++ = frame->data_len;

    memcpy(p, frame->data, frame->data_len);
    p += frame->data_len;

    uint16_t crc = 0xffff;
    crc = crc16_modbus(&out_buf[3], len);
    *p++ = crc & 0xFF;
    *p++ = (crc >> 8) & 0xFF;

    *p++ = PROTOCOL_TAIL;

    rt_thread_mdelay(100);
    *out_len = p - out_buf;
    return RT_EOK;
}

