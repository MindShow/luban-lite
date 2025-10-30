// /**
// * Copyright (C) 2022-2023 RockEnergy Technology
// * NULL
// * Authors:wei_Fang <fanghm@rockenergy.cn>
// * creat time:2025/07/08 13:14:33
// */
// #ifndef __COM_THREAD_H__
// #define __COM_THREAD_H__

// #include <rtthread.h>
// #include <rtdevice.h>
// #include "rk_fp.h"

// /* 消息结构体 */
// typedef struct {
//     uint8_t type;       // 消息类型    
//     uint8_t ctrl_id;    // 控件ID
//     uint8_t property;   // 属性类型
//     uint8_t value;      // 属性值
//     char *text;         // 文本内容
// } UIUpdateMsg;

// /* 模块类型定义 */
// typedef enum {
//     MODULE_UI = 0x01,       // UI模块
//     MODULE_PERIPHERAL,      // 外设模块
//     MODULE_SYSTEM_VAR       // 系统变量模块
// } ModuleType;

// typedef enum {
//     ARC = 0x00,
//     BUTTON,
//     IMAGE,
//     LIST,
//     LABEL,
//     CONTAINER,
//     PANEL,
//     SPAN,
//     TAB,
//     TABVIEW,
//     CALENDER,
//     CHECKBOX,
//     DROPDOWN,
//     KEYBOARD,
//     ROLLER,
//     SPINBOX,
//     SILDER,
//     SWITCH1,
//     BAR,
//     CHART,
//     CANVAS,
//     LED,
//     LINE,
//     SPINNER
// } UI_ModuleType;

// /* 事件类型定义 */
// typedef enum {
//     EVENT_DATA_RECEIVED,    // 数据接收事件
//     EVENT_UI_ACTION,        // UI动作事件
//     EVENT_PERIPHERAL_CTRL,  // 外设控制事件
//     EVENT_VAR_SET           // 变量设置事件
// } EventType;

// /* 消息结构体 */
// typedef struct {
//     EventType type;         // 事件类型
//     ModuleType module;      // 目标模块
//     void *data;             // 数据指针
//     uint16_t data_len;      // 数据长度
// } ComMessage;

// /* 线程初始化函数 */
// int com_thread_init(void);

// /* 发送消息到通讯线程 */
// rt_err_t com_thread_send_msg(ComMessage *msg);

// /* UI事件上报接口 */
// void report_ui_event(uint8_t ctrl_id, uint8_t event_type, uint8_t value);

// /* 系统外设控制 */
// void set_buzzer_frequency(uint16_t freq);
// void set_backlight_brightness(uint8_t level);

// #endif /* __COM_THREAD_H__ */