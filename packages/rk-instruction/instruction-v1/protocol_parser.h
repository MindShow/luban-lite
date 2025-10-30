/**
* Copyright (C) 2022-2023 RockEnergy Technology
* NULL
* Authors:wei_Fang <fanghm@rockenergy.cn>
* creat time:2025/07/21 13:25:04
*/
#ifndef __PROTOCOL_PARSER_H__
#define __PROTOCOL_PARSER_H__

#include <rtthread.h>
#include <stdint.h>

#define PROTOCOL_HEADER_1   0xFA
#define PROTOCOL_HEADER_2   0xAF
#define PROTOCOL_TAIL       0x8E

#define PROTOCOL_MAX_DATA_LEN   64
#define PROTOCOL_MIN_FRAME_LEN  10  // 最短帧长度（op~数据长度为0时）

typedef enum {
    OP_READ_UI      = 0x00,
    OP_WRITE_UI     = 0x10,
    OP_RESP_UI      = 0x80,
    OP_READ_PERIPH  = 0x01,
    OP_WRITE_PERIPH = 0x11,
    OP_RESP_PERIPH  = 0x81,
    OP_READ_VAR     = 0x02,
    OP_WRITE_VAR    = 0x12,
    OP_RESP_VAR     = 0x82
} OperationType;

typedef enum {
    PROP_VISIBLE      = 0x01,  // 控件显隐
    PROP_ENABLE       = 0x02,  // 控件是否可操作（enable/disable）
    PROP_VALUE        = 0x03,  // 控件数值（slider、bar、switch、checkbox等）
    PROP_STATE        = 0x04,  // 控件状态（checked、active 等标志）
    PROP_EVENT        = 0x05,  // 控件事件（如点击、滑动等）
    PROP_TEXT         = 0x06,  // 文本（label、button等）
    PROP_COLOR_BG     = 0x07,  // 背景颜色
    PROP_COLOR_TEXT   = 0x08,  // 文本颜色
    PROP_POSITION     = 0x09,  // x/y坐标
    PROP_SIZE         = 0x0A,  // 宽高
    PROP_ANIM_START   = 0x0B,  // 启动动画
    PROP_FLAG         = 0x0C,  // 控件通用flag开关（例如隐藏、点击等）
    PROP_OPACITY      = 0x0D,  // 不透明度
    PROP_IMAGE_SRC    = 0x0E,  // 设置图片源ID或索引
    PROP_STYLE_INDEX  = 0x0F,  // 样式编号（比如主题索引）
    PROP_CUSTOM       = 0xA1   // 用户自定义扩展
} FRAME_Property;

typedef struct {
    OperationType op;
    uint8_t target_type;    // 目标类型（UI、外设、变量等）
    uint8_t target_id;      // 目标 ID
    FRAME_Property attribute;      // 属性（如控件属性）
    uint8_t data_len;
    uint8_t data[PROTOCOL_MAX_DATA_LEN];
} ProtocolFrame;

/**
 * @brief  解析串口接收到的数据流
 * @param  buffer       数据缓冲区
 * @param  buffer_len   数据长度
 * @param  frame_out    输出的协议帧结构体
 * @param  consumed_len 实际解析消耗的数据长度（用于环形缓冲处理）
 * @return RT_EOK 成功，RT_EEMPTY 数据不足，RT_ERROR 格式错误或 CRC 错误
 */
rt_err_t protocol_parse_frame(const uint8_t *buffer, uint16_t buffer_len, ProtocolFrame *frame_out, uint16_t *consumed_len);

/**
 * @brief  将结构化帧打包为二进制串口数据帧
 * @param  frame      协议帧结构
 * @param  out_buf    输出缓冲区
 * @param  out_len    返回长度
 * @return RT_EOK 成功，否则错误
 */
rt_err_t protocol_build_frame(const ProtocolFrame *frame, uint8_t *out_buf, uint16_t *out_len);

#endif // __PROTOCOL_PARSER_H__
