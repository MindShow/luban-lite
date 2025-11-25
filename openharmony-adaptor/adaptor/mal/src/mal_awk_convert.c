/**
 * @file mal_awk_convert.c
 * @brief MAL层与AWK SDK数据类型转换实现
 * @details 实现MAL层与AWK SDK之间所有数据结构的双向转换功能
 */

#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "awk_system_adapter.h"
#include "mal_awk_convert.h"

/************************** 渲染数据转换实现 **************************/

/**
 * @brief AWK渲染上下文转MAL渲染上下文
 */
mal_render_context_t awk_to_mal_render_context_t(const awk_render_context_t src) {
    mal_render_context_t dst = {
        .width = src.width,
        .height = src.height
    };
    return dst;
}

/**
 * @brief AWK坐标点转MAL坐标点
 */
mal_point_t awk_to_mal_point_t(const awk_point_t src) {
    mal_point_t dst = {
        .x = src.x,
        .y = src.y
    };
    return dst;
}

/**
 * @brief AWK坐标点列表转MAL坐标点列表（深拷贝）
 */
void awk_to_mal_point_list_t(const awk_point_t* src, uint32_t point_size, mal_point_t* dst) {
    if (src == NULL || dst == NULL || point_size == 0) {
        return;
    }

    // 因为 awk_point_t 和 mal_point_t 均为 { int32_t x; int32_t y; }，大小相同, 可直接copy
    memcpy(dst, src, sizeof(mal_point_t) * point_size);
}

/**
 * @brief AWK绘制样式转MAL绘制样式
 */
void awk_to_mal_paint_style_t(const awk_paint_style_t* src, mal_paint_style_t* dst) {
    if (src == NULL || dst == NULL) {
        return;
    }

    // 基本样式属性
    dst->width = src->width;
    dst->color = src->color;
    dst->angle = src->angle;

    // 文字样式
    dst->text_style.align       = (mal_align_style_t)src->text_style.align;
    dst->text_style.font_size   = src->text_style.font_size;
    dst->text_style.font_weight = (mal_font_weight_t)src->text_style.font_weight;

    // 填充样式
    dst->fill_ttyle = (mal_fill_style_t)src->fill_ttyle;

    // 虚线样式
    dst->dash_style.painted_length   = src->dash_style.painted_length;
    dst->dash_style.unpainted_length = src->dash_style.unpainted_length;
    dst->dash_style.offset           = src->dash_style.offset;
}

/**
 * @brief AWK矩形区域转MAL矩形区域
 */
mal_rect_area_t awk_to_mal_rect_area_t(const awk_rect_area_t src) {
    mal_rect_area_t dst = {
        .x = src.x,
        .y = src.y,
        .width = src.width,
        .height = src.height
    };
    return dst;
}

/**
 * @brief AWK位图转MAL位图（浅拷贝）
 */
mal_bitmap_t awk_to_mal_bitmap_t(const awk_bitmap_t src) {
    mal_bitmap_t dst = {0};
    
    // 像素格式转换：枚举值一一对应，可直接强转
    dst.pixel_mode = (mal_pixel_mode_t)src.pixel_mode;
    
    // 浅拷贝 buffer 指针（不复制数据）
    dst.buffer = src.buffer;
    dst.buffer_size = src.buffer_size;
    
    // 其他字段直接赋值
    dst.width = src.width;
    dst.height = src.height;
    dst.stride = src.stride;
    dst.pre_multiplied = src.pre_multiplied;
    
    return dst;
}

/************************** 地图基础数据转换实现 **************************/

/**
 * @brief MAL视图参数转AWK视图参数
 */
awk_map_view_param_t mal_to_awk_map_view_param_t(mal_map_view_param_t src) {
    awk_map_view_param_t dst = {0};
    dst.port.width = src.port.width;
    dst.port.height = src.port.height;
    return dst;
}

/**
 * @brief MAL视口参数转AWK视口参数
 */
awk_map_view_port_t mal_to_awk_map_view_port_t(mal_map_view_port_t src) {
    awk_map_view_port_t dst = {
        .width = src.width,
        .height = src.height
    };
    return dst;
}

/**
 * @brief MAL坐标转AWK坐标
 */
awk_map_coord2d_t mal_to_awk_map_coord2d_t(mal_map_coord2d_t src) {
    awk_map_coord2d_t dst = {
        .lon = src.lon,
        .lat = src.lat
    };
    return dst;
}

/**
 * @brief AWK坐标转MAL坐标
 */
void awk_to_mal_map_coord2d_t(awk_map_coord2d_t* src, mal_map_coord2d_t* dst) {
    if (src == NULL || dst == NULL) {
        return;
    }
    dst->lon = src->lon;
    dst->lat = src->lat;
}

/**
 * @brief MAL纹理数据转AWK纹理数据（浅拷贝）
 */
void mal_to_awk_map_texture_data_t(const mal_map_texture_data_t* src, awk_map_texture_data_t* dst) {
    if (!src || !dst) return;
    
    // 直接浅拷贝，buffer由调用方管理
    dst->width = src->width;
    dst->height = src->height;
    dst->data = src->data;
    dst->format = src->format;
}

/**
 * @brief AWK地图姿态转MAL地图姿态
 */
void awk_to_mal_map_posture_t(awk_map_posture_t* src, mal_map_posture_t* dst) {
    if (src == NULL || dst == NULL) {
        return;
    }

    // 转换 map_center
    dst->map_center.lon = src->map_center.lon;
    dst->map_center.lat = src->map_center.lat;

    // 转换 view_port
    dst->view_port.width  = src->view_port.width;
    dst->view_port.height = src->view_port.height;

    // 转换 drawing_port
    dst->drawing_port.width  = src->drawing_port.width;
    dst->drawing_port.height = src->drawing_port.height;

    // 基本类型直接赋值
    dst->scale       = src->scale;
    dst->level       = src->level;
    dst->roll_angle  = src->roll_angle;
}

/************************** 覆盖物数据转换实现 **************************/

/**
 * @brief MAL点覆盖物转AWK点覆盖物
 */
void mal_to_awk_map_point_overlay_t(mal_map_point_overlay_t* src, awk_map_point_overlay_t* dst) {
    if (!src || !dst) return;
    
    // 基础覆盖物信息
    dst->base_overlay.geometry_type = (awk_map_overlay_type)src->base_overlay.geometry_type;
    dst->base_overlay.group_id      = src->base_overlay.group_id;
    dst->base_overlay.map_id        = src->base_overlay.map_id;
    dst->base_overlay.priority      = src->base_overlay.priority;
    dst->base_overlay.visible       = src->base_overlay.visible;
    dst->base_overlay.is_focus      = src->base_overlay.is_focus;
    dst->base_overlay.min_level     = src->base_overlay.min_level;
    dst->base_overlay.max_level     = src->base_overlay.max_level;
    dst->base_overlay.guid          = src->base_overlay.guid;

    // 位置和角度
    dst->position.lon = src->position.lon;
    dst->position.lat = src->position.lat;
    dst->angle = src->angle;
    
    // 可见性设置
    dst->icon_visible = src->icon_visible;
    dst->name_visible = src->name_visible;
    dst->bubble_visible = src->bubble_visible;

    // 普通状态标记 - icon纹理
    dst->normal_marker.icon_texture.texture_id = src->normal_marker.icon_texture.texture_id;
    dst->normal_marker.icon_texture.anchor_x   = src->normal_marker.icon_texture.anchor_x;
    dst->normal_marker.icon_texture.anchor_y   = src->normal_marker.icon_texture.anchor_y;
    dst->normal_marker.icon_texture.scale      = src->normal_marker.icon_texture.scale;

    // 普通状态标记 - name纹理
    dst->normal_marker.name_texture.texture_id = src->normal_marker.name_texture.texture_id;
    dst->normal_marker.name_texture.anchor_x   = src->normal_marker.name_texture.anchor_x;
    dst->normal_marker.name_texture.anchor_y   = src->normal_marker.name_texture.anchor_y;
    dst->normal_marker.name_texture.scale      = src->normal_marker.name_texture.scale;

    // 普通状态标记 - 气泡纹理
    dst->normal_marker.bubble_texture.texture_id = src->normal_marker.bubble_texture.texture_id;
    dst->normal_marker.bubble_texture.anchor_x   = src->normal_marker.bubble_texture.anchor_x;
    dst->normal_marker.bubble_texture.anchor_y   = src->normal_marker.bubble_texture.anchor_y;
    dst->normal_marker.bubble_texture.scale      = src->normal_marker.bubble_texture.scale;

    // 焦点状态标记 - icon纹理
    dst->focus_marker.icon_texture.texture_id = src->focus_marker.icon_texture.texture_id;
    dst->focus_marker.icon_texture.anchor_x   = src->focus_marker.icon_texture.anchor_x;
    dst->focus_marker.icon_texture.anchor_y   = src->focus_marker.icon_texture.anchor_y;
    dst->focus_marker.icon_texture.scale      = src->focus_marker.icon_texture.scale;

    // 焦点状态标记 - name纹理
    dst->focus_marker.name_texture.texture_id = src->focus_marker.name_texture.texture_id;
    dst->focus_marker.name_texture.anchor_x   = src->focus_marker.name_texture.anchor_x;
    dst->focus_marker.name_texture.anchor_y   = src->focus_marker.name_texture.anchor_y;
    dst->focus_marker.name_texture.scale      = src->focus_marker.name_texture.scale;

    // 焦点状态标记 - 气泡纹理
    dst->focus_marker.bubble_texture.texture_id = src->focus_marker.bubble_texture.texture_id;
    dst->focus_marker.bubble_texture.anchor_x   = src->focus_marker.bubble_texture.anchor_x;
    dst->focus_marker.bubble_texture.anchor_y   = src->focus_marker.bubble_texture.anchor_y;
    dst->focus_marker.bubble_texture.scale      = src->focus_marker.bubble_texture.scale;
}

/**
 * @brief AWK点覆盖物转MAL点覆盖物
 */
void awk_to_mal_map_point_overlay_t(awk_map_point_overlay_t* src, mal_map_point_overlay_t* dst) {
    if (!src || !dst) return;
    
    // 基础覆盖物信息
    dst->base_overlay.geometry_type = (mal_map_overlay_type)src->base_overlay.geometry_type;
    dst->base_overlay.group_id      = src->base_overlay.group_id;
    dst->base_overlay.map_id        = src->base_overlay.map_id;
    dst->base_overlay.priority      = src->base_overlay.priority;
    dst->base_overlay.visible       = src->base_overlay.visible;
    dst->base_overlay.is_focus      = src->base_overlay.is_focus;
    dst->base_overlay.min_level     = src->base_overlay.min_level;
    dst->base_overlay.max_level     = src->base_overlay.max_level;
    dst->base_overlay.guid          = src->base_overlay.guid;

    // 位置和角度
    dst->position.lon = src->position.lon;
    dst->position.lat = src->position.lat;
    dst->angle = src->angle;
    
    // 可见性设置
    dst->icon_visible = src->icon_visible;
    dst->name_visible = src->name_visible;
    dst->bubble_visible = src->bubble_visible;

    // 普通状态标记 - icon纹理
    dst->normal_marker.icon_texture.texture_id = src->normal_marker.icon_texture.texture_id;
    dst->normal_marker.icon_texture.anchor_x   = src->normal_marker.icon_texture.anchor_x;
    dst->normal_marker.icon_texture.anchor_y   = src->normal_marker.icon_texture.anchor_y;
    dst->normal_marker.icon_texture.scale      = src->normal_marker.icon_texture.scale;

    // 普通状态标记 - name纹理
    dst->normal_marker.name_texture.texture_id = src->normal_marker.name_texture.texture_id;
    dst->normal_marker.name_texture.anchor_x   = src->normal_marker.name_texture.anchor_x;
    dst->normal_marker.name_texture.anchor_y   = src->normal_marker.name_texture.anchor_y;
    dst->normal_marker.name_texture.scale      = src->normal_marker.name_texture.scale;

    // 普通状态标记 - 气泡纹理
    dst->normal_marker.bubble_texture.texture_id = src->normal_marker.bubble_texture.texture_id;
    dst->normal_marker.bubble_texture.anchor_x   = src->normal_marker.bubble_texture.anchor_x;
    dst->normal_marker.bubble_texture.anchor_y   = src->normal_marker.bubble_texture.anchor_y;
    dst->normal_marker.bubble_texture.scale      = src->normal_marker.bubble_texture.scale;

    // 焦点状态标记 - icon纹理
    dst->focus_marker.icon_texture.texture_id = src->focus_marker.icon_texture.texture_id;
    dst->focus_marker.icon_texture.anchor_x   = src->focus_marker.icon_texture.anchor_x;
    dst->focus_marker.icon_texture.anchor_y   = src->focus_marker.icon_texture.anchor_y;
    dst->focus_marker.icon_texture.scale      = src->focus_marker.icon_texture.scale;

    // 焦点状态标记 - name纹理
    dst->focus_marker.name_texture.texture_id = src->focus_marker.name_texture.texture_id;
    dst->focus_marker.name_texture.anchor_x   = src->focus_marker.name_texture.anchor_x;
    dst->focus_marker.name_texture.anchor_y   = src->focus_marker.name_texture.anchor_y;
    dst->focus_marker.name_texture.scale      = src->focus_marker.name_texture.scale;

    // 焦点状态标记 - 气泡纹理
    dst->focus_marker.bubble_texture.texture_id = src->focus_marker.bubble_texture.texture_id;
    dst->focus_marker.bubble_texture.anchor_x   = src->focus_marker.bubble_texture.anchor_x;
    dst->focus_marker.bubble_texture.anchor_y   = src->focus_marker.bubble_texture.anchor_y;
    dst->focus_marker.bubble_texture.scale      = src->focus_marker.bubble_texture.scale;
}

/**
 * @brief MAL线覆盖物转AWK线覆盖物（浅拷贝）
 */
void mal_to_awk_map_polyline_overlay_t(mal_map_polyline_overlay_t* src, awk_map_polyline_overlay_t* dst) {
    if (!src || !dst) {
        return;
    }

    // base_overlay
    dst->base_overlay.geometry_type = (awk_map_overlay_type)src->base_overlay.geometry_type;
    dst->base_overlay.group_id      = src->base_overlay.group_id;
    dst->base_overlay.map_id        = src->base_overlay.map_id;
    dst->base_overlay.priority      = src->base_overlay.priority;
    dst->base_overlay.visible       = src->base_overlay.visible;
    dst->base_overlay.is_focus      = src->base_overlay.is_focus;
    dst->base_overlay.min_level     = src->base_overlay.min_level;
    dst->base_overlay.max_level     = src->base_overlay.max_level;
    dst->base_overlay.guid          = src->base_overlay.guid;

    // 浅拷贝：直接复用指针(数据大小一致，所以可以直接不深拷贝)
    dst->points            = (awk_map_coord2d_t*)src->points;           // 类型强转，结构体布局相同
    dst->point_size        = src->point_size;
    dst->point_flags       = src->point_flags;                         // uint8_t* 兼容
    dst->point_flags_size  = src->point_flags_size;

    dst->tolerance           = src->tolerance;
    dst->max_keep_point_size = src->max_keep_point_size;

    // normal_marker
    dst->normal_marker.line_width            = src->normal_marker.line_width;
    dst->normal_marker.line_color            = src->normal_marker.line_color;
    dst->normal_marker.border_width          = src->normal_marker.border_width;
    dst->normal_marker.border_color          = src->normal_marker.border_color;
    dst->normal_marker.dash_painted_length   = src->normal_marker.dash_painted_length;
    dst->normal_marker.dash_unpainted_length = src->normal_marker.dash_unpainted_length;
    dst->normal_marker.dash_offset           = src->normal_marker.dash_offset;
    dst->normal_marker.use_dash              = src->normal_marker.use_dash;

    // focus_marker
    dst->focus_marker.line_width            = src->focus_marker.line_width;
    dst->focus_marker.line_color            = src->focus_marker.line_color;
    dst->focus_marker.border_width          = src->focus_marker.border_width;
    dst->focus_marker.border_color          = src->focus_marker.border_color;
    dst->focus_marker.dash_painted_length   = src->focus_marker.dash_painted_length;
    dst->focus_marker.dash_unpainted_length = src->focus_marker.dash_unpainted_length;
    dst->focus_marker.dash_offset           = src->focus_marker.dash_offset;
    dst->focus_marker.use_dash              = src->focus_marker.use_dash;
}

/**
 * @brief AWK线覆盖物转MAL线覆盖物（浅拷贝）
 */
void awk_to_mal_map_polyline_overlay_t(awk_map_polyline_overlay_t* src, mal_map_polyline_overlay_t* dst) {
    if (!src || !dst) {
        return;
    }

    // base_overlay
    dst->base_overlay.geometry_type = (mal_map_overlay_type)src->base_overlay.geometry_type;
    dst->base_overlay.group_id      = src->base_overlay.group_id;
    dst->base_overlay.map_id        = src->base_overlay.map_id;
    dst->base_overlay.priority      = src->base_overlay.priority;
    dst->base_overlay.visible       = src->base_overlay.visible;
    dst->base_overlay.is_focus      = src->base_overlay.is_focus;
    dst->base_overlay.min_level     = src->base_overlay.min_level;
    dst->base_overlay.max_level     = src->base_overlay.max_level;
    dst->base_overlay.guid          = src->base_overlay.guid;

    // 浅拷贝：直接复用指针（结构体布局相同，可安全强转）
    dst->points            = (mal_map_coord2d_t*)src->points;
    dst->point_size        = src->point_size;
    dst->point_flags       = src->point_flags;  // uint8_t* 类型一致
    dst->point_flags_size  = src->point_flags_size;

    dst->tolerance           = src->tolerance;
    dst->max_keep_point_size = src->max_keep_point_size;

    // normal_marker
    dst->normal_marker.line_width            = src->normal_marker.line_width;
    dst->normal_marker.line_color            = src->normal_marker.line_color;
    dst->normal_marker.border_width          = src->normal_marker.border_width;
    dst->normal_marker.border_color          = src->normal_marker.border_color;
    dst->normal_marker.dash_painted_length   = src->normal_marker.dash_painted_length;
    dst->normal_marker.dash_unpainted_length = src->normal_marker.dash_unpainted_length;
    dst->normal_marker.dash_offset           = src->normal_marker.dash_offset;
    dst->normal_marker.use_dash              = src->normal_marker.use_dash;

    // focus_marker
    dst->focus_marker.line_width            = src->focus_marker.line_width;
    dst->focus_marker.line_color            = src->focus_marker.line_color;
    dst->focus_marker.border_width          = src->focus_marker.border_width;
    dst->focus_marker.border_color          = src->focus_marker.border_color;
    dst->focus_marker.dash_painted_length   = src->focus_marker.dash_painted_length;
    dst->focus_marker.dash_unpainted_length = src->focus_marker.dash_unpainted_length;
    dst->focus_marker.dash_offset           = src->focus_marker.dash_offset;
    dst->focus_marker.use_dash              = src->focus_marker.use_dash;
}

/**
 * @brief MAL面覆盖物转AWK面覆盖物（浅拷贝）
 */
void mal_to_awk_map_polygon_overlay_t(mal_map_polygon_overlay_t* src, awk_map_polygon_overlay_t* dst) {
    if (!src || !dst) return;

    // base_overlay
    dst->base_overlay.geometry_type = (awk_map_overlay_type)src->base_overlay.geometry_type;
    dst->base_overlay.group_id      = src->base_overlay.group_id;
    dst->base_overlay.map_id        = src->base_overlay.map_id;
    dst->base_overlay.priority      = src->base_overlay.priority;
    dst->base_overlay.visible       = src->base_overlay.visible;
    dst->base_overlay.is_focus      = src->base_overlay.is_focus;
    dst->base_overlay.min_level     = src->base_overlay.min_level;
    dst->base_overlay.max_level     = src->base_overlay.max_level;
    dst->base_overlay.guid          = src->base_overlay.guid;

    // 浅拷贝指针（关键！）
    dst->points      = (awk_map_coord2d_t*)src->points;  // 安全：结构体布局相同
    dst->point_size  = src->point_size;
    dst->color       = src->color;
}

/**
 * @brief AWK面覆盖物转MAL面覆盖物（浅拷贝）
 */
void awk_to_mal_map_polygon_overlay_t(awk_map_polygon_overlay_t* src, mal_map_polygon_overlay_t* dst) {
    if (!src || !dst) return;

    // base_overlay
    dst->base_overlay.geometry_type = (mal_map_overlay_type)src->base_overlay.geometry_type;
    dst->base_overlay.group_id      = src->base_overlay.group_id;
    dst->base_overlay.map_id        = src->base_overlay.map_id;
    dst->base_overlay.priority      = src->base_overlay.priority;
    dst->base_overlay.visible       = src->base_overlay.visible;
    dst->base_overlay.is_focus      = src->base_overlay.is_focus;
    dst->base_overlay.min_level     = src->base_overlay.min_level;
    dst->base_overlay.max_level     = src->base_overlay.max_level;
    dst->base_overlay.guid          = src->base_overlay.guid;

    // 浅拷贝指针
    dst->points      = (mal_map_coord2d_t*)src->points;
    dst->point_size  = src->point_size;
    dst->color       = src->color;
}

/************************** 回调函数转换实现 **************************/

/**
 * @brief MAL渲染回调转AWK渲染回调
 */
awk_map_render_callback_t mal_to_awk_map_render_callback_t(mal_map_render_callback_t src) {
    awk_map_render_callback_t dst = {0};
    
    // 点覆盖物回调
    dst.on_point_begin_draw = src.on_point_begin_draw;
    dst.on_point_end_draw   = src.on_point_end_draw;

    // 线覆盖物回调
    dst.on_line_begin_draw = src.on_line_begin_draw;
    dst.on_line_end_draw   = src.on_line_end_draw;

    // 面覆盖物回调
    dst.on_polygon_begin_draw = src.on_polygon_begin_draw;
    dst.on_polygon_end_draw   = src.on_polygon_end_draw;

    // Tile 绘制回调
    dst.on_tile_begin_draw = src.on_tile_begin_draw;
    dst.on_tile_end_draw   = src.on_tile_end_draw;

    // POI 绘制回调
    dst.on_poi_begin_draw = src.on_poi_begin_draw;
    dst.on_poi_end_draw   = src.on_poi_end_draw;

    // 在线地图加载接口暂时先未适配，待有需要增加
    dst.on_tile_begin_download  = NULL;
    dst.on_poi_begin_download   = NULL;
    dst.on_tile_end_download    = NULL;
    dst.on_poi_end_download     = NULL;
    
    return dst;
}

/************************** 导航数据转换实现 **************************/

/**
 * @brief MAL导航配置转AWK导航配置
 */
void mal_to_awk_navigation_config_t(const mal_map_navigation_config_t* src, awk_navigation_config_t* dst) {
    if (!src || !dst) return;
    
    dst->path_width = src->path_width;
    dst->path_color = src->path_color;
    dst->traveled_color = src->traveled_color;
    dst->position_marker_size = src->position_marker_size;
    // 注意：show_turn_guidance, vibration_intensity, auto_reroute 可能需要在AWK层有对应字段
}

/**
 * @brief AWK转向提示转MAL转向提示
 */
void awk_to_mal_turn_guidance_t(const awk_turn_guidance_t* src, mal_map_turn_guidance_t* dst) {
    if (!src || !dst) return;
    
    dst->distance_to_next = src->distance_to_next;
    dst->turn_type = src->turn_type;
    
    // 安全拷贝字符串
    if (src->turn_instruction) {
        strncpy(dst->turn_instruction, src->turn_instruction, sizeof(dst->turn_instruction) - 1);
        dst->turn_instruction[sizeof(dst->turn_instruction) - 1] = '\0';
    } else {
        dst->turn_instruction[0] = '\0';
    }
}