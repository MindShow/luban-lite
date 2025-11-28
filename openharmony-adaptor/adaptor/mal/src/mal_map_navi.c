#include <awk_defines.h>
#include <awk_map.h>
#include <awk.h>
#include <string.h>

#include "awk_system_adapter.h"
#include "awk_mal_render_adapter.h"
#include "mal_map_api.h"
#include "mal_awk_convert.h" 

#include "mal_common_defines.h"

/************** tracker navigation *******************/

/** * @brief 解析gpx */
mal_map_track_info_t* mal_map_track_navi_parse_gpx(const char *gpx_data, size_t length){
    if (!gpx_data || length == 0) {
        MAL_LOG_ERROR("GPX data is NULL or length is 0");
        return NULL;
    }
    awk_map_track_info_t* awk_map_track_info = awk_map_track_navi_parse_gpx(gpx_data, length);
    mal_map_track_info_t* mal_map_track_info = (mal_map_track_info_t*)awk_mem_malloc_adapter(sizeof(mal_map_track_info_t));
    if (!mal_map_track_info) {
        MAL_LOG_ERROR("Failed to allocate memory for mal_map_track_info_t");
        awk_map_track_navi_parse_track_info_free(awk_map_track_info);
        return NULL;
    }
    memset(mal_map_track_info, 0, sizeof(mal_map_track_info_t));

    awk_to_mal_map_track_info_t(awk_map_track_info, mal_map_track_info);

    awk_map_track_navi_parse_track_info_free(awk_map_track_info); // Assuming this frees the awk struct
    return mal_map_track_info;
}
//析构track info
void mal_map_track_navi_parse_track_info_free(mal_map_track_info_t *track_info){
    if (!track_info) {
        return;
    }

    awk_to_mal_map_track_info_free(track_info); 

    awk_mem_free_adapter(track_info);
}
/** * @brief 初始化循迹导航覆盖物 */
int32_t mal_map_init_track_navi_overlay(mal_map_track_navi_overlay_t *overlay){
    if (!overlay) {
        MAL_LOG_ERROR("Overlay parameter is NULL");
        return -2; 
    }

    awk_map_track_navi_overlay_t *awk_overlay = (awk_map_track_navi_overlay_t *)overlay;

    int32_t ret = awk_map_init_track_navi_overlay(awk_overlay);
    if (ret != 0) {
        MAL_LOG_ERROR("Failed to initialize awk track navi overlay, ret=%d", ret);
        return -1; 
    }
    MAL_LOG_INFO("Track navigation overlay initialized in-place at %p", (void*)overlay);
    return 0; 
}

/**
 * @brief 添加轨迹导航覆盖物
 *
 * @param map_id 地图view id
 * @param overlay 覆盖物
 * @return int32_t {成功返回0, 失败返回error: -1表示没有初始化, -2表示没有找到guid对应的覆盖物，-3表示传入的overlay参数为NULL或者geometry_type类型错误
            -4初始化的线程和当前调用不一致 -5未开放轨迹导航功能}
 */
int32_t mal_map_track_navi_add_overlay(uint32_t map_id, mal_map_track_navi_overlay_t *overlay){
    if (!overlay) {
        MAL_LOG_ERROR("Overlay parameter is NULL");
        return -3;
    }
    // todo 是否墙砖？
    awk_map_track_navi_overlay_t *awk_overlay = (awk_map_track_navi_overlay_t*)overlay;

    int32_t ret = awk_map_track_navi_add_overlay(map_id, awk_overlay);
    if (ret != 0) {
        MAL_LOG_ERROR("Failed to add track navi overlay to map engine, error code: %d", ret);
        return -2; 
    }
    return 0; 
}
/**
 * @brief 移除轨迹导航覆盖物
 *
 * @param map_id 地图view id
 * @param overlay_id 覆盖物id
 * @return int32_t {成功返回0, 失败返回error: -1表示没有初始化, -2表示没有找到guid对应的覆盖物 -3初始化的线程和当前调用不一致 -4未开放轨迹导航功能}
 */
int32_t mal_map_track_navi_remove_overlay(uint32_t map_id, uint32_t overlay_id){
    if (map_id == 0) {
        MAL_LOG_ERROR("Invalid map_id: %u", map_id);
        return -2; 
    }
    if (overlay_id == 0) {
        MAL_LOG_ERROR("Invalid overlay_id (guid): %u", overlay_id);
        return -2; 
    }

    int32_t ret = awk_map_track_navi_remove_overlay(map_id, overlay_id);
    if (ret != 0) {
        MAL_LOG_ERROR("Failed to remove track navi overlay: map_id=%u, guid=%u, error=%d", map_id, overlay_id, ret);
        return -2; 
    }
    MAL_LOG_INFO("Track navigation overlay removed successfully: map_id=%u, guid=%u", map_id, overlay_id);
    return 0; // Success
}
/**
 * @brief 更新真实点
 *
 * @param map_id 地图view id
 * @param point 位置点
 * @param bear 角度
 * @param overlay 覆盖物
 */
void mal_map_track_navi_update_real_point(uint32_t map_id, mal_map_coord2d_t point, float bear, mal_map_track_navi_overlay_t *overlay){
    if (!overlay) {
        MAL_LOG_ERROR("Overlay is NULL");
        return;
    }
    if (map_id == 0) {
        MAL_LOG_ERROR("Invalid map_id: %u", map_id);
        return;
    }

    awk_map_track_navi_overlay_t *awk_overlay = (awk_map_track_navi_overlay_t*)overlay;

    awk_map_coord2d_t awk_point = { .lon = point.lon, .lat = point.lat };

    awk_map_track_navi_update_real_point(map_id, awk_point, bear, awk_overlay);
    MAL_LOG_DEBUG("Updated real point: lon=%.6f, lat=%.6f, bear=%.2f°, map_id=%u", point.lon, point.lat, bear, map_id);
}
/**
 * @brief 获取距离,获取最近的一个类型点距离
 *
 * @param map_id 地图view id
 * @param point 位置点
 * @param point_type 点的类型
 * @param overlay 覆盖物
 * @return double
 */
double mal_map_track_navi_get_distance(uint32_t map_id, mal_map_coord2d_t point, mal_map_track_point_type point_type, mal_map_track_navi_overlay_t *overlay){
    // --- 参数校验 ---
    if (!overlay) {
        MAL_LOG_ERROR("Overlay is NULL");
        return -1.0;
    }
    if (map_id == 0) {
        MAL_LOG_ERROR("Invalid map_id: %u", map_id);
        return -1.0;
    }

    awk_map_track_navi_overlay_t *awk_overlay = (awk_map_track_navi_overlay_t*)overlay;

    awk_map_track_point_type awk_point_type;
    switch (point_type) {
        case MAL_MAP_TRACK_POINT_START: awk_point_type = AWK_MAP_TRACK_POINT_START; break;
        case MAL_MAP_TRACK_POINT_PASS: awk_point_type = AWK_MAP_TRACK_POINT_PASS; break;
        case MAL_MAP_TRACK_POINT_TURN: awk_point_type = AWK_MAP_TRACK_POINT_TURN; break;
        case MAL_MAP_TRACK_POINT_FINISH: awk_point_type = AWK_MAP_TRACK_POINT_FINISH; break;
        default:
            MAL_LOG_ERROR("Unknown point type: %d", point_type);
            return -1.0;
    }

    awk_map_coord2d_t awk_point = { .lon = point.lon, .lat = point.lat };

    double distance = awk_map_track_navi_get_distance(map_id, awk_point, awk_point_type, awk_overlay);
    MAL_LOG_DEBUG("Get distance to type=%d: %.2f meters (map_id=%u)", point_type, distance, map_id);
    return distance;
}
/**
 * @brief 获取地图元素外接矩形边界和地图级别，方法的调用需要在主流程线程中，仅支持线/面/轨迹导航overlay
 * @param {uint32_t} map_id 地图实例id
 * @param {awk_map_base_overlay_t} overlay 参数（参数不为空仅返回该overlay参数，如果为空则返回地图中所有overlay的范围）
 * @param {awk_map_coord2d_t} north_east 返回的东北角坐标
 * @param {awk_map_coord2d_t} south_west 返回的西南角坐标
 * @param {float} level 返回的地图级别
 * @return {成功返回0, 失败返回error: -1表示没有初始化 -3初始化的线程和当前调用不一致 -2表示overlay类型错误}
 */
int32_t mal_map_get_map_bounds(uint32_t map_id, mal_map_base_overlay_t *overlay, mal_map_coord2d_t *north_east, mal_map_coord2d_t *south_west, float *level){

    if (map_id == 0) { 
        MAL_LOG_ERROR("Invalid map_id: %u", map_id); 
        return -1;
     }
    if (!north_east || !south_west || !level) {
         MAL_LOG_ERROR("Output parameters cannot be NULL"); 
         return -1; 
        }
    if (overlay != NULL) {
        switch (overlay->geometry_type) {
            case MAL_MAP_OVERLAY_TYPE_POINT:
            case MAL_MAP_OVERLAY_TYPE_LINE:
            case MAL_MAP_OVERLAY_TYPE_POLYGON:
            case MAL_MAP_OVERLAY_TYPE_TRACK_NAVI: break;
            default: MAL_LOG_ERROR("Unsupported overlay type for bounds calculation: %d", overlay->geometry_type); return -2;
        }
    }
    awk_map_base_overlay_t *p_awk_base = NULL;
    awk_map_base_overlay_t temp_awk_base;
    if (overlay) {
        mal_to_awk_map_base_overlay_t(overlay, &temp_awk_base);
        p_awk_base = &temp_awk_base;
    }
    awk_map_coord2d_t ne, sw;
    float zoom_level = 0.0f;
    int32_t ret = awk_map_get_map_bounds(map_id, p_awk_base, &ne, &sw, &zoom_level);
    if (ret != 0) { 
        MAL_LOG_ERROR("Failed to get bounds from engine, error code: %d", ret); 
        return -1; 
    }
    north_east->lon = ne.lon; north_east->lat = ne.lat;
    south_west->lon = sw.lon; south_west->lat = sw.lat;
    *level = zoom_level;
    MAL_LOG_DEBUG("Bounds calculated: NE(%.6f, %.6f), SW(%.6f, %.6f), Level=%.2f", ne.lon, ne.lat, sw.lon, sw.lat, zoom_level);
    return 0;
}

/**
 * @brief 设置地图view的展示区域
 * 
 * @param map_id {uint32_t} map_id 地图实例id
 * @param map_view_rect 区域rect
 * @return int32_t {成功返回0, 失败返回error: -1表示没有初始化 -3初始化的线程和当前调用不一致}
 */
int32_t mal_map_set_map_view_rect(uint32_t map_id, mal_rect_area_t map_view_rect){
    
    if (map_id == 0) { 
        MAL_LOG_ERROR("Invalid map_id: %u", map_id);
         return -1; 
        }
    if (map_view_rect.width <= 0 || map_view_rect.height <= 0) {
        MAL_LOG_ERROR("Invalid rect: [x=%d, y=%d, width=%d, height=%d] - width and height must be positive", map_view_rect.x, map_view_rect.y, map_view_rect.width, map_view_rect.height);
        return -1;
    }
    awk_rect_area_t rect = {
         .x = map_view_rect.x, 
        .y = map_view_rect.y,
        .width = map_view_rect.width, 
        .height = map_view_rect.height 
    };
    int32_t ret = awk_map_set_map_view_rect(map_id, rect);
    if (ret != 0) { 
        MAL_LOG_ERROR("Failed to set map view rect for map_id=%u, error=%d", map_id, ret); 
        return -1;
     }
    MAL_LOG_DEBUG("Map view rect set successfully: map_id=%u, rect=[x=%d,y=%d,width=%d,height=%d]",map_id, map_view_rect.x, map_view_rect.y, map_view_rect.width, map_view_rect.height);
    return 0;
}
/**
 * @brief 获取地图级别，方法的调用需要在主流程线程中
 * @param {uint32_t} map_id 地图实例id
 * @return {成功返回当前级别 失败返回error: -1表示没有初始化  -2 未找到该map_id对应的地图 -3初始化的线程和当前调用不一致}
 */
float mal_map_get_level(uint32_t map_id){
   
    if (map_id == 0) {
         MAL_LOG_ERROR("Invalid map_id: %u", map_id); 
         return -2.0f; 
        }
    awk_map_posture_t posture;
    int32_t ret = awk_map_get_posture(map_id, &posture);
    if (ret != 0) {
         MAL_LOG_ERROR("Failed to get posture for map_id=%u, error=%d", map_id, ret);
          return -1.0f; 
        }
    float level = posture.level;
    MAL_LOG_DEBUG("Got map level: map_id=%u, level=%.2f", map_id, level);
    return level;
}
/**
 * @brief 设置地图anchor
 * 
 * @param map_id {uint32_t} map_id 地图实例id
 * @param anchor {mal_map_view_anchor_t} 地图view的锚点 
 * @return int32_t {成功返回0, 失败返回error: -1表示没有初始化 -3初始化的线程和当前调用不一致}
 */
int32_t mal_map_set_map_view_anchor(uint32_t map_id, mal_map_view_anchor_t anchor)
{
     if (map_id == 0) {
        MAL_LOG_ERROR("Invalid map_id: %u", map_id);
        return -1;
    }
    if (anchor.anchor_x < 0.0f || anchor.anchor_x > 1.0f ||
        anchor.anchor_y < 0.0f || anchor.anchor_y > 1.0f) {
        MAL_LOG_ERROR("Invalid anchor: anchor_x=%.2f, anchor_y=%.2f - must be in [0.0, 1.0]",
                      anchor.anchor_x, anchor.anchor_y);
        return -1;
    }
  
    awk_map_view_anchor_t awk_anchor;
    awk_anchor.anchor_x = anchor.anchor_x;
    awk_anchor.anchor_y = anchor.anchor_y;

    int32_t ret = awk_map_set_map_view_anchor(map_id, awk_anchor);

    if (ret != 0) {
        MAL_LOG_ERROR("Failed to set map view anchor for map_id=%u, error=%d", map_id, ret);
        return -1;
    }
    MAL_LOG_DEBUG("Map view anchor set successfully: map_id=%u, anchor_x=%.2f, anchor_y=%.2f",
                  map_id, anchor.anchor_x, anchor.anchor_y);

    return 0; 
}
/**
 * @brief 设置可见地区矩形区域
 * @param {uint32_t} map_id 地图实例id
 * @param {mal_navi_point_bounds_t} bounds  区域
 * @param {mal_edge_insets_t} insets  边缘插入
 * @return {成功返回0, 失败返回error: -1表示没有初始化 -3初始化的线程和当前调用不一致}
 */
int32_t mal_map_set_visible_bounds(uint32_t map_id, mal_navi_point_bounds_t bounds, mal_edge_insets_t insets){
    
      if (map_id == 0) {
        MAL_LOG_ERROR("Invalid map_id: %u", map_id);
        return -1;
    }
    if (bounds.north_east.lon < bounds.south_west.lon ||
        bounds.north_east.lat < bounds.south_west.lat) {
        MAL_LOG_ERROR("Invalid bounds: NE(%.6f,%.6f), SW(%.6f,%.6f) - not a valid geographic rectangle",
                      bounds.north_east.lon, bounds.north_east.lat,
                      bounds.south_west.lon, bounds.south_west.lat);
        return -1;
    }

    awk_navi_point_bounds_t awk_bounds = {
        .north_east = { .lon = bounds.north_east.lon, .lat = bounds.north_east.lat },
        .south_west = { .lon = bounds.south_west.lon, .lat = bounds.south_west.lat }
    };

    awk_edge_insets_t awk_insets = {
        .top    = insets.top,
        .left   = insets.left,
        .bottom = insets.bottom,
        .right  = insets.right
    };

    int32_t ret = awk_map_set_visible_bounds(map_id, awk_bounds, awk_insets);
    if (ret != 0) {
        MAL_LOG_ERROR("Failed to set visible bounds, error=%d", ret);
        return -1;
    }

    MAL_LOG_DEBUG("Visible bounds set successfully: map_id=%u, "
                  "NE(%.6f,%.6f), SW(%.6f,%.6f)",
                  map_id,
                  bounds.north_east.lon, bounds.north_east.lat,
                  bounds.south_west.lon, bounds.south_west.lat);

    return 0;
}
/**
 * @brief 在线请求并进行缓存瓦片，SDK内部会判断是否已经存在磁盘缓存和离线数据，如果存在缓存则不会走在线请求
 * @param {mal_rect_area_t} req_rect 需要缓存的屏幕区域
 * @param {mal_map_coord2d_t} *map_center 需要缓存的地图中心点
 * @param {float} map_level 需要缓存的地图级别
 * @param {int32_t} 请求的优先级，值请参考mal_http_priority
 * @return {返回大于0的值为请求id, 失败返回error: -1表示没有初始化 -3初始化的线程和当前调用不一致 -4表示参数非法}
 */
int32_t mal_map_request_tiles(mal_rect_area_t req_rect, mal_map_coord2d_t map_center, float map_level, int32_t priority)
{
      if (req_rect.width <= 0 || req_rect.height <= 0) {
        MAL_LOG_ERROR("Invalid req_rect: [x=%d,y=%d,w=%d,h=%d] - dimensions must be positive",
                      req_rect.x, req_rect.y, req_rect.width, req_rect.height);
        return -4; 
    }
    if (map_center.lon < -180.0 || map_center.lon > 180.0 ||
        map_center.lat < -90.0  || map_center.lat > 90.0) {
        MAL_LOG_ERROR("Invalid map_center: lon=%.6f, lat=%.6f", map_center.lon, map_center.lat);
        return -4;
    }
    if (map_level < 3.0f || map_level > 20.0f) {
        MAL_LOG_ERROR("Invalid map_level: %.2f - must be in [3.0, 20.0]", map_level);
        return -4;
    }
    awk_rect_area_t awk_rect = {
        .x      = req_rect.x,
        .y      = req_rect.y,
        .width  = req_rect.width,
        .height = req_rect.height
    };

    awk_map_coord2d_t awk_center = {
        .lon = map_center.lon,
        .lat = map_center.lat
    };

    int32_t request_id = awk_map_request_tiles(awk_rect, awk_center, map_level, priority);
    if (request_id <= 0) {
        MAL_LOG_ERROR("awk_map_request_tiles failed, returned: %d", request_id);
        return -1; // 底层未初始化或系统错误
    }

    MAL_LOG_DEBUG("Tile request success: id=%d, rect=[%d,%d,%d,%d], center=(%.6f,%.6f), level=%.2f",
                  request_id,
                  req_rect.x, req_rect.y, req_rect.width, req_rect.height,
                  map_center.lon, map_center.lat, map_level);

    return request_id; // 成功返回正数请求ID

}
/**
 * @brief 取消在线请求缓存瓦片
 * @param {int32_t} req_id 请求id
 * @return {成功返回0,  失败返回error: -1表示没有初始化 -3初始化的线程和当前调用不一致}
 */
int32_t mal_map_cancel_request_tiles(int32_t req_id){
     if (req_id <= 0) {
        MAL_LOG_WARN("Invalid request ID: %d - ignored but treated as success", req_id);
        return 0; 
    }
    int32_t ret = awk_map_cancel_request_tiles(req_id);

    if (ret != 0) {
        MAL_LOG_ERROR("Failed to cancel tile request (req_id=%d), error=%d", req_id, ret);
        return -1; // 映射到底层未初始化或其他系统错误
    }
    MAL_LOG_DEBUG("Tile request cancelled successfully: req_id=%d", req_id);
    return 0; // 成功

}
/**
 * @brief 计算两点之间距离
 *
 * @param {double} lon1 经度1
 * @param {double} lat1 纬度1
 * @param {double} lon2 经度2
 * @param {double} lat2 纬度2
 */
double mal_map_calc_points_distance(double lon1, double lat1, double lon2, double lat2){
    if (lon1 < -180.0 || lon1 > 180.0 ||
        lat1 < -90.0  || lat1 > 90.0) {
        MAL_LOG_WARN("Invalid point 1: lon=%.6f, lat=%.6f", lon1, lat1);
        return 0.0;
    }
    if (lon2 < -180.0 || lon2 > 180.0 ||
        lat2 < -90.0  || lat2 > 90.0) {
        MAL_LOG_WARN("Invalid point 2: lon=%.6f, lat=%.6f", lon2, lat2);
        return 0.0;
    }

    double distance = awk_map_calc_points_distance(lon1, lat1, lon2, lat2);
    return distance; // 单位：米

}
/**
 * @brief WGS84坐标转AMap坐标
 *
 * @param lng_wgs WGS84经度
 * @param lat_wgs WGS84纬度
 * @param lng_mgs AMap经度
 * @param lat_mgs AMap纬度
 */
void mal_map_wgs84_to_mgs(double lng_wgs, double lat_wgs, double *lng_mgs, double *lat_mgs){
    if (lng_mgs == NULL || lat_mgs == NULL) {
        MAL_LOG_ERROR("Output parameters 'lng_mgs' or 'lat_mgs' is NULL");
        return;
    }
    if (lng_wgs < -180.0 || lng_wgs > 180.0 ||
        lat_wgs < -90.0  || lat_wgs > 90.0) {
        MAL_LOG_WARN("Invalid WGS84 coordinate: lng=%.6f, lat=%.6f", lng_wgs, lat_wgs);
        *lng_mgs = lng_wgs;
        *lat_mgs = lat_wgs;
        return;
    }

    awk_map_wgs84_to_mgs(lng_wgs, lat_wgs, lng_mgs, lat_mgs);

}



