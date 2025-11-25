/**
 * @file awk_mal_render_adapter.c
 * @brief AWK渲染接口与MAL渲染接口的适配实现
 * @details 实现AWK SDK渲染回调到MAL层渲染接口的双向桥接，包括渲染绘制和生命周期回调
 */

#include <stdlib.h>
#include <string.h>
#include "mal_awk_convert.h"
#include "awk_system_adapter.h"
#include "awk_mal_render_adapter.h"

/************************** 全局适配器实例 **************************/

static mal_render_adapter_t g_render_adapter = {0};           //!< MAL渲染适配器实例
static mal_map_render_callback_t g_map_render_callback = {0}; //!< 地图渲染回调实例

/************************** 渲染适配器管理接口 **************************/

/**
 * @brief 初始化渲染适配器
 */
void awk_render_adapter_init(mal_render_adapter_t mal_render_adapter, 
                            mal_map_render_callback_t mal_map_render_callback)
{
    // 保存MAL层提供的适配器接口
    g_render_adapter = mal_render_adapter;
    g_map_render_callback = mal_map_render_callback;
}

/**
 * @brief 反初始化渲染适配器
 */
void awk_render_adapter_deinit(void)
{
    // 清理适配器实例
    memset(&g_render_adapter, 0, sizeof(g_render_adapter));
    memset(&g_map_render_callback, 0, sizeof(g_map_render_callback));
}

/************************** 渲染绘制适配实现 **************************/

/**
 * @brief 开始绘制适配
 */
void awk_render_begin_drawing_adapter(uint32_t map_id, awk_render_context_t status)
{
    if (g_render_adapter.begin_drawing) {
        mal_render_context_t mal_context = awk_to_mal_render_context_t(status);
        g_render_adapter.begin_drawing(map_id, mal_context);
    }
}

/**
 * @brief 提交绘制适配
 */
void awk_render_commit_drawing_adapter(uint32_t map_id)
{
    if (g_render_adapter.commit_drawing) {
        g_render_adapter.commit_drawing(map_id);
    }
}

/**
 * @brief 绘制点适配
 */
void awk_render_point_adapter(uint32_t map_id, awk_point_t *point, 
                             uint32_t point_size, const awk_paint_style_t *style)
{
    if (!g_render_adapter.draw_point || !point || point_size == 0 || !style) {
        return;
    }

    // 分配内存存储转换后的点坐标
    mal_point_t* mal_points = (mal_point_t*)awk_mem_malloc_adapter(sizeof(mal_point_t) * point_size);
    if (!mal_points) {
        return; // 内存分配失败
    }

    // 转换点坐标列表
    awk_to_mal_point_list_t(point, point_size, mal_points);
    
    // 转换绘制样式
    mal_paint_style_t mal_style;
    awk_to_mal_paint_style_t(style, &mal_style);
    
    // 调用MAL层绘制点接口
    g_render_adapter.draw_point(map_id, mal_points, point_size, &mal_style);
    
    // 释放临时内存
    awk_mem_free_adapter(mal_points);
}

/**
 * @brief 绘制折线适配
 */
void awk_render_polyline_adapter(uint32_t map_id, awk_point_t *points, 
                                uint32_t point_size, const awk_paint_style_t *style)
{
    if (!g_render_adapter.draw_polyline || !points || point_size == 0 || !style) {
        return;
    }

    // 分配内存存储转换后的点坐标
    mal_point_t* mal_points = (mal_point_t*)awk_mem_malloc_adapter(sizeof(mal_point_t) * point_size);
    if (!mal_points) {
        return; // 内存分配失败
    }

    // 转换点坐标列表
    awk_to_mal_point_list_t(points, point_size, mal_points);
    
    // 转换绘制样式
    mal_paint_style_t mal_style;
    awk_to_mal_paint_style_t(style, &mal_style);
    
    // 调用MAL层绘制折线接口
    g_render_adapter.draw_polyline(map_id, mal_points, point_size, &mal_style);
    
    // 释放临时内存
    awk_mem_free_adapter(mal_points);
}

/**
 * @brief 绘制多边形适配
 */
void awk_render_polygon_adapter(uint32_t map_id, awk_point_t *points, 
                               uint32_t point_size, const awk_paint_style_t *style)
{
    if (!g_render_adapter.draw_polygon || !points || point_size == 0 || !style) {
        return;
    }

    // 分配内存存储转换后的点坐标
    mal_point_t* mal_points = (mal_point_t*)awk_mem_malloc_adapter(sizeof(mal_point_t) * point_size);
    if (!mal_points) {
        return; // 内存分配失败
    }

    // 转换点坐标列表
    awk_to_mal_point_list_t(points, point_size, mal_points);
    
    // 转换绘制样式
    mal_paint_style_t mal_style;
    awk_to_mal_paint_style_t(style, &mal_style);
    
    // 调用MAL层绘制多边形接口
    g_render_adapter.draw_polygon(map_id, mal_points, point_size, &mal_style);
    
    // 释放临时内存
    awk_mem_free_adapter(mal_points);
}

/**
 * @brief 绘制位图适配
 */
void awk_render_bitmap_adapter(uint32_t map_id, awk_rect_area_t area, 
                              awk_bitmap_t bitmap, const awk_paint_style_t *style)
{
    if (!g_render_adapter.draw_bitmap) {
        return;
    }

    // 转换绘制区域
    mal_rect_area_t mal_area = awk_to_mal_rect_area_t(area);
    
    // 转换位图数据（浅拷贝）
    mal_bitmap_t mal_bitmap = awk_to_mal_bitmap_t(bitmap);
    
    // 转换绘制样式
    mal_paint_style_t mal_style;
    if (style) {
        awk_to_mal_paint_style_t(style, &mal_style);
    } else {
        memset(&mal_style, 0, sizeof(mal_style));
    }
    
    // 调用MAL层绘制位图接口
    g_render_adapter.draw_bitmap(map_id, mal_area, mal_bitmap, &mal_style);
}

/**
 * @brief 绘制文字适配
 */
void awk_render_draw_text_adapter(uint32_t map_id, awk_point_t center, 
                                 const char *text, const awk_paint_style_t *style)
{
    if (!g_render_adapter.draw_text || !text) {
        return;
    }

    // 转换中心点坐标
    mal_point_t mal_center = awk_to_mal_point_t(center);
    
    // 转换绘制样式
    mal_paint_style_t mal_style;
    if (style) {
        awk_to_mal_paint_style_t(style, &mal_style);
    } else {
        memset(&mal_style, 0, sizeof(mal_style));
    }
    
    // 调用MAL层绘制文字接口
    g_render_adapter.draw_text(map_id, mal_center, text, &mal_style);
}

/**
 * @brief 绘制颜色适配
 */
void awk_render_color_adapter(uint32_t map_id, awk_rect_area_t area, 
                             const awk_paint_style_t *style)
{
    if (!g_render_adapter.draw_color) {
        return;
    }

    // 转换绘制区域
    mal_rect_area_t mal_area = awk_to_mal_rect_area_t(area);
    
    // 转换绘制样式
    mal_paint_style_t mal_style;
    if (style) {
        awk_to_mal_paint_style_t(style, &mal_style);
    } else {
        memset(&mal_style, 0, sizeof(mal_style));
    }
    
    // 调用MAL层绘制颜色接口
    g_render_adapter.draw_color(map_id, mal_area, &mal_style);
}

/**
 * @brief 测量文字尺寸适配
 */
bool awk_render_measure_text_adapter(uint32_t map_id, const char *text, 
                                    const awk_paint_style_t *style, 
                                    int32_t *width, int32_t *ascender, int32_t *descender)
{
    if (!g_render_adapter.measure_text || !text || !width || !ascender || !descender) {
        return false;
    }

    // 转换绘制样式
    mal_paint_style_t mal_style;
    if (style) {
        awk_to_mal_paint_style_t(style, &mal_style);
    } else {
        memset(&mal_style, 0, sizeof(mal_style));
    }
    
    // 调用MAL层测量文字接口
    return g_render_adapter.measure_text(map_id, text, &mal_style, width, ascender, descender);
}

/************************** 渲染生命周期回调适配实现 **************************/

/**
 * @brief 点覆盖物开始绘制回调适配
 */
bool awk_map_on_point_begin_draw_callback(uint32_t map_id, int32_t guid)
{
    if (g_map_render_callback.on_point_begin_draw) {
        return g_map_render_callback.on_point_begin_draw(map_id, guid);
    }
    return true; // 默认允许绘制
}

/**
 * @brief 点覆盖物结束绘制回调适配
 */
void awk_map_on_point_end_draw_callback(uint32_t map_id, int32_t guid, int32_t status)
{
    if (g_map_render_callback.on_point_end_draw) {
        g_map_render_callback.on_point_end_draw(map_id, guid, status);
    }
}

/**
 * @brief 线覆盖物开始绘制回调适配
 */
bool awk_map_on_line_begin_draw_callback(uint32_t map_id, int32_t guid)
{
    if (g_map_render_callback.on_line_begin_draw) {
        return g_map_render_callback.on_line_begin_draw(map_id, guid);
    }
    return true; // 默认允许绘制
}

/**
 * @brief 线覆盖物结束绘制回调适配
 */
void awk_map_on_line_end_draw_callback(uint32_t map_id, int32_t guid, int32_t status)
{
    if (g_map_render_callback.on_line_end_draw) {
        g_map_render_callback.on_line_end_draw(map_id, guid, status);
    }
}

/**
 * @brief 面覆盖物开始绘制回调适配
 */
bool awk_map_on_polygon_begin_draw_callback(uint32_t map_id, int32_t guid)
{
    if (g_map_render_callback.on_polygon_begin_draw) {
        return g_map_render_callback.on_polygon_begin_draw(map_id, guid);
    }
    return true; // 默认允许绘制
}

/**
 * @brief 面覆盖物结束绘制回调适配
 */
void awk_map_on_polygon_end_draw_callback(uint32_t map_id, int32_t guid, int32_t status)
{
    if (g_map_render_callback.on_polygon_end_draw) {
        g_map_render_callback.on_polygon_end_draw(map_id, guid, status);
    }
}

/**
 * @brief Tile开始绘制回调适配
 */
bool awk_map_on_tile_begin_draw_callback(uint32_t map_id, uint32_t tile_x, 
                                        uint32_t tile_y, uint32_t zoom)
{
    if (g_map_render_callback.on_tile_begin_draw) {
        return g_map_render_callback.on_tile_begin_draw(map_id, tile_x, tile_y, zoom);
    }
    return true; // 默认允许绘制
}

/**
 * @brief Tile结束绘制回调适配
 */
void awk_map_on_tile_end_draw_callback(uint32_t map_id, uint32_t tile_x, 
                                      uint32_t tile_y, uint32_t zoom, int32_t status)
{
    if (g_map_render_callback.on_tile_end_draw) {
        g_map_render_callback.on_tile_end_draw(map_id, tile_x, tile_y, zoom, status);
    }
}

/**
 * @brief POI开始绘制回调适配
 */
bool awk_map_on_poi_begin_draw_callback(uint32_t map_id, uint32_t tile_x, 
                                       uint32_t tile_y, uint32_t zoom)
{
    if (g_map_render_callback.on_poi_begin_draw) {
        return g_map_render_callback.on_poi_begin_draw(map_id, tile_x, tile_y, zoom);
    }
    return true; // 默认允许绘制
}

/**
 * @brief POI结束绘制回调适配
 */
void awk_map_on_poi_end_draw_callback(uint32_t map_id, uint32_t tile_x, 
                                     uint32_t tile_y, uint32_t zoom, int32_t status)
{
    if (g_map_render_callback.on_poi_end_draw) {
        g_map_render_callback.on_poi_end_draw(map_id, tile_x, tile_y, zoom, status);
    }
}