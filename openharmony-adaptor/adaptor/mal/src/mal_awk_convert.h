#ifndef _MAL_AWK_CONVERT_H
#define _MAL_AWK_CONVERT_H

#include <awk_adapter.h>
#include <map/awk_map_defines.h>
#include <map/awk_map.h>

#include "mal_common_defines.h"
#include "mal_render_adapter.h"
#include "mal_map_defines.h"

#ifdef __cplusplus
extern "C" {
#endif

/************************** 渲染数据转换接口 **************************/

/**
 * @brief AWK渲染上下文转MAL渲染上下文
 * @param src AWK渲染上下文
 * @return MAL渲染上下文
 */
mal_render_context_t awk_to_mal_render_context_t(const awk_render_context_t src);

/**
 * @brief AWK坐标点转MAL坐标点
 * @param src AWK坐标点
 * @return MAL坐标点
 */
mal_point_t awk_to_mal_point_t(const awk_point_t src);

/**
 * @brief AWK坐标点列表转MAL坐标点列表（深拷贝）
 * @param src AWK坐标点数组
 * @param point_size 坐标点数量
 * @param dst MAL坐标点数组（输出参数，需预先分配足够内存）
 */
void awk_to_mal_point_list_t(const awk_point_t* src, uint32_t point_size, mal_point_t* dst);

/**
 * @brief AWK绘制样式转MAL绘制样式
 * @param src AWK绘制样式
 * @param dst MAL绘制样式（输出参数）
 */
void awk_to_mal_paint_style_t(const awk_paint_style_t* src, mal_paint_style_t* dst);

/**
 * @brief AWK矩形区域转MAL矩形区域
 * @param src AWK矩形区域
 * @return MAL矩形区域
 */
mal_rect_area_t awk_to_mal_rect_area_t(const awk_rect_area_t src);

/**
 * @brief AWK位图转MAL位图（浅拷贝）
 * @param src AWK位图
 * @return MAL位图
 */
mal_bitmap_t awk_to_mal_bitmap_t(const awk_bitmap_t src);

/************************** 地图基础数据转换接口 **************************/

/**
 * @brief MAL视图参数转AWK视图参数
 * @param src MAL视图参数
 * @return AWK视图参数
 */
awk_map_view_param_t mal_to_awk_map_view_param_t(mal_map_view_param_t src);

/**
 * @brief MAL视口参数转AWK视口参数
 * @param src MAL视口参数
 * @return AWK视口参数
 */
awk_map_view_port_t mal_to_awk_map_view_port_t(mal_map_view_port_t src);

/**
 * @brief MAL坐标转AWK坐标
 * @param src MAL坐标
 * @return AWK坐标
 */
awk_map_coord2d_t mal_to_awk_map_coord2d_t(mal_map_coord2d_t src);

/**
 * @brief AWK坐标转MAL坐标
 * @param src AWK坐标
 * @param dst MAL坐标（输出参数）
 */
void awk_to_mal_map_coord2d_t(awk_map_coord2d_t* src, mal_map_coord2d_t* dst);

/**
 * @brief MAL纹理数据转AWK纹理数据（浅拷贝）
 * @param src MAL纹理数据
 * @param dst AWK纹理数据（输出参数）
 */
void mal_to_awk_map_texture_data_t(const mal_map_texture_data_t* src, awk_map_texture_data_t* dst);

/**
 * @brief AWK地图姿态转MAL地图姿态
 * @param src AWK地图姿态
 * @param dst MAL地图姿态（输出参数）
 */
void awk_to_mal_map_posture_t(awk_map_posture_t* src, mal_map_posture_t* dst);

/************************** 覆盖物数据转换接口 **************************/

/**
 * @brief MAL点覆盖物转AWK点覆盖物
 * @param src MAL点覆盖物
 * @param dst AWK点覆盖物（输出参数）
 */
void mal_to_awk_map_point_overlay_t(mal_map_point_overlay_t* src, awk_map_point_overlay_t* dst);

/**
 * @brief AWK点覆盖物转MAL点覆盖物
 * @param src AWK点覆盖物
 * @param dst MAL点覆盖物（输出参数）
 */
void awk_to_mal_map_point_overlay_t(awk_map_point_overlay_t* src, mal_map_point_overlay_t* dst);

/**
 * @brief MAL线覆盖物转AWK线覆盖物（浅拷贝）
 * @param src MAL线覆盖物
 * @param dst AWK线覆盖物（输出参数）
 */
void mal_to_awk_map_polyline_overlay_t(mal_map_polyline_overlay_t* src, awk_map_polyline_overlay_t* dst);

/**
 * @brief AWK线覆盖物转MAL线覆盖物（浅拷贝）
 * @param src AWK线覆盖物
 * @param dst MAL线覆盖物（输出参数）
 */
void awk_to_mal_map_polyline_overlay_t(awk_map_polyline_overlay_t* src, mal_map_polyline_overlay_t* dst);

/**
 * @brief MAL面覆盖物转AWK面覆盖物（浅拷贝）
 * @param src MAL面覆盖物
 * @param dst AWK面覆盖物（输出参数）
 */
void mal_to_awk_map_polygon_overlay_t(mal_map_polygon_overlay_t* src, awk_map_polygon_overlay_t* dst);

/**
 * @brief AWK面覆盖物转MAL面覆盖物（浅拷贝）
 * @param src AWK面覆盖物
 * @param dst MAL面覆盖物（输出参数）
 */
void awk_to_mal_map_polygon_overlay_t(awk_map_polygon_overlay_t* src, mal_map_polygon_overlay_t* dst);

/************************** 回调函数转换接口 **************************/

/**
 * @brief MAL渲染回调转AWK渲染回调
 * @param src MAL渲染回调
 * @return AWK渲染回调
 */
awk_map_render_callback_t mal_to_awk_map_render_callback_t(mal_map_render_callback_t src);

/************************** 导航数据转换接口 **************************/

/**
 * @brief MAL导航配置转AWK导航配置
 * @param src MAL导航配置
 * @param dst AWK导航配置（输出参数）
 */
void mal_to_awk_navigation_config_t(const mal_map_navigation_config_t* src, awk_navigation_config_t* dst);

/**
 * @brief AWK转向提示转MAL转向提示
 * @param src AWK转向提示
 * @param dst MAL转向提示（输出参数）
 */
void awk_to_mal_turn_guidance_t(const awk_turn_guidance_t* src, mal_map_turn_guidance_t* dst);

#ifdef __cplusplus
}
#endif

#endif // _MAL_AWK_CONVERT_H