#ifndef MAL_NAVI_DEFINES_H
#define MAL_NAVI_DEFINES_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/************** tacker navigation *******************/

/**
 * @brief 转向信息结构
 *
 */
typedef struct _mal_map_track_turn_point_info_t {
    int32_t index;                                //!< 转向点在轨迹点上的索引
    float bear;                                   //!< 转向角度
    char *turn_message;                           //!< 转向信息
    char *turn_location_message;                  //!< 转向位置信息
} mal_map_track_turn_point_info_t;

/**
 * @brief 轨迹信息结构
 *
 */
typedef struct _mal_map_track_info_t {
    char* name;                                   //!< 轨迹名称
    char* desc;                                   //!< 轨迹描述
    mal_map_coord2d_t *points;                    //!< 轨迹点的集合
    size_t point_size;                            //!< 轨迹点的数量
    int32_t *via_point_indexes;                    //!< 途径点在轨迹点上的索引集合
    size_t via_point_index_size;                  //!< 途径点在轨迹点上的索引数量
    mal_map_track_turn_point_info_t *turn_points; //!< 转向点集合
    size_t turn_point_size;                       //!< 转向点数量
} mal_map_track_info_t;

/**
 * @brief 导航事件类型
 *
 */
typedef enum _mal_map_track_navi_event_type {
    /**
     * @brief 轨迹导航到达事件
     *
     */
    mal_MAP_TRACK_NAVI_EVENT_ARRIVED,
    /**
     * @brief 轨迹导航到达周边事件
     *
     */
    mal_MAP_TRACK_NAVI_EVENT_AROUNDING
    
} mal_map_track_navi_event_type;

/**
 * @brief 导航点类型
 *
 */
typedef enum _mal_map_track_point_type {
    /**
     * @brief 轨迹导航点类型,起点
     *
     */
    MAL_MAP_TRACK_POINT_START,
    /**
     * @brief 轨迹导航点类型,途经点
     *
     */
    MAL_MAP_TRACK_POINT_PASS,
    /**
     * @brief 轨迹导航点类型,转向点
     *
     */
    MAL_MAP_TRACK_POINT_TURN,
    /**
     * @brief 轨迹导航点类型,终点
     *
     */
    MAL_MAP_TRACK_POINT_FINISH
    
} mal_map_track_point_type;

/**
 * @brief 导航事件信息
 *
 */
typedef struct _mal_map_track_navi_event_info_t {
    mal_map_track_navi_event_type event_type;   //!< 到达事件类型
    mal_map_track_point_type point_type;        //!< 导航点类型
    int32_t point_index;                        //!< 点的索引
    double distance;                            //!< 距离
    char *turn_message;                         //!< 转向信息
    char *turn_location_message;                //!< 转向位置信息
    float bear;                                 //!< 转向角度
} mal_map_track_navi_event_info_t;

/**
 * @brief 轨迹导航回调监听
 *
 */
typedef struct _mal_map_track_navigation_listener {
    /**
     * @brief 循迹导航走过点的回调
     *
     */
    void (*on_track_pass_point)(int32_t index, mal_map_coord2d_t point);
    
    /**
     * @brief 偏航回调
     *
     */
    void (*on_trajector_yaw)(double distance);
    
    /**
     * @brief 轨迹导航偏航结束
     *
     */
    void (*on_trajector_yaw_end)();

    /**
     * @brief 导航事件回调
     * @param {mal_map_track_navi_event_info_t} *event
     * @return {*}
     */
    void (*on_navi_event)(mal_map_track_navi_event_info_t *event);
} mal_map_track_navigation_listener;

/**
 * @brief 轨迹信息结构
 *
 */
typedef struct _mal_map_track_navi_options_t {
    float point_correcttion_threshold;                              //!< 轨迹纠偏阈值,小于阈值使用轨迹上的点
    float navi_event_distance_threshold;                            //!< 导航事件距离阈值,小于阈值触发,接近，到达都生效
    mal_map_point_overlay_marker_t *pass_point_icon;                //!< 途经点图标
    size_t pass_point_icon_size;                                    //!< 途经点图标数量
    mal_map_point_overlay_marker_t *turn_point_icon;                //!< 转向点图标
    size_t turn_point_icon_size;                                    //!< 转向点图标数量
    double *pass_point_around_threshold;                            //!< 途经点接近通知阈值
    size_t pass_point_around_threshold_size;                        //!< 途经点接近通知阈值数量
    double *turn_point_around_threshold;                            //!< 转向点接近通知阈值
    size_t turn_point_around_threshold_size;                        //!< 转向点接近通知阈值数量
    int32_t navi_calc_sampling;                                      //!< 导航计算采样窗口点数量
} mal_map_track_navi_options_t;

/**
 * @brief 偏航相关参数
 *
 */
typedef struct _mal_map_track_yaw_options_t {
    double yaw_threshold;                                       //!< 偏航阈值
    bool is_show_yaw_polyline;                                  //!< 是否显示偏航线
    mal_map_line_overlay_marker_t yaw_polyline_marker;          //!< 偏航线覆盖物纹理信息
    mal_map_point_overlay_marker_t arrow_marker;                //!< 鱼骨箭头纹理信息
    bool show_arrow;                                            //!< 是否显示鱼骨箭头
} mal_map_track_yaw_options_t;

/**
 * @brief 实走轨迹参数
 *
 */
typedef struct _mal_map_track_real_polyline_options_t {
    mal_map_line_overlay_marker_t real_polyline_marker;         //!< 实际线覆盖物纹理信息
    mal_map_point_overlay_marker_t arrow_marker;                //!< 鱼骨箭头纹理信息
    bool show_arrow;                                            //!< 是否显示鱼骨箭头
} mal_map_track_real_polyline_options_t;

/**
 * @brief 规划轨迹参数
 *
 */
typedef struct _mal_map_track_plan_polyline_options_t {
    mal_map_line_overlay_marker_t plan_polyline_marker;         //!< 规划线覆盖物纹理信息
    mal_map_point_overlay_marker_t arrow_marker;                //!< 鱼骨箭头纹理信息
    bool show_arrow;                                            //!< 是否显示鱼骨箭头
    uint8_t *point_flags;                                       //!< 关键点标识数据(二维坐标点标识数据), 值见枚举mal_map_point_flag_t
    size_t point_flags_size;                                    //!< 关键点标识的数量
} mal_map_track_plan_polyline_options_t;

/**
 * @brief 循迹导航覆盖物
 *
 */
typedef struct _mal_map_track_navi_overlay_t {
    mal_map_base_overlay_t base_overlay;                            //!< base_overlay
    mal_map_track_info_t *track_info;                               //!< 轨迹信息
    mal_map_point_overlay_marker_t start_marker;                    //!< 起点的纹理信息
    mal_map_point_overlay_marker_t end_marker;                      //!< 终点的纹理信息
    int32_t custom_point_point_overlay_id;                          //!< 自定义点图标覆盖物id
    mal_map_track_plan_polyline_options_t plan_polyline_options;    //!< 规划线覆盖物纹理信息
    mal_map_track_real_polyline_options_t real_polyline_options;    //!< 实际线覆盖物纹理信息
    mal_map_track_yaw_options_t yaw_options;                        //!< 偏航参数
    mal_map_track_navigation_listener listener;                     //!< 轨迹导航监听
    mal_map_track_navi_options_t navi_options;                      //!< 轨迹导航参数
    
} mal_map_track_navi_overlay_t;

/************** tacker navigation *******************/

/**
 * @brief 地图加载瓦片类型
 */
typedef enum {
    mal_MAP_TILE_LOAD_OFFLINE = 0x01,                              //!< 瓦片加载离线模式
    mal_MAP_TILE_LOAD_ONLINE = 0x02                                //!< 瓦片加载在线模式
} mal_map_tile_load_mode_t;
    
/**
 * @brief 地图范围
 */
typedef enum {
    mal_MAP_RANGE_2KM = 1,
    mal_MAP_RANGE_5KM,
    mal_MAP_RANGE_10KM,
    mal_MAP_RANGE_70KM,
    mal_MAP_RANGE_600KM,
    mal_MAP_RANGE_5000KM,
    mal_MAP_RANGE_GLOBAL,
} mal_map_range_t;

/**
 * @brief 在线瓦片请求状态
 */
typedef enum {
    mal_TILE_RESPONSE_STARUS_SUCCESS,           //!< 请求成功
    mal_TILE_RESPONSE_STARUS_REQ_FAIL,          //!< 请求失败
    mal_TILE_RESPONSE_STARUS_DECODE_FAIL,       //!< 解码失败
    mal_TILE_RESPONSE_STARUS_REQ_CANCELLED,     //!< 请求取消
    mal_TILE_RESPONSE_STARUS_HAS_REQUESTING,    //!< 正在请求
    mal_TILE_RESPONSE_STARUS_IMAGE_INVALID,     //!< 图片非法
    mal_TILE_RESPONSE_STARUS_UNKNOWN            //!< 未知错误
} mal_map_tile_response_status_t;

/**
 * @brief 矩形区域经纬度描述
 *
 */
typedef struct _mal_rect_location_coord_t {
    mal_map_coord2d_t left_top;
    mal_map_coord2d_t right_bottom;
} mal_rect_location_coord_t;

/**
 * @brief 边缘插入
 *
 */
typedef struct _mal_edge_insets_t {
    int32_t top;
    int32_t left;
    int32_t bottom;
    int32_t right;
} mal_edge_insets_t;

/**
 * @brief 导航点边界结构体
 *
 */
typedef struct _mal_navi_point_bounds_t {
    mal_map_coord2d_t north_east;     //!< 东北角坐标
    mal_map_coord2d_t south_west;     //!< 西南角坐标
} mal_navi_point_bounds_t;


#ifdef __cplusplus
}
#endif
#endif // !MAL_NAVI_DEFINES_H



