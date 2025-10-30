// /**
// * Copyright (C) 2022-2023 RockEnergy Technology
// * NULL
// * Authors:wei_Fang <fanghm@rockenergy.cn>
// * creat time:2025/05/06 11:25:17
// */
// #include "rk_fp.h"
// #include "ui.h"
// #ifdef KERNEL_RTTHREAD
// #include <rtdevice.h>
// #include <dfs_fs.h>
// #include <ulog.h>
// #endif


// #define UART_NAME RK_UART_ID

// /* 协议常量定义 */
// #define FRAME_HEADER_HIGH  0xFA
// #define FRAME_HEADER_LOW   0xAF
// #define FRAME_TAIL         0x8E
// #define BASE_FRAME_LEN     7   // 基础帧长度(帧头+帧长+操作+类型+ID+属性)
// #define CRC_LEN            2
// #define TAIL_LEN           1

// /* 构建协议帧 */
// int protocol_build_frame(ProtocolFrame *frame, RawFrame *raw_frame) {
//     // 参数检查
//     if (frame == NULL || raw_frame == NULL) {
//         return -RT_EINVAL;
//     }
    
//     // 变量操作强制属性为0
//     if (frame->op == OP_READ_VAR || frame->op == OP_WRITE_VAR) {
//         frame->attribute = 0x00;
//     }
    
//     if (frame->data == NULL || frame->data_len == 0) {
//         return -RT_ERROR;
//     }
    
//     // 计算总帧长度
//     uint16_t total_len = BASE_FRAME_LEN + 1 + frame->data_len + CRC_LEN + TAIL_LEN;
//     if (total_len > PROTOCOL_MAX_FRAME_LEN) {
//         return -RT_EFULL;
//     }
//     uint8_t *buf = raw_frame->raw;
    
//     // 填充帧头
//     buf[0] = FRAME_HEADER_HIGH;
//     buf[1] = FRAME_HEADER_LOW;
    
//     // 帧长 (从帧长后到CRC前的字节数)
//     uint8_t frame_len = BASE_FRAME_LEN - 2 + frame->data_len; // 减去帧头2字节和帧长1字节
//     buf[2] = frame_len;
    
//     // 填充操作、类型、ID、属性
//     buf[3] = (uint8_t)frame->op;
//     buf[4] = frame->type;
//     buf[5] = frame->id;
//     buf[6] = frame->attribute;
    
//     // 填充数据 (仅写操作)
//     uint16_t pos = BASE_FRAME_LEN;
//     if (frame->data_len > 0) {
//         buf[7] = (uint8_t)frame->data_len; // 数据长度字节
//         memcpy(&buf[8], frame->data, frame->data_len);
//         pos = 8 + frame->data_len;
//     }
    
//     // 计算CRC (从帧长开始到数据结束)
//     uint16_t crc = protocol_crc16_modbus(&buf[2], pos - 3);
//     buf[pos++] = crc & 0xFF;      // CRC低字节
//     buf[pos++] = (crc >> 8) & 0xFF; // CRC高字节
    
//     // 填充帧尾
//     buf[pos++] = FRAME_TAIL;
    
//     // 设置最终长度
//     raw_frame->length = pos;
    
//     if(pos == total_len) {
//         return RT_EOK;
//     }else{
//         LOG_E("Frame length mismatch: expected %d, got %d\n", total_len, pos);
//         return -RT_ERROR;
//     }
    
// }

// /* 解析协议帧 */
// int protocol_parse_frame(uint8_t *buf, uint16_t len, ProtocolFrame *frame) {
//     if (buf == NULL || frame == NULL || len < 10) {
//         return -RT_EINVAL;
//     }

//     for (size_t i = 0; i < len; i++)
//     {
//         rt_kprintf("%02x ", buf[i]);
//     }
//     rt_kprintf("\n");

//     // 检查帧头
//     if (buf[0] != FRAME_HEADER_HIGH || buf[1] != FRAME_HEADER_LOW) {
//         LOG_E("FRAME_HEADER ERRO %x%x\n", buf[0], buf[1]);
//         return -RT_ERROR;
//     }
    
//     // 检查帧尾
//     if (buf[len - 1] != FRAME_TAIL) {
//         LOG_E("FRAME_TAIL ERRO\n");
//         return -RT_ERROR;
//     }
    
//     // 检查帧长度
//     uint8_t frame_len = buf[2];
//     if ((frame_len + 3 + CRC_LEN + TAIL_LEN) != len) { // 3=帧头2+帧长1
//         LOG_E("frame_len ERRO %d!=%d\n", frame_len, len-6);
//         return -RT_ERROR;
//     }
    
//     // 获取基础字段
//     frame->op = (OperationType)buf[3];
//     frame->type = buf[4];
//     frame->id = buf[5];
//     frame->attribute = buf[6];
    
//     // 处理数据部分
//     uint16_t data_start = 7;
//     frame->data_len = 0;
//     frame->data = NULL;
    
//     // 写操作有数据
//     if ((frame->op & 0x10) == 0x10) {
//         if (frame_len <= 4) { // 基础字段4字节+数据长度1字节
//             LOG_E("frame_len132 ERRO\n");
//             return -RT_ERROR;
//         }
        
//         frame->data_len = buf[7];
//         data_start = 8;
        
//         // 检查数据长度有效性
//         if ((data_start + frame->data_len + CRC_LEN) > len) {
//             LOG_E("len ERRO\n");
//             return -RT_ERROR;
//         }
        
//         frame->data = &buf[data_start];
//     }
    
//     // 校验CRC (从帧长到数据结束)
//     uint16_t crc_calc = protocol_crc16_modbus(&buf[2], len - 6);    // 6=帧头2+帧长1+CRC2+帧尾1
//     uint16_t crc_recv = buf[len-3] | (buf[len-2] << 8);
    
//     if (crc_calc != crc_recv) {
//         LOG_E("CRC ERRO calc:%x != recv:%x\n", crc_calc, crc_recv);
//         return -RT_ERROR;
//     }
    
//     return RT_EOK;
// }

// /* MODBUS CRC16计算 */
// uint16_t protocol_crc16_modbus(const uint8_t *data, uint16_t len) {
//     uint16_t crc = 0xFFFF;
    
//     for (uint16_t i = 0; i < len; i++) {
//         crc ^= data[i];
//         for (uint8_t j = 0; j < 8; j++) {
//             uint8_t lsb = crc & 1;
//             crc >>= 1;
//             if (lsb) {
//                 crc ^= 0xA001;
//             }
//         }
//     }
//     return crc;
// }
