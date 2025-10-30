#ifndef EEZ_LVGL_UI_SCREENS_H
#define EEZ_LVGL_UI_SCREENS_H

#include <lvgl/lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct _objects_t {
    lv_obj_t *main;
    lv_obj_t *imgbutton_setting;
    lv_obj_t *label_1;
    lv_obj_t *container_1;
    lv_obj_t *image_1;
    lv_obj_t *image_2;
    lv_obj_t *image_3;
    lv_obj_t *image_4;
    lv_obj_t *image_5;
    lv_obj_t *image_6;
    lv_obj_t *image_7;
    lv_obj_t *image_8;
    lv_obj_t *container_2;
    lv_obj_t *image_liz;
    lv_obj_t *image_sq;
    lv_obj_t *image_lju;
    lv_obj_t *image_2_nd;
    lv_obj_t *image_b1;
    lv_obj_t *image_b2;
    lv_obj_t *image_check;
    lv_obj_t *label_2;
    lv_obj_t *label_west;
    lv_obj_t *label_north;
    lv_obj_t *label_east;
    lv_obj_t *label_south;
    lv_obj_t *label_3;
    lv_obj_t *label_4;
    lv_obj_t *label_5;
    lv_obj_t *label_6;
    lv_obj_t *label_7;
    lv_obj_t *label_8;
    lv_obj_t *panel_1;
    lv_obj_t *label_9;
    lv_obj_t *roller_1;
    lv_obj_t *slider_1;
    lv_obj_t *label_10;
} objects_t;

extern lv_obj_t *widgets_array[36];
extern objects_t objects;

enum ScreensEnum {
    SCREEN_ID_MAIN = 1,
};

void create_screen_main();
void tick_screen_main();

void tick_screen_by_id(enum ScreensEnum screenId);
void tick_screen(int screen_index);

void create_screens();


#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_SCREENS_H*/