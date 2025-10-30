/**
* Copyright (C) 2022-2023 RockEnergy Technology
* NULL
* Authors:wei_Fang <fanghm@rockenergy.cn>
* creat time:2025/07/18 09:54:48
*/
#ifndef __UI_PORT_H__
#define __UI_PORT_H__

#include <rtthread.h>
#include "ui_dispatch.h"

typedef enum {
    OBJ_VISIBLE      = 0x01,  // 控件显隐
    OBJ_ENABLE       = 0x02,  // 控件是否可操作（enable/disable）
    OBJ_VALUE        = 0x03,  // 控件数值（slider、bar、switch、checkbox等）
    OBJ_STATE        = 0x04,  // 控件状态（checked、active 等标志）
    OBJ_EVENT        = 0x05,  // 控件事件（如点击、滑动等）
    OBJ_TEXT         = 0x06,  // 文本（label、button等）
    OBJ_COLOR_BG     = 0x07,  // 背景颜色
    OBJ_COLOR_TEXT   = 0x08,  // 文本颜色
    OBJ_POSITION     = 0x09,  // x/y坐标
    OBJ_SIZE         = 0x0A,  // 宽高
    OBJ_ANIM_START   = 0x0B,  // 启动动画
    OBJ_FLAG         = 0x0C,  // 控件通用flag开关（例如隐藏、点击等）
    OBJ_OPACITY      = 0x0D,  // 不透明度
    OBJ_IMAGE_SRC    = 0x0E,  // 设置图片源ID或索引
    OBJ_STYLE_INDEX  = 0x0F,  // 样式编号（比如主题索引）
    OBJ_CUSTOM       = 0xA1   // 用户自定义扩展
} UI_Property;

typedef enum {
    STATES = 0x00,
    FLAGS,
    EVENT,
    VLAUE,
    TEXT
} UI_Proper;

uint8_t TO_set_Arc(const UIUpdateMsg *msg);
uint8_t TO_set_Button(const UIUpdateMsg *msg);
uint8_t TO_set_Image(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value);
uint8_t TO_set_List(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value);
uint8_t TO_set_Lable(const UIUpdateMsg *msg);
uint8_t TO_set_Container(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value);
uint8_t TO_set_Panel(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value);
uint8_t TO_set_Span(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value);
uint8_t TO_set_Tab(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value);
uint8_t TO_set_Tabview(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value);
uint8_t TO_set_Textarea(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value);
uint8_t TO_set_Calendar(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value);
uint8_t TO_set_Checkbox(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value);
uint8_t TO_set_Dropdown(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value);
uint8_t TO_set_Keyboard(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value);
uint8_t TO_set_Roller(const UIUpdateMsg *msg);
uint8_t TO_set_Spinbox(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value);
uint8_t TO_set_Slider(const UIUpdateMsg *msg);
uint8_t TO_set_Switch(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value);
uint8_t TO_set_Bar(const UIUpdateMsg *msg);
uint8_t TO_set_Chart(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value);
uint8_t TO_set_Canvas(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value);
uint8_t TO_set_LED(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value);
uint8_t TO_set_Spinner(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value);


#endif //__UI_PORT_H__
