// 地图组件相关接口，地图下载部分裁掉了，mal_map.h
#ifndef _MAL_MAP_API_H
#define _MAL_MAP_API_H
#include <stdint.h>
#include "mal_map_defines.h"
#include "mal_common_defines.h"
#include "mal_render_adapter.h"

#include "mal_navi_defines.h"
#ifdef __cplusplus
extern "C" {
#endif

// UIKIT初始化环境
typedef struct _mal_context_t {
    // 待根据实现情况增加上层要传递的参数，看是直接由适配层写死，还是怎么处理
    mal_pixel_mode_t tile_pixel_mode;
    mal_render_adapter_t render_adapter;       //!< 绘制相关代理
    mal_map_render_callback_t map_render_callback;  // 地图绘制生命周期回调
} mal_context_t;

/*********************
 *    地图初始化始化
*********************/
int32_t mal_map_init(mal_context_t mal_context);

int32_t mal_map_uninit(void);

/*********************
 *    地图操作
*********************/
/**
 * @brief 创建地图mapview，方法的调用需要在主流程线程中
 * @param {mal_map_view_param} param 地图mapview参数
 * @return {返回值如果大于0，表示生成的地图实例id，-1表示没有初始化，-2表示license校验失败 -3初始化的线程和当前调用不一致}
 */
int32_t mal_map_create_view(mal_map_view_create_param_t param);

/**
 * @brief 销毁地图mapview，方法的调用需要在主流程线程中
 * @param {uint32_t} map_id 地图实例id
 * @return {成功返回0, 失败返回error: -1表示没有初始化 -3初始化的线程和当前调用不一致}
 */
int32_t mal_map_destroy_view(uint32_t map_id);

/**
 * @brief 地图绘制，方法的调用需要在主流程线程中
 * @return {成功返回0, 失败返回error: -1表示没有初始化 -3初始化的线程和当前调用不一致}
 */
int32_t mal_map_do_render(void);

/**
 * @brief 将map_id对应的地图暂停绘制，方法的调用需要在主流程线程中
 * @param {uint32_t} map_id 地图实例id
 * @return {成功返回0, 失败返回error: -1表示没有初始化, -2表示没有找到map_id对应的地图实例 -3初始化的线程和当前调用不一致}
 */
int32_t mal_map_pause_render(uint32_t map_id);

/**
 * @brief 将map_id对应的地图恢复绘制，方法的调用需要在主流程线程中
 * @param {uint32_t} map_id 地图实例id
 * @return {成功返回0, 失败返回error: -1表示没有初始化, -2表示没有找到map_id对应的地图实例 -3初始化的线程和当前调用不一致}
 */
int32_t mal_map_resume_render(uint32_t map_id);

/**
 * @brief 添加纹理数据，方法的调用需要在主流程线程中
 * @param {mal_map_texture_data_t} texture_data 纹理参数
 * @return {成功返回值大于0表示纹理id，失败返回error: -1表示没有初始化 -3初始化的线程和当前调用不一致}
 */
int32_t mal_map_add_texture(const mal_map_texture_data_t *texture_data);

/**
 * @brief 更新纹理数据，方法的调用需要在主流程线程中
 * @param {uint32_t} texture_id 纹理id
 * @param {mal_map_texture_data_t} texture_data 纹理参数
 * @return {成功返回0, 失败返回error: -1表示没有初始化, -2表示没有找到texture_id对应的纹理 -3初始化的线程和当前调用不一致}
 */
int32_t mal_map_update_texture(uint32_t texture_id, const mal_map_texture_data_t *texture_data);

/**
 * @brief 移除纹理数据，方法的调用需要在主流程线程中
 * @param {uint32_t} texture_id 纹理id
 * @return {成功返回0, 失败返回error: -1表示没有初始化 -3初始化的线程和当前调用不一致}
 */
int32_t mal_map_remove_texture(uint32_t texture_id);

/**
 * @brief 初始化点覆盖物的结构体，方法的调用需要在主流程线程中
 * @param {mal_map_point_overlay_t} *point_overlay 点覆盖物结构体指针
 * @return {成功返回0, 失败返回error: -1表示没有初始化, -2表示传入参数为NULL -3初始化的线程和当前调用不一致}
 */
int32_t mal_map_init_point_overlay(mal_map_point_overlay_t *point_overlay);

/**
 * @brief 初始化线覆盖物的结构体，方法的调用需要在主流程线程中
 * @param {mal_map_polyline_overlay_t} *point_overlay 线覆盖物结构体指针
 * @return {成功返回0, 失败返回error: -1表示没有初始化, -2表示传入参数为NULL -3初始化的线程和当前调用不一致}
 */
int32_t mal_map_init_line_overlay(mal_map_polyline_overlay_t *line_overlay);

/**
 * @brief 初始化面覆盖物的结构体，方法的调用需要在主流程线程中
 * @param {mal_map_polygon_overlay_t} *point_overlay 面覆盖物结构体指针
 * @return {成功返回0, 失败返回error: -1表示没有初始化, -2表示传入参数为NULL -3初始化的线程和当前调用不一致}
 */
int32_t mal_map_init_polygon_overlay(mal_map_polygon_overlay_t *polygon_overlay);

/**
 * @brief 添加覆盖物，方法的调用需要在主流程线程中
 * @param {uint32_t} map_id 地图实例id
 * @param {mal_map_view_base_overlay_t} overlay 参数
 * @return {成功返回0, 失败返回error: -1表示没有初始化, -2表示已经存在guid对应的覆盖物，-3表示传入的overlay参数为NULL或者geometry_type类型错误
            -4初始化的线程和当前调用不一致}
 */
int32_t mal_map_add_overlay(uint32_t map_id, mal_map_base_overlay_t *overlay);

/**
 * @brief 更新覆盖物，方法的调用需要在主流程线程中
 * @param {uint32_t} map_id 地图实例id
 * @param {mal_map_view_base_overlay_t} overlay 参数
 * @return {成功返回0, 失败返回error: -1表示没有初始化, -2表示没有找到guid对应的覆盖物，-3表示传入的overlay参数为NULL或者geometry_type类型错误
            -4初始化的线程和当前调用不一致}
 */
int32_t mal_map_update_overlay(uint32_t map_id, mal_map_base_overlay_t *overlay);

/**
 * @brief 移除覆盖物，方法的调用需要在主流程线程中
 * @param {uint32_t} map_id 地图实例id
 * @param {uint32_t} overlay_id 覆盖物id
 * @return {成功返回0, 失败返回error: -1表示没有初始化, -2表示没有找到guid对应的覆盖物 -3初始化的线程和当前调用不一致}
 */
int32_t mal_map_remove_overlay(uint32_t map_id, uint32_t overlay_id);

/**
 * @brief 根据overlay_id查找覆盖物信息，方法的调用需要在主流程线程中 (需要调用方使用完成后释放指针)
 * @param {uint32_t} map_id 地图实例id
 * @param {uint32_t} overlay_id 覆盖物id
 * @return {成功返回覆盖物结构体指针，失败返回NULL}
 */
const mal_map_base_overlay_t *mal_map_find_overlay(uint32_t map_id, uint32_t overlay_id);

/**
 * @brief 获取map_id对应的地图所有覆盖物的数量，方法的调用需要在主流程线程中
 * @param {uint32_t} map_id 地图实例id
 * @return {覆盖物的数量}
 */
uint32_t mal_map_get_overlay_count(uint32_t map_id);

/**
 * @brief 根据索引获取map_id对应地图的覆盖物，方法的调用需要在主流程线程中(需要调用方使用完成后释放指针)
 * @param {uint32_t} map_id 地图实例id
 * @param {uint32_t} index 覆盖物索引
 * @return {成功返回覆盖物结构体指针，失败返回NULL}
 */
const mal_map_base_overlay_t *mal_map_get_overlay(uint32_t map_id, uint32_t index);

/**
 * @brief 释放查询接口获取的覆盖物指针
 * @param {mal_map_base_overlay_t} *overlay 覆盖物指针
 * @return {成功返回0, 失败返回error: -2表示overlays为NULL}
 */
int32_t mal_map_release_overlay(mal_map_base_overlay_t * overlay);

/**
 * @brief 设置地图视口，方法的调用需要在主流程线程中
 * @param {uint32_t} map_id 地图实例id
 * @param {view_port} view_port 视口参数
 * @return {成功返回0, 失败返回error: -1表示没有初始化 -3初始化的线程和当前调用不一致}
 */
int32_t mal_map_set_view_port(uint32_t map_id, mal_map_view_port_t view_port);

/**
 * @brief 设置地图渲染回调接口实例
 * @param {mal_map_render_callback_t} callback 渲染回调接口实例
 * @return {成功返回0, 失败返回error: -1表示没有初始化 -3初始化的线程和当前调用不一致}
 */
int32_t mal_map_set_render_callback(mal_map_render_callback_t callback);

/**
 * @brief 设置地图中心，方法的调用需要在主流程线程中
 * @param {uint32_t} map_id 地图实例id
 * @param {coord2D} coord2d 地图中心点经纬度坐标
 * @return {成功返回0, 失败返回error: -1表示没有初始化 -3初始化的线程和当前调用不一致}
 */
int32_t mal_map_set_center(uint32_t map_id, mal_map_coord2d_t coord2d);

/**
 * @brief 设置地图级别，方法的调用需要在主流程线程中
 * @param {uint32_t} map_id 地图实例id
 * @param {float} level 地图级别
 * @return {成功返回0, 失败返回error: -1表示没有初始化 -3初始化的线程和当前调用不一致 -4表示level级别不合法}
 */
int32_t mal_map_set_level(uint32_t map_id, float level);

/**
 * @brief 设置地图的旋转角度，方法的调用需要在主流程线程中
 * @param {uint32_t} map_id 地图实例id
 * @param {float} roll_angle 旋转角度
 * @return {成功返回0, 失败返回error: -1表示没有初始化 -3初始化的线程和当前调用不一致 -4表示当前的tile_style不支持该能力}
 */
int32_t mal_map_set_roll_angle(uint32_t map_id, float roll_angle);

/**
 * @brief 获取地图的状态，方法的调用需要在主流程线程中
 * @param {uint32_t} map_id 地图实例id
 * @param {mal_map_posture_t} *posture 返回地图状态
 * @return {成功返回0, 失败返回error: -1表示没有初始化 -3初始化的线程和当前调用不一致}
 */
int32_t mal_map_get_posture(uint32_t map_id, mal_map_posture_t *posture);

/**
 * @brief 经纬度坐标转屏幕坐标，方法的调用需要在主流程线程中
 * @param {uint32_t} map_id 地图实例id
 * @param {mal_map_coord2d_t} lonlat 经纬度坐标
 * @param {int32_t} *x 返回屏幕坐标-x坐标值
 * @param {int32_t} *y 返回屏幕坐标-y坐标值
 * @return {成功返回0, 失败返回error: -1表示没有初始化 -3初始化的线程和当前调用不一致}
 */
int32_t mal_map_lonlat_to_xy(uint32_t map_id, mal_map_coord2d_t lonlat, int32_t *x, int32_t *y);

/**
 * @brief 屏幕坐标转经纬度坐标，方法的调用需要在主流程线程中
 * @param {uint32_t} map_id 地图实例id
 * @param {int32_t} x 屏幕坐标-x坐标值
 * @param {int32_t} y 屏幕坐标-y坐标值
 * @param {mal_map_coord2d_t} *lonlat 经纬度坐标
 * @return {成功返回0, 失败返回error: -1表示没有初始化 -3初始化的线程和当前调用不一致}
 */
int32_t mal_map_xy_to_lonlat(uint32_t map_id, int32_t x, int32_t y, mal_map_coord2d_t *lonlat);


/*********************
 *    地图手势
*********************/

/**
 * @brief 开始挪图手势，方法的调用需要在主流程线程中
 * @param {uint32_t} map_id 地图实例id
 * @param {int32_t} x 挪图时触摸的点x坐标
 * @param {int32_t} y 挪图时触摸的点y坐标
 * @return {成功返回0, 失败返回error: -1表示没有初始化, -2表示没有找到map_id对应的地图实例 -3初始化的线程和当前调用不一致}
 */
int32_t mal_map_touch_begin(uint32_t map_id, int32_t x, int32_t y);

/**
 * @brief 持续挪图过程，方法的调用需要在主流程线程中
 * @param {uint32_t} map_id 地图实例id
 * @param {int32_t} x 挪图时触摸的点x坐标
 * @param {int32_t} y 挪图时触摸的点y坐标
 * @return {成功返回0, 失败返回error: -1表示没有初始化, -2表示没有找到map_id对应的地图实例 -3初始化的线程和当前调用不一致}
 */
int32_t mal_map_touch_update(uint32_t map_id, int32_t x, int32_t y);

/**
 * @brief 停止挪图手势，方法的调用需要在主流程线程中
 * @param {uint32_t} map_id 地图实例id
 * @param {int32_t} x 挪图时触摸的点x坐标
 * @param {int32_t} y 挪图时触摸的点y坐标
 * @return {成功返回0, 失败返回error: -1表示没有初始化, -2表示没有找到map_id对应的地图实例 -3初始化的线程和当前调用不一致}
 */
int32_t mal_map_touch_end(uint32_t map_id, int32_t x, int32_t y);

/**
 * @brief 获取单击屏幕时命中的点覆盖物，如果命中多个点覆盖物，返回的结果中会按照priority从大到小进行排序
 * @param {uint32_t} map_id 地图实例id
 * @param {int32_t} x 屏幕坐标-x坐标值
 * @param {int32_t} y 屏幕坐标-y坐标值
 * @param {int32_t} *overlay_count 返回命中的点覆盖物数量
 * @return {成功返回命中的点覆盖物数组指针，失败返回NULL。返回的覆盖物数组指针需要调用mal_map_release_overlays()方法进行释放}
 */
mal_map_point_overlay_t **mal_map_click_points(uint32_t map_id, int32_t x, int32_t y, int32_t *overlay_count);

/**
 * @brief 释放覆盖物数组指针
 * @param {mal_map_base_overlay_t} **overlays 覆盖物数组指针
 * @param {int32_t} overlay_count 覆盖物数量
 * @return {成功返回0, 失败返回error: -1表示没有初始化, -2表示overlays为NULL或者overlay_count为0 -3初始化的线程和当前调用不一致}
 */
int32_t mal_map_release_overlays(mal_map_base_overlay_t **overlays, int32_t overlay_count);

void mal_to_awk_map_base_overlay_t(const mal_map_base_overlay_t* src, awk_map_base_overlay_t* dst);




/************** tacker navigation *******************/

/**
 * @brief 解析gpx
 *
 * @param gpx_data 数据内容
 * @param length 长度
 * @return const mal_map_track_info_t
 */
mal_map_track_info_t* mal_map_track_navi_parse_gpx(const char *gpx_data, size_t length);

/**
 * @brief 析构track info
 *
 * @param track_info 轨迹信息
 */

void mal_map_track_navi_parse_track_info_free(mal_map_track_info_t *track_info);

/**
 * @brief 初始化轨迹导航覆盖物
 *
 * @param overlay 轨迹导航覆盖物
 * @return int32_t {成功返回0, 失败返回error: -1表示没有初始化, -2表示传入参数为NULL -3初始化的线程和当前调用不一致 -4未开放轨迹导航功能}
 */
int32_t mal_map_init_track_navi_overlay(mal_map_track_navi_overlay_t *overlay);

/**
 * @brief 添加轨迹导航覆盖物
 *
 * @param map_id 地图view id
 * @param overlay 覆盖物
 * @return int32_t {成功返回0, 失败返回error: -1表示没有初始化, -2表示没有找到guid对应的覆盖物，-3表示传入的overlay参数为NULL或者geometry_type类型错误
            -4初始化的线程和当前调用不一致 -5未开放轨迹导航功能}
 */
int32_t mal_map_track_navi_add_overlay(uint32_t map_id, mal_map_track_navi_overlay_t *overlay);
/**
 * @brief 移除轨迹导航覆盖物
 *
 * @param map_id 地图view id
 * @param overlay_id 覆盖物id
 * @return int32_t {成功返回0, 失败返回error: -1表示没有初始化, -2表示没有找到guid对应的覆盖物 -3初始化的线程和当前调用不一致 -4未开放轨迹导航功能}
 */
int32_t mal_map_track_navi_remove_overlay(uint32_t map_id, uint32_t overlay_id);
/**
 * @brief 更新真实点
 *
 * @param map_id 地图view id
 * @param point 位置点
 * @param bear 角度
 * @param overlay 覆盖物
 */
void mal_map_track_navi_update_real_point(uint32_t map_id, mal_map_coord2d_t point, float bear, mal_map_track_navi_overlay_t *overlay);

/**
 * @brief 获取距离,获取最近的一个类型点距离
 *
 * @param map_id 地图view id
 * @param point 位置点
 * @param point_type 点的类型
 * @param overlay 覆盖物
 * @return double
 */
double mal_map_track_navi_get_distance(uint32_t map_id, mal_map_coord2d_t point, mal_map_track_point_type point_type, mal_map_track_navi_overlay_t *overlay);

/**
 * @brief 获取地图元素外接矩形边界和地图级别，方法的调用需要在主流程线程中，仅支持线/面/轨迹导航overlay
 * @param {uint32_t} map_id 地图实例id
 * @param {awk_map_base_overlay_t} overlay 参数（参数不为空仅返回该overlay参数，如果为空则返回地图中所有overlay的范围）
 * @param {awk_map_coord2d_t} north_east 返回的东北角坐标
 * @param {awk_map_coord2d_t} south_west 返回的西南角坐标
 * @param {float} level 返回的地图级别
 * @return {成功返回0, 失败返回error: -1表示没有初始化 -3初始化的线程和当前调用不一致 -2表示overlay类型错误}
 */
int32_t mal_map_get_map_bounds(uint32_t map_id, mal_map_base_overlay_t *overlay, mal_map_coord2d_t *north_east, mal_map_coord2d_t *south_west, float *level);

/**
 * @brief 设置地图view的展示区域
 * 
 * @param map_id {uint32_t} map_id 地图实例id
 * @param map_view_rect 区域rect
 * @return int32_t {成功返回0, 失败返回error: -1表示没有初始化 -3初始化的线程和当前调用不一致}
 */
int32_t mal_map_set_map_view_rect(uint32_t map_id, mal_rect_area_t map_view_rect);

/**
 * @brief 获取地图级别，方法的调用需要在主流程线程中
 * @param {uint32_t} map_id 地图实例id
 * @return {成功返回当前级别 失败返回error: -1表示没有初始化  -2 未找到该map_id对应的地图 -3初始化的线程和当前调用不一致}
 */
float mal_map_get_level(uint32_t map_id);
/**
 * @brief 设置地图anchor
 * 
 * @param map_id {uint32_t} map_id 地图实例id
 * @param anchor {mal_map_view_anchor_t} 地图view的锚点 
 * @return int32_t {成功返回0, 失败返回error: -1表示没有初始化 -3初始化的线程和当前调用不一致}
 */
int32_t mal_map_set_map_view_anchor(uint32_t map_id, mal_map_view_anchor_t anchor);

/**
 * @brief 设置可见地区矩形区域
 * @param {uint32_t} map_id 地图实例id
 * @param {mal_navi_point_bounds_t} bounds  区域
 * @param {mal_edge_insets_t} insets  边缘插入
 * @return {成功返回0, 失败返回error: -1表示没有初始化 -3初始化的线程和当前调用不一致}
 */
int32_t mal_map_set_visible_bounds(uint32_t map_id, mal_navi_point_bounds_t bounds, mal_edge_insets_t insets);
/**
 * @brief 在线请求并进行缓存瓦片，SDK内部会判断是否已经存在磁盘缓存和离线数据，如果存在缓存则不会走在线请求
 * @param {mal_rect_area_t} req_rect 需要缓存的屏幕区域
 * @param {mal_map_coord2d_t} *map_center 需要缓存的地图中心点
 * @param {float} map_level 需要缓存的地图级别
 * @param {int32_t} 请求的优先级，值请参考mal_http_priority
 * @return {返回大于0的值为请求id, 失败返回error: -1表示没有初始化 -3初始化的线程和当前调用不一致 -4表示参数非法}
 */
int32_t mal_map_request_tiles(mal_rect_area_t req_rect, mal_map_coord2d_t map_center, float map_level, int32_t priority);
/**
 * @brief 取消在线请求缓存瓦片
 * @param {int32_t} req_id 请求id
 * @return {成功返回0,  失败返回error: -1表示没有初始化 -3初始化的线程和当前调用不一致}
 */
int32_t mal_map_cancel_request_tiles(int32_t req_id);
/**
 * @brief 计算两点之间距离
 *
 * @param {double} lon1 经度1
 * @param {double} lat1 纬度1
 * @param {double} lon2 经度2
 * @param {double} lat2 纬度2
 */
double mal_map_calc_points_distance(double lon1, double lat1, double lon2, double lat2);
/**
 * @brief WGS84坐标转AMap坐标
 *
 * @param lng_wgs WGS84经度
 * @param lat_wgs WGS84纬度
 * @param lng_mgs AMap经度
 * @param lat_mgs AMap纬度
 */
void mal_map_wgs84_to_mgs(double lng_wgs, double lat_wgs, double *lng_mgs, double *lat_mgs);
#ifdef __cplusplus
}
#endif

#endif // _MAL_MAP_API_H