/**
* Copyright (C) 2022-2023 RockEnergy Technology
* NULL
* Authors:wei_Fang <fanghm@rockenergy.cn>
* creat time:2025/07/21 13:42:00
*/
#ifndef __UI_DISPATCH_H__
#define __UI_DISPATCH_H__

#include <rtthread.h>
#include <stdint.h>

#define UI_MSG_QUEUE_SIZE     8
#define UI_MSG_SIZE           sizeof(UIUpdateMsg)

typedef enum {
    UI_DATA_VALUE = 0,
    UI_DATA_COLOR,
    UI_DATA_TEXT,
    UI_DATA_POSITION,
    UI_DATA_FLAGS
} UI_DataType;

typedef enum {
    ARC = 0,
    BUTTON,
    IMAGE,
    LIST,
    LABEL,
    CONTAINER,
    PANEL,
    SPAN,
    TAB,
    TABVIEW,
    TEXTAREA,
    CALENDER,
    CHECKBOX,
    DROPDOWN,
    KEYBOARD,
    ROLLER,
    SPINBOX,
    SILDER,
    SWITCH1,
    BAR,
    CHART,
    CANVAS,
    LED,
    LINE,
    SPINNER
} UI_ModuleType;

typedef struct {
    uint8_t ctrl_id;            // 控件 ID
    uint8_t property_id;        // 属性 ID
    UI_ModuleType data_type;    // 控件类型
    uint8_t data_len;           // 数据长度（用于 TEXT 或 RAW）
    union {
        int32_t int_value;
        uint8_t bytes[8];       // 通用字段，如颜色、状态等
        char text[32];          // 简单文本
    } data;
} UIUpdateMsg;


/* 向 UI 消息队列发送更新消息 */
rt_err_t ui_dispatch_send(const UIUpdateMsg *msg);

/* UI 消息调度线程初始化 */
int ui_dispatch_init(void);

#endif // __UI_DISPATCH_H__
