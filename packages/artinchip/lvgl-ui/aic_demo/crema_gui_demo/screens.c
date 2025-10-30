#include <string.h>

#include "screens.h"
#include "images.h"
#include "fonts.h"
#include "actions.h"
#include "vars.h"
#include "styles.h"
#include "ui.h"
#include "com_thread1.h"
#include <string.h>

lv_obj_t *widgets_array[36];
objects_t objects;
lv_obj_t *tick_value_change_obj;

static void event_handler_cb_main_imgbutton_setting(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    lv_obj_t *ta = lv_event_get_target(e);
    if (event == LV_EVENT_VALUE_CHANGED && lv_obj_has_state(ta, LV_STATE_CHECKED)) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 12, 0, e);
        ui_event_report(1, 0x80, LV_STATE_CHECKED, 1);
    }
    if (event == LV_EVENT_VALUE_CHANGED && !lv_obj_has_state(ta, LV_STATE_CHECKED)) {
        e->user_data = (void *)0;
        flowPropagateValueLVGLEvent(flowState, 12, 1, e);
        ui_event_report(1, 0x80, LV_STATE_CHECKED, 1);
    }
}
static void event_handler_cb_main_slider(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    lv_obj_t *ta = lv_event_get_target(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        e->user_data = (void *)0;
        
        ui_event_report(34, 0x80, lv_slider_get_value(ta), 1);
    }
}
static void event_handler_cb_main_roller(lv_event_t *e) {
    uint16_t index = 0;
    lv_event_code_t event = lv_event_get_code(e);
    void *flowState = lv_event_get_user_data(e);
    (void)flowState;
    
    lv_obj_t *ta = lv_event_get_target(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        e->user_data = (void *)0;
        
        index = lv_roller_get_selected(ta);
        ui_event_report(33, 0x80, index, 1);
        if(0 == index){lv_slider_set_value(widgets_array[34], 0, LV_ANIM_ON);}
        else if(1 == index){lv_slider_set_value(widgets_array[34], 20, LV_ANIM_ON);}
        else if(2 == index){lv_slider_set_value(widgets_array[34], 40, LV_ANIM_ON);}
    }
}

void create_screen_main() {
    void *flowState = getFlowState(0, 0);
    (void)flowState;
    lv_obj_t *obj = lv_obj_create(0);
    objects.main = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 1920, 480);
    widgets_array[0] = obj;
    lv_obj_set_style_bg_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_MAIN | LV_STATE_CHECKED);
    {
        lv_obj_t *parent_obj = obj;
        {
            // Label_1
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.label_1 = obj;
            lv_obj_set_pos(obj, -19, -217);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            widgets_array[2] = obj;
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_38, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xff3c5ffb), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "Crema GUI Studio");
        }
        {
            // Container_1
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_1 = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1239, 204);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            widgets_array[3] = obj;
            lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
            lv_obj_set_scroll_dir(obj, LV_DIR_NONE);
            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // Image_1
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    objects.image_1 = obj;
                    lv_obj_set_pos(obj, 800, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, "L:rodata/lvgl_data/G.png");
                    lv_img_set_antialias(obj, false);
                    widgets_array[4] = obj;
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // Image_2
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    objects.image_2 = obj;
                    lv_obj_set_pos(obj, 800, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, "L:rodata/lvgl_data/r.png");
                    lv_img_set_antialias(obj, false);
                    widgets_array[5] = obj;
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // Image_3
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    objects.image_3 = obj;
                    lv_obj_set_pos(obj, 800, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, "L:rodata/lvgl_data/e.png");
                    lv_img_set_antialias(obj, false);
                    widgets_array[6] = obj;
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // Image_4
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    objects.image_4 = obj;
                    lv_obj_set_pos(obj, 800, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, "L:rodata/lvgl_data/m.png");
                    lv_img_set_antialias(obj, false);
                    widgets_array[7] = obj;
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // Image_5
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    objects.image_5 = obj;
                    lv_obj_set_pos(obj, 800, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, "L:rodata/lvgl_data/a.png");
                    lv_img_set_antialias(obj, false);
                    widgets_array[8] = obj;
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // Image_6
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    objects.image_6 = obj;
                    lv_obj_set_pos(obj, 800, -10);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, "L:rodata/lvgl_data/G.png");
                    lv_img_set_antialias(obj, false);
                    widgets_array[9] = obj;
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // Image_7
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    objects.image_7 = obj;
                    lv_obj_set_pos(obj, 800, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, "L:rodata/lvgl_data/u.png");
                    lv_img_set_antialias(obj, false);
                    widgets_array[10] = obj;
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // Image_8
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    objects.image_8 = obj;
                    lv_obj_set_pos(obj, 800, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, "L:rodata/lvgl_data/i.png");
                    lv_img_set_antialias(obj, false);
                    widgets_array[11] = obj;
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
            }
        }
        {
            // Container_2
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_2 = obj;
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 1900, 460);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            widgets_array[12] = obj;
            lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
            lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
            lv_obj_set_scroll_dir(obj, LV_DIR_NONE);
            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // Imgbutton_setting
                    lv_obj_t *obj = lv_imgbtn_create(parent_obj);
                    objects.imgbutton_setting = obj;
                    lv_obj_set_pos(obj, -793, 102);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, 170);
                    lv_imgbtn_set_src(obj, LV_IMGBTN_STATE_RELEASED, NULL, "L:rodata/lvgl_data/setting.png", NULL);
                    lv_imgbtn_set_state(obj, LV_IMGBTN_STATE_RELEASED);
                    widgets_array[1] = obj;
                    lv_obj_add_event_cb(obj, event_handler_cb_main_imgbutton_setting, LV_EVENT_ALL, flowState);
                    lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // Image_liz
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    objects.image_liz = obj;
                    lv_obj_set_pos(obj, 779, 102);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, "L:rodata/lvgl_data/liz.png");
                    lv_img_set_antialias(obj, false);
                    widgets_array[13] = obj;
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // Image_sq
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    objects.image_sq = obj;
                    lv_obj_set_pos(obj, -530, 125);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, "L:rodata/lvgl_data/sq.png");
                    lv_img_set_antialias(obj, false);
                    widgets_array[14] = obj;
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // Image_lju
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    objects.image_lju = obj;
                    lv_obj_set_pos(obj, 537, 125);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, "L:rodata/lvgl_data/lj.png");
                    lv_img_set_antialias(obj, false);
                    widgets_array[15] = obj;
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // Image_2ND
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    objects.image_2_nd = obj;
                    lv_obj_set_pos(obj, -793, -165);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, "L:rodata/lvgl_data/2ND.png");
                    lv_img_set_antialias(obj, false);
                    widgets_array[16] = obj;
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // Image_B1
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    objects.image_b1 = obj;
                    lv_obj_set_pos(obj, -404, -77);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, "L:rodata/lvgl_data/blue1.png");
                    lv_img_set_antialias(obj, false);
                    widgets_array[17] = obj;
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // Image_B2
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    objects.image_b2 = obj;
                    lv_obj_set_pos(obj, 67, -177);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, "L:rodata/lvgl_data/blue2.png");
                    lv_img_set_antialias(obj, false);
                    widgets_array[18] = obj;
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // Image_check
                    lv_obj_t *obj = lv_img_create(parent_obj);
                    objects.image_check = obj;
                    lv_obj_set_pos(obj, 695, -191);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_img_set_src(obj, "L:rodata/lvgl_data/check.png");
                    lv_img_set_antialias(obj, false);
                    widgets_array[19] = obj;
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                }
                {
                    // Label_2
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.label_2 = obj;
                    lv_obj_set_pos(obj, -599, -165);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    widgets_array[20] = obj;
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_hydzf, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "东2局2本场");
                }
                {
                    // Label_west
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.label_west = obj;
                    lv_obj_set_pos(obj, -520, -35);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    widgets_array[21] = obj;
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_hydzf, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "西");
                }
                {
                    // Label_north
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.label_north = obj;
                    lv_obj_set_pos(obj, -100, 119);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    widgets_array[22] = obj;
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_hydzf, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "北");
                }
                {
                    // Label_east
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.label_east = obj;
                    lv_obj_set_pos(obj, 392, -35);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    widgets_array[23] = obj;
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_hydzf, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "东");
                }
                {
                    // Label_south
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.label_south = obj;
                    lv_obj_set_pos(obj, -30, -135);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    widgets_array[24] = obj;
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_hydzf, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "南");
                }
                {
                    // Label_3
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.label_3 = obj;
                    lv_obj_set_pos(obj, -408, -35);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    widgets_array[25] = obj;
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_hydzf, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "-10900");
                }
                {
                    // Label_4
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.label_4 = obj;
                    lv_obj_set_pos(obj, 7, 125);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    widgets_array[26] = obj;
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_hydzf, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "26800");
                }
                {
                    // Label_5
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.label_5 = obj;
                    lv_obj_set_pos(obj, 493, -35);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    widgets_array[27] = obj;
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_hydzf, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "-10900");
                }
                {
                    // Label_6
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.label_6 = obj;
                    lv_obj_set_pos(obj, 62, -135);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    widgets_array[28] = obj;
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_hydzf, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "51300");
                }
                {
                    // Label_7
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.label_7 = obj;
                    lv_obj_set_pos(obj, 500, -191);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    widgets_array[29] = obj;
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_hydzf, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "供托4000");
                }
                {
                    // Label_8
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.label_8 = obj;
                    lv_obj_set_pos(obj, 840, -190);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    widgets_array[30] = obj;
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_hydzf, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_color(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "94000");
                }
            }
        }
        {
            // Panel_1
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.panel_1 = obj;
            lv_obj_set_pos(obj, 21, -110);
            lv_obj_set_size(obj, 1800, 200);
            widgets_array[31] = obj;
            lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
            lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
            lv_obj_set_scroll_dir(obj, LV_DIR_NONE);
            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xfffafafa), LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // Label_9
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.label_9 = obj;
                    lv_obj_set_pos(obj, -713, -55);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    widgets_array[32] = obj;
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_hydzf, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "胡牌特效");
                }
                {
                    // Roller_1
                    lv_obj_t *obj = lv_roller_create(parent_obj);
                    objects.roller_1 = obj;
                    lv_obj_set_pos(obj, -707, 28);
                    lv_obj_set_size(obj, 240, 117);
                    lv_roller_set_options(obj, "默认1\n默认2\n默认3", LV_ROLLER_MODE_NORMAL);
                    widgets_array[33] = obj;
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_hydzf, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_add_event_cb(obj, event_handler_cb_main_roller, LV_EVENT_ALL, flowState);
                }
                {
                    // Slider_1
                    lv_obj_t *obj = lv_slider_create(parent_obj);
                    objects.slider_1 = obj;
                    lv_obj_set_pos(obj, -324, 24);
                    lv_obj_set_size(obj, 309, 33);
                    lv_slider_set_value(obj, 25, LV_ANIM_OFF);
                    widgets_array[34] = obj;
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_add_event_cb(obj, event_handler_cb_main_slider, LV_EVENT_ALL, flowState);
                }
                {
                    // Label_10
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.label_10 = obj;
                    lv_obj_set_pos(obj, -324, -55);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    widgets_array[35] = obj;
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &ui_font_hydzf, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text(obj, "屏幕亮度");
                }
            }
        }
    }
    
    tick_screen_main();
}

void tick_screen_main() {
    void *flowState = getFlowState(0, 0);
    (void)flowState;
}


static const char *screen_names[] = { "Main" };
static const char *object_names[] = { "main", "imgbutton_setting", "label_1", "container_1", "image_1", "image_2", "image_3", "image_4", "image_5", "image_6", "image_7", "image_8", "container_2", "image_liz", "image_sq", "image_lju", "image_2_nd", "image_b1", "image_b2", "image_check", "label_2", "label_west", "label_north", "label_east", "label_south", "label_3", "label_4", "label_5", "label_6", "label_7", "label_8", "panel_1", "label_9", "roller_1", "slider_1", "label_10" };


typedef void (*tick_screen_func_t)();
tick_screen_func_t tick_screen_funcs[] = {
    tick_screen_main,
};
void tick_screen(int screen_index) {
    tick_screen_funcs[screen_index]();
}
void tick_screen_by_id(enum ScreensEnum screenId) {
    tick_screen_funcs[screenId - 1]();
}

void create_screens() {
    eez_flow_init_screen_names(screen_names, sizeof(screen_names) / sizeof(const char *));
    eez_flow_init_object_names(object_names, sizeof(object_names) / sizeof(const char *));
    
    lv_disp_t *dispp = lv_disp_get_default();
    lv_theme_t *theme = lv_theme_default_init(dispp, lv_palette_main(LV_PALETTE_BLUE), lv_palette_main(LV_PALETTE_RED), true, LV_FONT_DEFAULT);
    lv_disp_set_theme(dispp, theme);
    
    create_screen_main();
}
