// /**
// * Copyright (C) 2022-2023 RockEnergy Technology
// * NULL
// * Authors:wei_Fang <fanghm@rockenergy.cn>
// * creat time:2025/05/06 11:23:25
// */

// #ifndef RK_SEND_H
// #define RK_SEND_H

// #include <stdio.h>
// #include <stdint.h>
// #include <rtthread.h>


// /* 协议帧最大长度 */
// #define PROTOCOL_MAX_FRAME_LEN 128

// #define RK_SEND_MAX_LEN 128

// /* 操作类型枚举 */
// typedef enum {
//     OP_READ_UI      = 0x00,     // 读UI
//     OP_WRITE_UI     = 0x10,     // 写UI
//     UI_REPORT       = 0X80,
//     OP_READ_PERIPH  = 0x01,     // 读外设
//     OP_WRITE_PERIPH = 0x11,     // 写外设
//     PERIPH_REPORT   = 0x81,
//     OP_READ_VAR     = 0x02,     // 读变量
//     OP_WRITE_VAR    = 0x12,     // 写变量
//     VAR_REPORT      = 0x82
// } OperationType;

// /* 协议帧结构体 */
// typedef struct {
//     OperationType op;           // 操作类型
//     uint8_t type;               // 控件类型 /外设类型 /变量类型
//     uint8_t id;                 // 控件ID /设备ID /变量ID
//     uint8_t attribute;          // 控件属性 /设备属性
//     uint16_t data_len;          // 数据长度
//     uint8_t *data;              // 数据指针
// } ProtocolFrame;

// /* 完整帧结构 */
// typedef struct {
//     uint8_t raw[PROTOCOL_MAX_FRAME_LEN]; // 原始数据
//     uint16_t length;                     // 帧长度
// } RawFrame;

// /* 函数声明 */
// // 构建协议帧
// int protocol_build_frame(ProtocolFrame *frame, RawFrame *raw_frame);

// // 解析协议帧
// int protocol_parse_frame(uint8_t *buf, uint16_t len, ProtocolFrame *frame);

// // 计算CRC16校验
// uint16_t protocol_crc16_modbus(const uint8_t *data, uint16_t len);

// #endif // RK_SEND_H
