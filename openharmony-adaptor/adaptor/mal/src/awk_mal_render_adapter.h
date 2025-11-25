/**
 * @file awk_mal_render_adapter.h
 * @brief AWK渲染接口与MAL渲染接口的适配头文件
 * @details 提供AWK SDK渲染回调到MAL层渲染接口的双向桥接适配
 */

#ifndef __AWK_RENDER_ADAPTER_H__
#define __AWK_RENDER_ADAPTER_H__

#include <awk_adapter.h>
#include "mal_render_adapter.h"

#ifdef __cplusplus
extern "C" {
#endif

/************************** 渲染适配器初始化接口 **************************/

/**
 * @brief 初始化渲染适配器
 * @param mal_render_adapter MAL渲染适配器接口
 * @param mal_map_render_callback MAL地图渲染回调接口
 * @note 必须在AWK SDK初始化前调用
 */
void awk_render_adapter_init(mal_render_adapter_t mal_render_adapter, 
                            mal_map_render_callback_t mal_map_render_callback);

/**
 * @brief 反初始化渲染适配器
 * @note 在AWK SDK反初始化后调用，清理适配器资源
 */
void awk_render_adapter_deinit(void);

/************************** 渲染绘制适配接口 **************************/

/**
 * @brief 开始绘制适配
 * @param map_id 地图ID
 * @param status 渲染上下文状态
 */
void awk_render_begin_drawing_adapter(uint32_t map_id, awk_render_context_t status);

/**
 * @brief 提交绘制适配
 * @param map_id 地图ID
 */
void awk_render_commit_drawing_adapter(uint32_t map_id);

/**
 * @brief 绘制点适配
 * @param map_id 地图ID
 * @param point 点坐标数组
 * @param point_size 点数量
 * @param style 绘制样式
 */
void awk_render_point_adapter(uint32_t map_id, awk_point_t *point, 
                             uint32_t point_size, const awk_paint_style_t *style);

/**
 * @brief 绘制折线适配
 * @param map_id 地图ID
 * @param points 折线顶点数组
 * @param point_size 顶点数量
 * @param style 绘制样式
 */
void awk_render_polyline_adapter(uint32_t map_id, awk_point_t *points, 
                                uint32_t point_size, const awk_paint_style_t *style);

/**
 * @brief 绘制多边形适配
 * @param map_id 地图ID
 * @param points 多边形顶点数组
 * @param point_size 顶点数量
 * @param style 绘制样式
 */
void awk_render_polygon_adapter(uint32_t map_id, awk_point_t *points, 
                               uint32_t point_size, const awk_paint_style_t *style);

/**
 * @brief 绘制位图适配
 * @param map_id 地图ID
 * @param area 绘制区域
 * @param bitmap 位图数据
 * @param style 绘制样式
 */
void awk_render_bitmap_adapter(uint32_t map_id, awk_rect_area_t area, 
                              awk_bitmap_t bitmap, const awk_paint_style_t *style);

/**
 * @brief 绘制文字适配
 * @param map_id 地图ID
 * @param center 文字中心位置
 * @param text 文字内容
 * @param style 绘制样式
 */
void awk_render_draw_text_adapter(uint32_t map_id, awk_point_t center, 
                                 const char *text, const awk_paint_style_t *style);

/**
 * @brief 绘制颜色适配
 * @param map_id 地图ID
 * @param area 绘制区域
 * @param style 绘制样式
 */
void awk_render_color_adapter(uint32_t map_id, awk_rect_area_t area, 
                             const awk_paint_style_t *style);

/**
 * @brief 测量文字尺寸适配
 * @param map_id 地图ID
 * @param text 文字内容
 * @param style 文字样式
 * @param width 输出参数，文字宽度
 * @param ascender 输出参数，文字上行高度
 * @param descender 输出参数，文字下行高度
 * @return 测量成功返回true，失败返回false
 */
bool awk_render_measure_text_adapter(uint32_t map_id, const char *text, 
                                    const awk_paint_style_t *style, 
                                    int32_t *width, int32_t *ascender, int32_t *descender);

/************************** 渲染生命周期回调适配接口 **************************/

/**
 * @brief 点覆盖物开始绘制回调适配
 * @param map_id 地图ID
 * @param guid 覆盖物ID
 * @return 是否允许绘制，true允许，false禁止
 */
bool awk_map_on_point_begin_draw_callback(uint32_t map_id, int32_t guid);

/**
 * @brief 点覆盖物结束绘制回调适配
 * @param map_id 地图ID
 * @param guid 覆盖物ID
 * @param status 绘制状态，0成功，非0错误码
 */
void awk_map_on_point_end_draw_callback(uint32_t map_id, int32_t guid, int32_t status);

/**
 * @brief 线覆盖物开始绘制回调适配
 * @param map_id 地图ID
 * @param guid 覆盖物ID
 * @return 是否允许绘制，true允许，false禁止
 */
bool awk_map_on_line_begin_draw_callback(uint32_t map_id, int32_t guid);

/**
 * @brief 线覆盖物结束绘制回调适配
 * @param map_id 地图ID
 * @param guid 覆盖物ID
 * @param status 绘制状态，0成功，非0错误码
 */
void awk_map_on_line_end_draw_callback(uint32_t map_id, int32_t guid, int32_t status);

/**
 * @brief 面覆盖物开始绘制回调适配
 * @param map_id 地图ID
 * @param guid 覆盖物ID
 * @return 是否允许绘制，true允许，false禁止
 */
bool awk_map_on_polygon_begin_draw_callback(uint32_t map_id, int32_t guid);

/**
 * @brief 面覆盖物结束绘制回调适配
 * @param map_id 地图ID
 * @param guid 覆盖物ID
 * @param status 绘制状态，0成功，非0错误码
 */
void awk_map_on_polygon_end_draw_callback(uint32_t map_id, int32_t guid, int32_t status);

/**
 * @brief Tile开始绘制回调适配
 * @param map_id 地图ID
 * @param tile_x Tile的X坐标(P20坐标)
 * @param tile_y Tile的Y坐标(P20坐标)
 * @param zoom 地图缩放级别
 * @return 是否允许绘制，true允许，false禁止
 */
bool awk_map_on_tile_begin_draw_callback(uint32_t map_id, uint32_t tile_x, 
                                        uint32_t tile_y, uint32_t zoom);

/**
 * @brief Tile结束绘制回调适配
 * @param map_id 地图ID
 * @param tile_x Tile的X坐标(P20坐标)
 * @param tile_y Tile的Y坐标(P20坐标)
 * @param zoom 地图缩放级别
 * @param status 绘制状态，0成功，非0错误码
 */
void awk_map_on_tile_end_draw_callback(uint32_t map_id, uint32_t tile_x, 
                                      uint32_t tile_y, uint32_t zoom, int32_t status);

/**
 * @brief POI开始绘制回调适配
 * @param map_id 地图ID
 * @param tile_x Tile的X坐标(P20坐标)
 * @param tile_y Tile的Y坐标(P20坐标)
 * @param zoom 地图缩放级别
 * @return 是否允许绘制，true允许，false禁止
 */
bool awk_map_on_poi_begin_draw_callback(uint32_t map_id, uint32_t tile_x, 
                                       uint32_t tile_y, uint32_t zoom);

/**
 * @brief POI结束绘制回调适配
 * @param map_id 地图ID
 * @param tile_x Tile的X坐标(P20坐标)
 * @param tile_y Tile的Y坐标(P20坐标)
 * @param zoom 地图缩放级别
 * @param status 绘制状态，0成功，非0错误码
 */
void awk_map_on_poi_end_draw_callback(uint32_t map_id, uint32_t tile_x, 
                                     uint32_t tile_y, uint32_t zoom, int32_t status);

#ifdef __cplusplus
}
#endif

#endif // __AWK_RENDER_ADAPTER_H__