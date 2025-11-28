#include <stdlib.h>
#include <string.h>

#include "awk_system_adapter.h"
#include "mal_awk_convert.h"

#include "mal_common_defines.h"



// render部分数据转换(callback awk t0 mal)
mal_render_context_t awk_to_mal_render_context_t(const awk_render_context_t src) {
    mal_render_context_t dst = {
        .height = src.height,
        .width = src.width
    };
    return dst;
}

mal_point_t awk_to_mal_point_t(const awk_point_t src) {
    mal_point_t dst = {
        .x = src.x,
        .y = src.y
    };
    return dst;
}

// 指针类型不同，只能做深copy
void awk_to_mal_point_list_t(const awk_point_t* src, uint32_t point_size, mal_point_t* dst) {
    if (src == NULL || dst == NULL || point_size == 0) {
        return;
    }

    // 因为 awk_point_t 和 mal_point_t 均为 { double x; double y; }，大小相同, 可直接copy
    memcpy(dst, src, sizeof(mal_point_t) * point_size);
}

void awk_to_mal_paint_style_t(const awk_paint_style_t* src,mal_paint_style_t* dst) {
    if (src == NULL || dst == NULL) {
        return;
    }

    dst->width = src->width;
    dst->color = src->color;
    dst->angle = src->angle;

    // text_style
    dst->text_style.align       = (mal_align_style_t)src->text_style.align;
    dst->text_style.font_size   = src->text_style.font_size;
    dst->text_style.font_weight = (mal_font_weight_t)src->text_style.font_weight;

    // fill_ttyle（注意拼写一致）
    dst->fill_ttyle = (mal_fill_style_t)src->fill_ttyle;

    // dash_style
    dst->dash_style.painted_length   = src->dash_style.painted_length;
    dst->dash_style.unpainted_length = src->dash_style.unpainted_length;
    dst->dash_style.offset           = src->dash_style.offset;
}

mal_rect_area_t awk_to_mal_rect_area_t(const awk_rect_area_t src) {
    mal_rect_area_t dst = {
        .x = src.x,
        .y = src.y,
        .height = src.height,
        .width = src.width
    };
    return dst;
}

mal_bitmap_t awk_to_mal_bitmap_t(const awk_bitmap_t src) {
    // buffer由调用方管理，只做浅拷贝指针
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


// 地图部分数据转换(mal to awk & awk to mal) 
awk_map_view_param_t mal_to_awk_map_view_param_t(mal_map_view_param_t src) {
    awk_map_view_param_t dst = {0};
    dst.port.width = src.port.width;
    dst.port.height = src.port.height;
    return dst;
}

awk_map_view_port_t mal_to_awk_map_view_port_t(mal_map_view_port_t src) {
    awk_map_view_port_t dst = {
        .height = src.height,
        .width = src.width
    };
    return dst;
}

awk_map_coord2d_t mal_to_awk_map_coord2d_t(mal_map_coord2d_t src) {
    awk_map_coord2d_t dst = {
        .lat = src.lat,
        .lon = src.lon
    };
    return dst;
}

void awk_to_mal_map_coord2d_t(awk_map_coord2d_t* src, mal_map_coord2d_t* dst) {
    if (src == NULL || dst == NULL) {
        return;
    }
    dst->lon = src->lon;
    dst->lat = src->lat;
}


void  mal_to_awk_map_texture_data_t(const mal_map_texture_data_t* src, awk_map_texture_data_t* dst) {
    if (!src || !dst) return;
    dst->pixel_mode = (awk_pixel_mode_t)src->pixel_mode;
    // 直接浅copy
    dst->buffer = src->buffer;
    dst->buffer_size = src->buffer_size;
    dst->width = src->width;
    dst->height = src->height;
    dst->stride = src->stride;
    dst->pre_multiplied = src->pre_multiplied;
}

void mal_to_awk_map_point_overlay_t(mal_map_point_overlay_t* src, awk_map_point_overlay_t* dst) {
    if (!src || !dst) return;
    dst->base_overlay.geometry_type = (awk_map_overlay_type)src->base_overlay.geometry_type;
    dst->base_overlay.group_id      = src->base_overlay.group_id;
    dst->base_overlay.map_id        = src->base_overlay.map_id;
    dst->base_overlay.priority      = src->base_overlay.priority;
    dst->base_overlay.visible       = src->base_overlay.visible;
    dst->base_overlay.is_focus      = src->base_overlay.is_focus;
    dst->base_overlay.min_level     = src->base_overlay.min_level;
    dst->base_overlay.max_level     = src->base_overlay.max_level;
    dst->base_overlay.guid          = src->base_overlay.guid;

    dst->position.lon = src->position.lon;
    dst->position.lat = src->position.lat;

    dst->angle = src->angle;
    dst->icon_visible = src->icon_visible;
    dst->name_visible = src->name_visible;
    dst->bubble_visible = src->bubble_visible;

    // normal_marker
    dst->normal_marker.icon_texture.texture_id = src->normal_marker.icon_texture.texture_id;
    dst->normal_marker.icon_texture.anchor_x   = src->normal_marker.icon_texture.anchor_x;
    dst->normal_marker.icon_texture.anchor_y   = src->normal_marker.icon_texture.anchor_y;
    dst->normal_marker.icon_texture.scale      = src->normal_marker.icon_texture.scale;

    dst->normal_marker.name_texture.texture_id = src->normal_marker.name_texture.texture_id;
    dst->normal_marker.name_texture.anchor_x   = src->normal_marker.name_texture.anchor_x;
    dst->normal_marker.name_texture.anchor_y   = src->normal_marker.name_texture.anchor_y;
    dst->normal_marker.name_texture.scale      = src->normal_marker.name_texture.scale;

    dst->normal_marker.bubble_texture.texture_id = src->normal_marker.bubble_texture.texture_id;
    dst->normal_marker.bubble_texture.anchor_x   = src->normal_marker.bubble_texture.anchor_x;
    dst->normal_marker.bubble_texture.anchor_y   = src->normal_marker.bubble_texture.anchor_y;
    dst->normal_marker.bubble_texture.scale      = src->normal_marker.bubble_texture.scale;

    // focus_marker
    dst->focus_marker.icon_texture.texture_id = src->focus_marker.icon_texture.texture_id;
    dst->focus_marker.icon_texture.anchor_x   = src->focus_marker.icon_texture.anchor_x;
    dst->focus_marker.icon_texture.anchor_y   = src->focus_marker.icon_texture.anchor_y;
    dst->focus_marker.icon_texture.scale      = src->focus_marker.icon_texture.scale;

    dst->focus_marker.name_texture.texture_id = src->focus_marker.name_texture.texture_id;
    dst->focus_marker.name_texture.anchor_x   = src->focus_marker.name_texture.anchor_x;
    dst->focus_marker.name_texture.anchor_y   = src->focus_marker.name_texture.anchor_y;
    dst->focus_marker.name_texture.scale      = src->focus_marker.name_texture.scale;

    dst->focus_marker.bubble_texture.texture_id = src->focus_marker.bubble_texture.texture_id;
    dst->focus_marker.bubble_texture.anchor_x   = src->focus_marker.bubble_texture.anchor_x;
    dst->focus_marker.bubble_texture.anchor_y   = src->focus_marker.bubble_texture.anchor_y;
    dst->focus_marker.bubble_texture.scale      = src->focus_marker.bubble_texture.scale;
}

void awk_to_mal_map_point_overlay_t(awk_map_point_overlay_t* src, mal_map_point_overlay_t* dst) {
    if (!src || !dst) return;
    dst->base_overlay.geometry_type = (mal_map_overlay_type)src->base_overlay.geometry_type;
    dst->base_overlay.group_id      = src->base_overlay.group_id;
    dst->base_overlay.map_id        = src->base_overlay.map_id;
    dst->base_overlay.priority      = src->base_overlay.priority;
    dst->base_overlay.visible       = src->base_overlay.visible;
    dst->base_overlay.is_focus      = src->base_overlay.is_focus;
    dst->base_overlay.min_level     = src->base_overlay.min_level;
    dst->base_overlay.max_level     = src->base_overlay.max_level;
    dst->base_overlay.guid          = src->base_overlay.guid;

    dst->position.lon = src->position.lon;
    dst->position.lat = src->position.lat;

    dst->angle = src->angle;
    dst->icon_visible = src->icon_visible;
    dst->name_visible = src->name_visible;
    dst->bubble_visible = src->bubble_visible;

    // normal_marker
    dst->normal_marker.icon_texture.texture_id = src->normal_marker.icon_texture.texture_id;
    dst->normal_marker.icon_texture.anchor_x   = src->normal_marker.icon_texture.anchor_x;
    dst->normal_marker.icon_texture.anchor_y   = src->normal_marker.icon_texture.anchor_y;
    dst->normal_marker.icon_texture.scale      = src->normal_marker.icon_texture.scale;

    dst->normal_marker.name_texture.texture_id = src->normal_marker.name_texture.texture_id;
    dst->normal_marker.name_texture.anchor_x   = src->normal_marker.name_texture.anchor_x;
    dst->normal_marker.name_texture.anchor_y   = src->normal_marker.name_texture.anchor_y;
    dst->normal_marker.name_texture.scale      = src->normal_marker.name_texture.scale;

    dst->normal_marker.bubble_texture.texture_id = src->normal_marker.bubble_texture.texture_id;
    dst->normal_marker.bubble_texture.anchor_x   = src->normal_marker.bubble_texture.anchor_x;
    dst->normal_marker.bubble_texture.anchor_y   = src->normal_marker.bubble_texture.anchor_y;
    dst->normal_marker.bubble_texture.scale      = src->normal_marker.bubble_texture.scale;

    // focus_marker
    dst->focus_marker.icon_texture.texture_id = src->focus_marker.icon_texture.texture_id;
    dst->focus_marker.icon_texture.anchor_x   = src->focus_marker.icon_texture.anchor_x;
    dst->focus_marker.icon_texture.anchor_y   = src->focus_marker.icon_texture.anchor_y;
    dst->focus_marker.icon_texture.scale      = src->focus_marker.icon_texture.scale;

    dst->focus_marker.name_texture.texture_id = src->focus_marker.name_texture.texture_id;
    dst->focus_marker.name_texture.anchor_x   = src->focus_marker.name_texture.anchor_x;
    dst->focus_marker.name_texture.anchor_y   = src->focus_marker.name_texture.anchor_y;
    dst->focus_marker.name_texture.scale      = src->focus_marker.name_texture.scale;

    dst->focus_marker.bubble_texture.texture_id = src->focus_marker.bubble_texture.texture_id;
    dst->focus_marker.bubble_texture.anchor_x   = src->focus_marker.bubble_texture.anchor_x;
    dst->focus_marker.bubble_texture.anchor_y   = src->focus_marker.bubble_texture.anchor_y;
    dst->focus_marker.bubble_texture.scale      = src->focus_marker.bubble_texture.scale;
}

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

awk_map_render_callback_t mal_to_awk_map_render_callback_t(mal_map_render_callback_t src) {
    awk_map_render_callback_t dst = {0};
    // 点覆盖物
    dst.on_point_begin_draw = src.on_point_begin_draw;
    dst.on_point_end_draw   = src.on_point_end_draw;

    // 线覆盖物
    dst.on_line_begin_draw = src.on_line_begin_draw;
    dst.on_line_end_draw   = src.on_line_end_draw;

    // 面覆盖物
    dst.on_polygon_begin_draw = src.on_polygon_begin_draw;
    dst.on_polygon_end_draw   = src.on_polygon_end_draw;

    // Tile 绘制
    dst.on_tile_begin_draw = src.on_tile_begin_draw;
    dst.on_tile_end_draw   = src.on_tile_end_draw;

    // POI 绘制
    dst.on_poi_begin_draw = src.on_poi_begin_draw;
    dst.on_poi_end_draw   = src.on_poi_end_draw;

    // === MAL 没有的字段：设为 NULL 后续再增加 ===
    dst.on_tile_begin_download  = NULL;
    dst.on_poi_begin_download   = NULL;
    dst.on_tile_end_download    = NULL;
    dst.on_poi_end_download     = NULL;
    return dst;
}

void  awk_to_mal_map_posture_t(awk_map_posture_t* src ,mal_map_posture_t * dst) {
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



//添加代码的部分
//1.track info 相关转换
void awk_to_mal_map_track_info_t(const awk_map_track_info_t* src, mal_map_track_info_t* dst){
    if (!src || !dst) {
        return;
    }
    memset(dst, 0, sizeof(*dst));

    dst->name = mal_strdup(src->name);
    if (src->name && !dst->name) goto fail;

    dst->desc = mal_strdup(src->desc);
    if (src->desc && !dst->desc) goto fail;

    // 拷贝 points 数组
    if (src->points && src->point_size > 0) {
        dst->point_size = src->point_size;
        dst->points = (mal_map_coord2d_t*)awk_mem_malloc_adapter(dst->point_size * sizeof(mal_map_coord2d_t));
        if (!dst->points) goto fail;
        for (size_t i = 0; i < dst->point_size; ++i) {
            awk_to_mal_map_coord2d_t(&src->points[i], &dst->points[i]);
        }
    }

    // 拷贝 via_point_indexes 数组
    if (src->via_point_indexes && src->via_point_index_size > 0) {
        dst->via_point_index_size = src->via_point_index_size;
        dst->via_point_indexes = (int32_t*)awk_mem_malloc_adapter(dst->via_point_index_size * sizeof(int32_t));
        if (!dst->via_point_indexes) goto fail;
        memcpy(dst->via_point_indexes, src->via_point_indexes, dst->via_point_index_size * sizeof(int32_t));
    }

    // 拷贝 turn_points 数组
    if (src->turn_points && src->turn_point_size > 0) {
        dst->turn_point_size = src->turn_point_size;
        dst->turn_points = (mal_map_track_turn_point_info_t*)awk_mem_malloc_adapter(dst->turn_point_size * sizeof(mal_map_track_turn_point_info_t));
        if (!dst->turn_points) goto fail;
        for (size_t i = 0; i < dst->turn_point_size; ++i) {
            awk_to_mal_map_track_turn_point_info_t(&src->turn_points[i], &dst->turn_points[i]);
        }
    }

    return;

fail:
    // 清理已分配的资源
    if (dst->name) awk_mem_free_adapter((void*)dst->name);
    if (dst->desc) awk_mem_free_adapter((void*)dst->desc);
    if (dst->points) awk_mem_free_adapter(dst->points);
    if (dst->via_point_indexes) awk_mem_free_adapter(dst->via_point_indexes);
    if (dst->turn_points) {
        for(size_t i = 0; i < dst->turn_point_size; i++) {
             if(dst->turn_points[i].turn_message) {
                awk_mem_free_adapter(dst->turn_points[i].turn_message);
             }
             if(dst->turn_points[i].turn_location_message){
                 awk_mem_free_adapter(dst->turn_points[i].turn_location_message);
             }
        }
        awk_mem_free_adapter(dst->turn_points);
    }
    memset(dst, 0, sizeof(*dst)); 
    MAL_LOG_ERROR("Failed to convert awk_map_track_info_t to mal_map_track_info_t");
}
/**
 * @brief MAL → AWK：将 mal_map_track_info_t 数据复制到已分配的 awk_map_track_info_t 中
 * @param src 源数据（MAL 层）
 * @param dst 目标缓冲区（AWK 层，必须已分配）
 * @note  字符串为浅拷贝（指针赋值），生命周期由 src 管理；数组为深拷贝
 */
void mal_to_awk_map_track_info_t(const mal_map_track_info_t* src, awk_map_track_info_t* dst)
{
    if (!src || !dst) {
        return;
    }
    memset(dst, 0, sizeof(*dst));

    // 1. 拷贝字符串（浅拷贝：只赋指针）
    dst->name = src->name; 
    dst->desc = src->desc;

    // 2. 拷贝坐标点数组（深拷贝）
    if (src->points && src->point_size > 0) {
        dst->point_size = src->point_size;
        dst->points = (awk_map_coord2d_t*)awk_mem_malloc_adapter(dst->point_size * sizeof(awk_map_coord2d_t));
        if (dst->points) {
            for (size_t i = 0; i < dst->point_size; ++i) {
                dst->points[i] = mal_to_awk_map_coord2d_t(src->points[i]);
            }
        } else {
            dst->points = NULL;
            dst->point_size = 0;
        }
    }

    // 3. 拷贝途径点索引数组
    if (src->via_point_indexes && src->via_point_index_size > 0) {
        dst->via_point_index_size = src->via_point_index_size;
        dst->via_point_indexes = (int32_t*)awk_mem_malloc_adapter(dst->via_point_index_size * sizeof(int32_t));
        if (dst->via_point_indexes) {
            memcpy(dst->via_point_indexes, src->via_point_indexes,
                   dst->via_point_index_size * sizeof(int32_t));
        } else {
            dst->via_point_indexes = NULL;
            dst->via_point_index_size = 0;
        }
    }

    // 4. 拷贝转向点数组（深拷贝 + 子结构体转换）
    if (src->turn_points && src->turn_point_size > 0) {
        dst->turn_point_size = src->turn_point_size;
        dst->turn_points = (awk_map_track_turn_point_info_t*)awk_mem_malloc_adapter(
            dst->turn_point_size * sizeof(awk_map_track_turn_point_info_t));
        if (dst->turn_points) {
            for (size_t i = 0; i < dst->turn_point_size; ++i) {
                mal_to_awk_map_track_turn_point_info_t(&src->turn_points[i], &dst->turn_points[i]);
            }
        } else {
            dst->turn_points = NULL;
            dst->turn_point_size = 0;
        }
    }
}
//2. turn point info 转换
void awk_to_mal_map_track_turn_point_info_t(const awk_map_track_turn_point_info_t* src, mal_map_track_turn_point_info_t* dst) {
    if (!src || !dst) return;
    dst->index = src->index;
    dst->bear = src->bear;
    dst->turn_message = mal_strdup(src->turn_message); 
    dst->turn_location_message = mal_strdup(src->turn_location_message); 
}
void mal_to_awk_map_track_turn_point_info_t(const mal_map_track_turn_point_info_t* src, awk_map_track_turn_point_info_t* dst) {
    if (!src || !dst) return;
    dst->index = src->index;
    dst->bear = src->bear;
    dst->turn_message = src->turn_message; 
    dst->turn_location_message = src->turn_location_message;
}
//3.navi event info 转换
/**
 * @brief AWK → MAL：转换导航事件信息（深拷贝字符串）
 * @param src 源数据（AWK 层）
 * @param dst 目标缓冲区（MAL 层）
 */
void awk_to_mal_map_track_navi_event_info_t(const awk_map_track_navi_event_info_t* src, mal_map_track_navi_event_info_t* dst) {
    if (!src || !dst) return;
    dst->event_type = (mal_map_track_navi_event_type)src->event_type;
    dst->point_type = (mal_map_track_point_type)src->point_type;
    dst->point_index = src->point_index;
    dst->distance = src->distance;
    dst->turn_message = mal_strdup(src->turn_message); 
    dst->turn_location_message = mal_strdup(src->turn_location_message);
    dst->bear = src->bear;
}
/**
 * @brief MAL → AWK：转换导航事件信息（浅拷贝字符串指针）
 * @param src 源数据（MAL 层）
 * @param dst 目标缓冲区（AWK 层）
 */
void mal_to_awk_map_track_navi_event_info_t(const mal_map_track_navi_event_info_t* src, awk_map_track_navi_event_info_t* dst) {
    if (!src || !dst) return;
    dst->event_type = (awk_map_track_navi_event_type)src->event_type;
    dst->point_type = (awk_map_track_point_type)src->point_type;
    dst->point_index = src->point_index;
    dst->distance = src->distance;
    dst->turn_message = src->turn_message; 
    dst->turn_location_message = src->turn_location_message; 
    dst->bear = src->bear;
}
//4. track navi overlay 转换
/**
 * @brief AWK → MAL：转换轨迹导航覆盖物（深拷贝 track_info，其他字段逐项复制）
 * @param src 源数据（AWK 层）
 * @param dst 目标缓冲区（MAL 层，必须已分配）
 */
void awk_to_mal_map_track_navi_overlay_t(awk_map_track_navi_overlay_t* src, mal_map_track_navi_overlay_t* dst) {
    if (!src || !dst) return;
    
    awk_to_mal_map_base_overlay_t(&src->base_overlay, &dst->base_overlay);
    
    dst->track_info = (mal_map_track_info_t*)src->track_info;
   
    awk_to_mal_map_point_overlay_marker_t(&src->start_marker, &dst->start_marker);
    awk_to_mal_map_point_overlay_marker_t(&src->end_marker, &dst->end_marker);
    dst->custom_point_point_overlay_id = src->custom_point_point_overlay_id;
    awk_to_mal_map_track_plan_polyline_options_t(&src->plan_polyline_options, &dst->plan_polyline_options);
    awk_to_mal_map_track_real_polyline_options_t(&src->real_polyline_options, &dst->real_polyline_options);
    awk_to_mal_map_track_yaw_options_t(&src->yaw_options, &dst->yaw_options);
    
    awk_to_mal_map_track_navi_options_t(&src->navi_options, &dst->navi_options);
}
/**
 * @brief MAL → AWK：转换轨迹导航覆盖物（浅拷贝字符串，动态数组另分配）
 * @param src 源数据（MAL 层）
 * @param dst 目标缓冲区（AWK 层，必须已分配）
 */
void mal_to_awk_map_track_navi_overlay_t(mal_map_track_navi_overlay_t* src, awk_map_track_navi_overlay_t* dst) {
    if (!src || !dst) return;
    
    mal_to_awk_map_base_overlay_t(&src->base_overlay, &dst->base_overlay);
    
    dst->track_info = (awk_map_track_info_t*)src->track_info;
    
    mal_to_awk_map_point_overlay_marker_t(&src->start_marker, &dst->start_marker);
    mal_to_awk_map_point_overlay_marker_t(&src->end_marker, &dst->end_marker);
    dst->custom_point_point_overlay_id = src->custom_point_point_overlay_id;
    mal_to_awk_map_track_plan_polyline_options_t(&src->plan_polyline_options, &dst->plan_polyline_options);
    mal_to_awk_map_track_real_polyline_options_t(&src->real_polyline_options, &dst->real_polyline_options);
    mal_to_awk_map_track_yaw_options_t(&src->yaw_options, &dst->yaw_options);
    
    mal_to_awk_map_track_navi_options_t(&src->navi_options, &dst->navi_options);
}
//5. options 结构体转换
/**
 * @brief AWK → MAL：转换 track navigation options（深拷贝所有动态数组）
 * @param src 源数据（AWK 层）
 * @param dst 目标缓冲区（MAL 层，必须已分配）
 */
void awk_to_mal_map_track_navi_options_t(const awk_map_track_navi_options_t* src, mal_map_track_navi_options_t* dst)
{
    if (!src || !dst) return;

    memset(dst, 0, sizeof(*dst));

    // 1. 基本字段直接赋值
    dst->point_correcttion_threshold  = src->point_correcttion_threshold;
    dst->navi_event_distance_threshold  = src->navi_event_distance_threshold;
    dst->navi_calc_sampling  = src->navi_calc_sampling;

    // 2. pass_point_icon 数组
    if (src->pass_point_icon && src->pass_point_icon_size > 0) {
        dst->pass_point_icon_size = src->pass_point_icon_size;
        dst->pass_point_icon = (mal_map_point_overlay_marker_t*)awk_mem_malloc_adapter( dst->pass_point_icon_size * sizeof(mal_map_point_overlay_marker_t));
        if (dst->pass_point_icon) {
            for (size_t i = 0; i < dst->pass_point_icon_size; ++i) {
                awk_to_mal_map_point_overlay_marker_t(&src->pass_point_icon[i], &dst->pass_point_icon[i]);
            }
        }
    }

    // 3. turn_point_icon 数组
    if (src->turn_point_icon && src->turn_point_icon_size > 0) {
        dst->turn_point_icon_size = src->turn_point_icon_size;
        dst->turn_point_icon = (mal_map_point_overlay_marker_t*)awk_mem_malloc_adapter( dst->turn_point_icon_size * sizeof(mal_map_point_overlay_marker_t));
        if (dst->turn_point_icon) {
            for (size_t i = 0; i < dst->turn_point_icon_size; ++i) {
                awk_to_mal_map_point_overlay_marker_t(&src->turn_point_icon[i], &dst->turn_point_icon[i]);
            }
        }
    }

    // 4. pass_point_around_threshold（double 数组）
    if (src->pass_point_around_threshold && src->pass_point_around_threshold_size > 0) {
        dst->pass_point_around_threshold_size = src->pass_point_around_threshold_size;
        dst->pass_point_around_threshold = (double*)awk_mem_malloc_adapter(dst->pass_point_around_threshold_size * sizeof(double));
        if (dst->pass_point_around_threshold) {
            memcpy(dst->pass_point_around_threshold, src->pass_point_around_threshold,dst->pass_point_around_threshold_size * sizeof(double));
        }
    }

    // 5. turn_point_around_threshold
    if (src->turn_point_around_threshold && src->turn_point_around_threshold_size > 0) {
        dst->turn_point_around_threshold_size = src->turn_point_around_threshold_size;
        dst->turn_point_around_threshold = (double*)awk_mem_malloc_adapter(dst->turn_point_around_threshold_size * sizeof(double));
        if (dst->turn_point_around_threshold) {
            memcpy(dst->turn_point_around_threshold, src->turn_point_around_threshold, dst->turn_point_around_threshold_size * sizeof(double));
        }
    }
}
/**
 * @brief MAL → AWK：转换 track navigation options（浅拷贝指针，不分配新内存）
 * @param src 源数据（MAL 层）
 * @param dst 目标缓冲区（AWK 层，必须已分配）
 */
void mal_to_awk_map_track_navi_options_t(const mal_map_track_navi_options_t* src, awk_map_track_navi_options_t* dst)
{
    if (!src || !dst) return;

    // 清零目标结构体
    memset(dst, 0, sizeof(*dst));

    // 1. 基本字段
    dst->point_correcttion_threshold     = src->point_correcttion_threshold;
    dst->navi_event_distance_threshold   = src->navi_event_distance_threshold;
    dst->navi_calc_sampling              = src->navi_calc_sampling;

    // 2. pass_point_icon：需要深拷贝每个 marker
    if (src->pass_point_icon && src->pass_point_icon_size > 0) {
        dst->pass_point_icon_size = src->pass_point_icon_size;
        dst->pass_point_icon = (awk_map_point_overlay_marker_t*)awk_mem_malloc_adapter(
            dst->pass_point_icon_size * sizeof(awk_map_point_overlay_marker_t));
        if (dst->pass_point_icon) {
            for (size_t i = 0; i < dst->pass_point_icon_size; ++i) {
                mal_to_awk_map_point_overlay_marker_t(&src->pass_point_icon[i], &dst->pass_point_icon[i]);
            }
        } else {
            dst->pass_point_icon = NULL;
            dst->pass_point_icon_size = 0;
        }
    }

    // 3. turn_point_icon
    if (src->turn_point_icon && src->turn_point_icon_size > 0) {
        dst->turn_point_icon_size = src->turn_point_icon_size;
        dst->turn_point_icon = (awk_map_point_overlay_marker_t*)awk_mem_malloc_adapter(
            dst->turn_point_icon_size * sizeof(awk_map_point_overlay_marker_t));
        if (dst->turn_point_icon) {
            for (size_t i = 0; i < dst->turn_point_icon_size; ++i) {
                mal_to_awk_map_point_overlay_marker_t(&src->turn_point_icon[i], &dst->turn_point_icon[i]);
            }
        } else {
            dst->turn_point_icon = NULL;
            dst->turn_point_icon_size = 0;
        }
    }

    // 4. around thresholds
    dst->pass_point_around_threshold  = src->pass_point_around_threshold;
    dst->pass_point_around_threshold_size = src->pass_point_around_threshold_size;
    dst->turn_point_around_threshold  = src->turn_point_around_threshold;
    dst->turn_point_around_threshold_size = src->turn_point_around_threshold_size;
}
/**
 * @brief AWK → MAL：转换偏航参数选项
 * @param src 源数据（AWK 层）
 * @param dst 目标缓冲区（MAL 层，必须已分配）
 */
void awk_to_mal_map_track_yaw_options_t(const awk_map_track_yaw_options_t* src, mal_map_track_yaw_options_t* dst)
{
    if (!src || !dst) return;

    memset(dst, 0, sizeof(*dst));

    // 1. 基本字段直接赋值
    dst->yaw_threshold         = src->yaw_threshold;
    dst->is_show_yaw_polyline  = src->is_show_yaw_polyline;
    dst->show_arrow            = src->show_arrow;

    // 2. 纹理标记转换
    awk_to_mal_map_line_overlay_marker_t(&src->yaw_polyline_marker, &dst->yaw_polyline_marker);
    awk_to_mal_map_point_overlay_marker_t(&src->arrow_marker, &dst->arrow_marker);
}
/**
 * @brief MAL → AWK：转换偏航参数选项
 * @param src 源数据（MAL 层）
 * @param dst 目标缓冲区（AWK 层，必须已分配）
 */
void mal_to_awk_map_track_yaw_options_t(const mal_map_track_yaw_options_t* src, awk_map_track_yaw_options_t* dst)
{
    if (!src || !dst) return;

    memset(dst, 0, sizeof(*dst));

    // 1. 基本字段直接赋值
    dst->yaw_threshold         = src->yaw_threshold;
    dst->is_show_yaw_polyline  = src->is_show_yaw_polyline;
    dst->show_arrow            = src->show_arrow;

    // 2. 纹理标记转换
    mal_to_awk_map_line_overlay_marker_t(&src->yaw_polyline_marker, &dst->yaw_polyline_marker);
    mal_to_awk_map_point_overlay_marker_t(&src->arrow_marker, &dst->arrow_marker);
}

/**
 * @brief AWK → MAL：转换实走轨迹线选项
 * @param src 源数据（AWK 层）
 * @param dst 目标缓冲区（MAL 层，必须已分配）
 */
void awk_to_mal_map_track_real_polyline_options_t(const awk_map_track_real_polyline_options_t* src,
                                                  mal_map_track_real_polyline_options_t* dst)
{
    if (!src || !dst) return;

    memset(dst, 0, sizeof(*dst));

    // 1. 基本字段
    dst->show_arrow = src->show_arrow;

    // 2. 线覆盖物 marker
    awk_to_mal_map_line_overlay_marker_t(&src->real_polyline_marker, &dst->real_polyline_marker);

    // 3. 鱼骨箭头 marker
    awk_to_mal_map_point_overlay_marker_t(&src->arrow_marker, &dst->arrow_marker);
}
/**
 * @brief MAL → AWK：转换实走轨迹线选项
 * @param src 源数据（MAL 层）
 * @param dst 目标缓冲区（AWK 层，必须已分配）
 */
void mal_to_awk_map_track_real_polyline_options_t(const mal_map_track_real_polyline_options_t* src,
                                                  awk_map_track_real_polyline_options_t* dst)
{
    if (!src || !dst) return;

    // 清零目标结构体
    memset(dst, 0, sizeof(*dst));

    // 1. 基本字段
    dst->show_arrow = src->show_arrow;

    // 2. 线覆盖物 marker
    mal_to_awk_map_line_overlay_marker_t(&src->real_polyline_marker, &dst->real_polyline_marker);

    // 3. 鱼骨箭头 marker
    mal_to_awk_map_point_overlay_marker_t(&src->arrow_marker, &dst->arrow_marker);
}
/**
 * @brief AWK → MAL：转换规划轨迹线选项（深拷贝 point_flags 数组）
 * @param src 源数据（AWK 层）
 * @param dst 目标缓冲区（MAL 层，必须已分配）
 */
void awk_to_mal_map_track_plan_polyline_options_t(const awk_map_track_plan_polyline_options_t* src,
                                                  mal_map_track_plan_polyline_options_t* dst)
{
    if (!src || !dst) return;

    // 清零目标结构体
    memset(dst, 0, sizeof(*dst));

    // 1. 基本字段
    dst->show_arrow = src->show_arrow;

    // 2. 线 marker
    awk_to_mal_map_line_overlay_marker_t(&src->plan_polyline_marker, &dst->plan_polyline_marker);

    // 3. 箭头 marker
    awk_to_mal_map_point_overlay_marker_t(&src->arrow_marker, &dst->arrow_marker);

    // 4. point_flags 数组：需要深拷贝
    if (src->point_flags && src->point_flags_size > 0) {
        dst->point_flags_size = src->point_flags_size;
        dst->point_flags = (uint8_t*)awk_mem_malloc_adapter(dst->point_flags_size * sizeof(uint8_t));
        if (dst->point_flags) {
            memcpy(dst->point_flags, src->point_flags, dst->point_flags_size * sizeof(uint8_t));
        } else {
            dst->point_flags = NULL;
            dst->point_flags_size = 0;
        }
    }
}
/**
 * @brief MAL → AWK：转换规划轨迹线选项（浅拷贝 point_flags 指针）
 * @param src 源数据（MAL 层）
 * @param dst 目标缓冲区（AWK 层，必须已分配）
 */
void mal_to_awk_map_track_plan_polyline_options_t(const mal_map_track_plan_polyline_options_t* src,
                                                  awk_map_track_plan_polyline_options_t* dst)
{
    if (!src || !dst) return;

    // 清零目标结构体
    memset(dst, 0, sizeof(*dst));

    // 1. 基本字段
    dst->show_arrow = src->show_arrow;

    // 2. 线 marker
    mal_to_awk_map_line_overlay_marker_t(&src->plan_polyline_marker, &dst->plan_polyline_marker);

    // 3. 箭头 marker
    mal_to_awk_map_point_overlay_marker_t(&src->arrow_marker, &dst->arrow_marker);

    // 4. point_flags：浅拷贝指针（AWK 层只读）
    dst->point_flags = src->point_flags;           
    dst->point_flags_size = src->point_flags_size;
}


void awk_to_mal_map_point_overlay_marker_t(const awk_map_point_overlay_marker_t* src, mal_map_point_overlay_marker_t* dst) {
    // 转换icon纹理信息
    dst->icon_texture.texture_id = src->icon_texture.texture_id;
    dst->icon_texture.anchor_x = src->icon_texture.anchor_x;
    dst->icon_texture.anchor_y = src->icon_texture.anchor_y;
    dst->icon_texture.scale = src->icon_texture.scale;

    // 转换name纹理信息
    dst->name_texture.texture_id = src->name_texture.texture_id;
    dst->name_texture.anchor_x = src->name_texture.anchor_x;
    dst->name_texture.anchor_y = src->name_texture.anchor_y;
    dst->name_texture.scale = src->name_texture.scale;

    // 转换气泡纹理信息
    dst->bubble_texture.texture_id = src->bubble_texture.texture_id;
    dst->bubble_texture.anchor_x = src->bubble_texture.anchor_x;
    dst->bubble_texture.anchor_y = src->bubble_texture.anchor_y;
    dst->bubble_texture.scale = src->bubble_texture.scale;
}
void mal_to_awk_map_point_overlay_marker_t(const mal_map_point_overlay_marker_t* src, awk_map_point_overlay_marker_t* dst) {
    // 转换icon纹理信息
    dst->icon_texture.texture_id = src->icon_texture.texture_id;
    dst->icon_texture.anchor_x = src->icon_texture.anchor_x;
    dst->icon_texture.anchor_y = src->icon_texture.anchor_y;
    dst->icon_texture.scale = src->icon_texture.scale;

    // 转换name纹理信息
    dst->name_texture.texture_id = src->name_texture.texture_id;
    dst->name_texture.anchor_x = src->name_texture.anchor_x;
    dst->name_texture.anchor_y = src->name_texture.anchor_y;
    dst->name_texture.scale = src->name_texture.scale;

    // 转换气泡纹理信息
    dst->bubble_texture.texture_id = src->bubble_texture.texture_id;
    dst->bubble_texture.anchor_x = src->bubble_texture.anchor_x;
    dst->bubble_texture.anchor_y = src->bubble_texture.anchor_y;
    dst->bubble_texture.scale = src->bubble_texture.scale;
}
void awk_to_mal_map_line_overlay_marker_t(const awk_map_line_overlay_marker_t* src, mal_map_line_overlay_marker_t* dst)
{
    if (!src || !dst) return;

    dst->line_width = src->line_width;
    dst->line_color = src->line_color;
    dst->border_width = src->border_width;
    dst->border_color   = src->border_color;
    dst->dash_painted_length  = src->dash_painted_length;
    dst->dash_unpainted_length   = src->dash_unpainted_length;
    dst->dash_offset  = src->dash_offset;
    dst->use_dash   = src->use_dash;
}

void mal_to_awk_map_line_overlay_marker_t(const mal_map_line_overlay_marker_t* src, awk_map_line_overlay_marker_t* dst)
{
    if (!src || !dst) return;

    // 清零目标
    memset(dst, 0, sizeof(*dst));

    // 字段反向映射 + 类型转换
    dst->line_width = src->line_width;
    dst->line_color = src->line_color;
    dst->border_width = src->border_width;
    dst->border_color   = src->border_color;
    dst->dash_painted_length  = src->dash_painted_length;
    dst->dash_unpainted_length   = src->dash_unpainted_length;
    dst->dash_offset  = src->dash_offset;
    dst->use_dash   = src->use_dash;
}

/** * @brief 释放由 awk_to_mal_map_track_info_t 分配的 mal_map_track_info_t 内存
 * @param info 指向要释放的 track_info 结构
 */
void awk_to_mal_map_track_info_free(mal_map_track_info_t* info) {
    if (!info) return;

    if (info->name) awk_mem_free_adapter((void*)info->name);
    if (info->desc) awk_mem_free_adapter((void*)info->desc);
    if (info->points) awk_mem_free_adapter(info->points);
    if (info->via_point_indexes) awk_mem_free_adapter(info->via_point_indexes);

    if (info->turn_points) {
        for(size_t i = 0; i < info->turn_point_size; i++) {
             if(info->turn_points[i].turn_message) awk_mem_free_adapter(info->turn_points[i].turn_message);
             if(info->turn_points[i].turn_location_message) awk_mem_free_adapter(info->turn_points[i].turn_location_message);
        }
        awk_mem_free_adapter(info->turn_points);
    }
}

char* mal_strdup(const char* str) {
    if (!str) return NULL;
    size_t len = strlen(str) + 1;
    char* copy = (char*)awk_mem_malloc_adapter(len);
    if (copy) {
        memcpy(copy, str, len);
    }
    return copy;
}