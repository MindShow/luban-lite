/**
* Copyright (C) 2022-2023 RockEnergy Technology
* NULL
* Authors:wei_Fang <fanghm@rockenergy.cn>
* creat time:2025/07/18 09:53:40
*/
#include "lvgl.h"
#include "UI_port.h"

extern lv_obj_t *widgets_array[36];

uint8_t TO_set_Arc(const UIUpdateMsg *msg){
    rt_kprintf("TO_set_Arc: widget_id=%d, property=%d\n", msg->ctrl_id, msg->property_id);
    switch (msg->property_id)
    {
    case OBJ_VISIBLE:
        if (msg->data.int_value){
            lv_obj_clear_flag(widgets_array[msg->ctrl_id], LV_OBJ_FLAG_HIDDEN);
        }else{
            lv_obj_add_flag(widgets_array[msg->ctrl_id], LV_OBJ_FLAG_HIDDEN);
        }
        break;
    case OBJ_ENABLE:
        if (msg->data.int_value){
            lv_obj_clear_state(widgets_array[msg->ctrl_id], LV_STATE_DISABLED);
        }else{
            lv_obj_add_state(widgets_array[msg->ctrl_id], LV_STATE_DISABLED);
        }
        break;
    case OBJ_STATE:
        if (msg->data.bytes[1]){
            lv_obj_add_state(widgets_array[msg->ctrl_id], msg->data.bytes[0]);
        }else{
            lv_obj_clear_state(widgets_array[msg->ctrl_id], msg->data.bytes[0]);
        }
        break;
    case OBJ_FLAG:
        if (msg->data.bytes[1]){
            lv_obj_add_flag(widgets_array[msg->ctrl_id], msg->data.bytes[0]);
        }else{
            lv_obj_clear_flag(widgets_array[msg->ctrl_id], msg->data.bytes[0]);
        }
        break;
    case OBJ_EVENT:
        lv_event_send(widgets_array[msg->ctrl_id], msg->data.int_value, NULL);
        break;
    case OBJ_VALUE:
        rt_kprintf("arc_set_value %d\n", msg->data.int_value);
        lv_arc_set_value(widgets_array[msg->ctrl_id], msg->data.int_value);
        break;
    case OBJ_OPACITY:
        rt_kprintf("arc_set_opa %d\n", msg->data.int_value);
        lv_obj_set_style_arc_opa(widgets_array[msg->ctrl_id], msg->data.int_value, LV_PART_MAIN);
        break;
    default:
        break;
    }
    return 0;
}
uint8_t TO_set_Button(const UIUpdateMsg *msg){
    switch (msg->property_id)
    {
    case OBJ_VISIBLE:
        rt_kprintf("Button %d visible %d\n", msg->ctrl_id, msg->data.int_value);
        if (msg->data.int_value){
            lv_obj_clear_flag(widgets_array[msg->ctrl_id], LV_OBJ_FLAG_HIDDEN);
        }else{
            lv_obj_add_flag(widgets_array[msg->ctrl_id], LV_OBJ_FLAG_HIDDEN);
        }
        break;
    case OBJ_ENABLE:
        rt_kprintf("Button %d ENABLE %d\n", msg->ctrl_id, msg->data.int_value);
        if (msg->data.int_value){
            lv_obj_clear_state(widgets_array[msg->ctrl_id], LV_STATE_DISABLED);
        }else{
            lv_obj_add_state(widgets_array[msg->ctrl_id], LV_STATE_DISABLED);
        }
        break;
    case STATES:
        if (msg->data.bytes[1]){
            lv_obj_add_state(widgets_array[msg->ctrl_id], msg->data.bytes[0]);
        }else{
            lv_obj_clear_state(widgets_array[msg->ctrl_id], msg->data.bytes[0]);
        }
        break;
    case OBJ_FLAG:
        if (msg->data.bytes[1]){
            lv_obj_add_flag(widgets_array[msg->ctrl_id], msg->data.bytes[0]);
        }else{
            lv_obj_clear_flag(widgets_array[msg->ctrl_id], msg->data.bytes[0]);
        }
        break;
    case OBJ_EVENT:
        lv_event_send(widgets_array[msg->ctrl_id], msg->data.int_value, NULL);
        break;
    case OBJ_OPACITY:
        rt_kprintf("arc_set_opa %d\n", msg->data.int_value);
        lv_obj_set_style_opa(widgets_array[msg->ctrl_id], msg->data.int_value, LV_PART_MAIN);
        break;
    default:
        break;
    }
    return 0;
}
uint8_t TO_set_Image(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value){
    switch (widget_property)
    {
    case STATES:
        /* code */
        break;
    case FLAGS:
        // uint8_t able = set_value[0];
        // uint8_t flag = set_value[1];
        // if (able){
        //     lv_obj_add_flag(widgets_array[widget_id], flag);
        // }else{
        //     lv_obj_remove_flag(widgets_array[widget_id], flag);
        // }
        /* code */
        break;
    case EVENT:
        // uint8_t event_value = set_value[0];
        // lv_obj_send_event(widgets_array[widget_id], event_value, NULL);
        /* code */
        break;
    case VLAUE:
        /* code */
        break;
    case TEXT:
        /* code */
        break;
    default:
        break;
    }
    return 0;
}
uint8_t TO_set_List(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value){
    switch (widget_property)
    {
    case STATES:
        /* code */
        break;
    case FLAGS:
        /* code */
        break;
    case EVENT:
        /* code */
        break;
    case VLAUE:
        /* code */
        break;
    case TEXT:
        /* code */
        break;
    default:
        break;
    }
    return 0;
}
uint8_t TO_set_Lable(const UIUpdateMsg *msg){
    switch (msg->property_id)
    {
    case OBJ_VISIBLE:
        if (msg->data.int_value){
            lv_obj_clear_flag(widgets_array[msg->ctrl_id], LV_OBJ_FLAG_HIDDEN);
        }else{
            lv_obj_add_flag(widgets_array[msg->ctrl_id], LV_OBJ_FLAG_HIDDEN);
        }
        break;
    case OBJ_ENABLE:
        if (msg->data.int_value){
            lv_obj_clear_state(widgets_array[msg->ctrl_id], LV_STATE_DISABLED);
        }else{
            lv_obj_add_state(widgets_array[msg->ctrl_id], LV_STATE_DISABLED);
        }
        break;
    case OBJ_STATE:
        if (msg->data.bytes[1]){
            lv_obj_add_state(widgets_array[msg->ctrl_id], msg->data.bytes[0]);
        }else{
            lv_obj_clear_state(widgets_array[msg->ctrl_id], msg->data.bytes[0]);
        }
        break;
    case OBJ_FLAG:
        if (msg->data.bytes[1]){
            lv_obj_add_flag(widgets_array[msg->ctrl_id], msg->data.bytes[0]);
        }else{
            lv_obj_clear_flag(widgets_array[msg->ctrl_id], msg->data.bytes[0]);
        }
        break;
    case OBJ_EVENT:
        lv_event_send(widgets_array[msg->ctrl_id], msg->data.int_value, NULL);
        break;
    case OBJ_VALUE:
        break;
    case OBJ_TEXT:
        if (msg->data_len > 0) {
            lv_label_set_text(widgets_array[msg->ctrl_id], msg->data.text);
        } else {
            lv_label_set_text(widgets_array[msg->ctrl_id], "");
        }
        break;
    case OBJ_OPACITY:
        rt_kprintf("arc_set_opa %d\n", msg->data.int_value);
        lv_obj_set_style_arc_opa(widgets_array[msg->ctrl_id], msg->data.int_value, LV_PART_MAIN);
        break;
    default:
        break;
    }
    return 0;
}
uint8_t TO_set_Container(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value){
    switch (widget_property)
    {
    case STATES:
        /* code */
        break;
    case FLAGS:
        /* code */
        break;
    case EVENT:
        /* code */
        break;
    case VLAUE:
        /* code */
        break;
    case TEXT:
        /* code */
        break;
    default:
        break;
    }
    return 0;
}
uint8_t TO_set_Panel(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value){
    switch (widget_property)
    {
    case STATES:
        /* code */
        break;
    case FLAGS:
        /* code */
        break;
    case EVENT:
        /* code */
        break;
    case VLAUE:
        /* code */
        break;
    case TEXT:
        /* code */
        break;
    default:
        break;
    }
    return 0;
}
uint8_t TO_set_Span(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value){
    switch (widget_property)
    {
    case STATES:
        /* code */
        break;
    case FLAGS:
        /* code */
        break;
    case EVENT:
        /* code */
        break;
    case VLAUE:
        /* code */
        break;
    case TEXT:
        /* code */
        break;
    default:
        break;
    }
    return 0;
}
uint8_t TO_set_Tab(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value){
    switch (widget_property)
    {
    case STATES:
        /* code */
        break;
    case FLAGS:
        /* code */
        break;
    case EVENT:
        /* code */
        break;
    case VLAUE:
        /* code */
        break;
    case TEXT:
        /* code */
        break;
    default:
        break;
    }
    return 0;
}
uint8_t TO_set_Tabview(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value){
    switch (widget_property)
    {
    case STATES:
        /* code */
        break;
    case FLAGS:
        /* code */
        break;
    case EVENT:
        /* code */
        break;
    case VLAUE:
        /* code */
        break;
    case TEXT:
        /* code */
        break;
    default:
        break;
    }
    return 0;
}
uint8_t TO_set_Textarea(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value){
    switch (widget_property)
    {
    case STATES:
        /* code */
        break;
    case FLAGS:
        /* code */
        break;
    case EVENT:
        /* code */
        break;
    case VLAUE:
        /* code */
        break;
    case TEXT:
        /* code */
        break;
    default:
        break;
    }
    return 0;
}
uint8_t TO_set_Calendar(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value){
    switch (widget_property)
    {
    case STATES:
        /* code */
        break;
    case FLAGS:
        /* code */
        break;
    case EVENT:
        /* code */
        break;
    case VLAUE:
        /* code */
        break;
    case TEXT:
        /* code */
        break;
    default:
        break;
    }
    return 0;
}
uint8_t TO_set_Checkbox(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value){
    switch (widget_property)
    {
    case STATES:
        /* code */
        break;
    case FLAGS:
        /* code */
        break;
    case EVENT:
        /* code */
        break;
    case VLAUE:
        /* code */
        break;
    case TEXT:
        /* code */
        break;
    default:
        break;
    }
    return 0;
}
uint8_t TO_set_Dropdown(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value){
    switch (widget_property)
    {
    case STATES:
        /* code */
        break;
    case FLAGS:
        /* code */
        break;
    case EVENT:
        /* code */
        break;
    case VLAUE:
        /* code */
        break;
    case TEXT:
        /* code */
        break;
    default:
        break;
    }
    return 0;
}
uint8_t TO_set_Keyboard(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value){
    switch (widget_property)
    {
    case STATES:
        /* code */
        break;
    case FLAGS:
        /* code */
        break;
    case EVENT:
        /* code */
        break;
    case VLAUE:
        /* code */
        break;
    case TEXT:
        /* code */
        break;
    default:
        break;
    }
    return 0;
}
uint8_t TO_set_Roller(const UIUpdateMsg *msg){
    switch (msg->property_id)
    {
    case STATES:
        if (msg->data.bytes[1]){
            lv_obj_add_state(widgets_array[msg->ctrl_id], msg->data.bytes[0]);
        }else{
            lv_obj_clear_state(widgets_array[msg->ctrl_id], msg->data.bytes[0]);
        }
        break;
    case FLAGS:
        if (msg->data.bytes[1]){
            lv_obj_add_flag(widgets_array[msg->ctrl_id], msg->data.bytes[0]);
        }else{
            lv_obj_clear_flag(widgets_array[msg->ctrl_id], msg->data.bytes[0]);
        }
        break;
    case EVENT:
        lv_event_send(widgets_array[msg->ctrl_id], msg->data.int_value, NULL);
        break;
    case VLAUE:
        rt_kprintf("Roller_set_value %d\n", msg->data.int_value);
        lv_roller_set_selected(widgets_array[msg->ctrl_id], msg->data.int_value, LV_ANIM_OFF);
        break;
    case TEXT:
        /* code */
        break;
    default:
        break;
    }
    return 0;
}
uint8_t TO_set_Spinbox(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value){
    switch (widget_property)
    {
    case STATES:
        /* code */
        break;
    case FLAGS:
        /* code */
        break;
    case EVENT:
        /* code */
        break;
    case VLAUE:
        /* code */
        break;
    case TEXT:
        /* code */
        break;
    default:
        break;
    }
    return 0;
}
uint8_t TO_set_Slider(const UIUpdateMsg *msg){
    switch (msg->property_id)
    {
    case STATES:
        /* code */
        break;
    case FLAGS:
        if (msg->data.bytes[1]){
            lv_obj_add_flag(widgets_array[msg->ctrl_id], msg->data.bytes[0]);
        }else{
            lv_obj_clear_flag(widgets_array[msg->ctrl_id], msg->data.bytes[0]);
        }
        /* code */
        break;
    case EVENT:
        lv_event_send(widgets_array[msg->ctrl_id], msg->data.int_value, NULL);
        /* code */
        break;
    case VLAUE:
        rt_kprintf("slider_set_value%d\n", msg->data.int_value);
        lv_slider_set_value(widgets_array[msg->ctrl_id], msg->data.int_value, LV_ANIM_OFF);
        /* code */
        break;
    case TEXT:
        /* code */
        break;
    default:
        break;
    }
    return 0;
}
uint8_t TO_set_Switch(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value){
    switch (widget_property)
    {
    case STATES:
        /* code */
        break;
    case FLAGS:
        /* code */
        break;
    case EVENT:
        /* code */
        break;
    case VLAUE:
        /* code */
        break;
    case TEXT:
        /* code */
        break;
    default:
        break;
    }
    return 0;
}
uint8_t TO_set_Bar(const UIUpdateMsg *msg){
    switch (msg->property_id)
    {
    case STATES:
        /* code */
        break;
    case FLAGS:
        /* code */
        break;
    case EVENT:
        /* code */
        break;
    case VLAUE:
        /* code */
        break;
    case TEXT:
        /* code */
        break;
    default:
        break;
    }
    return 0;
}
uint8_t TO_set_Chart(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value){
    switch (widget_property)
    {
    case STATES:
        /* code */
        break;
    case FLAGS:
        /* code */
        break;
    case EVENT:
        /* code */
        break;
    case VLAUE:
        /* code */
        break;
    case TEXT:
        /* code */
        break;
    default:
        break;
    }
    return 0;
}
uint8_t TO_set_Canvas(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value){
    switch (widget_property)
    {
    case STATES:
        /* code */
        break;
    case FLAGS:
        /* code */
        break;
    case EVENT:
        /* code */
        break;
    case VLAUE:
        /* code */
        break;
    case TEXT:
        /* code */
        break;
    default:
        break;
    }
    return 0;
}
uint8_t TO_set_LED(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value){
    switch (widget_property)
    {
    case STATES:
        /* code */
        break;
    case FLAGS:
        /* code */
        break;
    case EVENT:
        /* code */
        break;
    case VLAUE:
        /* code */
        break;
    case TEXT:
        /* code */
        break;
    default:
        break;
    }
    return 0;
}
uint8_t TO_set_Spinner(uint8_t widget_id, uint8_t widget_property, uint8_t *set_value){
    switch (widget_property)
    {
    case STATES:
        /* code */
        break;
    case FLAGS:
        /* code */
        break;
    case EVENT:
        /* code */
        break;
    case VLAUE:
        /* code */
        break;
    case TEXT:
        /* code */
        break;
    default:
        break;
    }
    return 0;
}
