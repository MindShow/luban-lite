/**
 * @file mal_awk_adapter.c
 * @brief MAL层与AWK地图SDK的适配实现
 * @details 实现MAL层接口到AWK SDK的桥接，包括地图初始化、视图管理、覆盖物操作和导航功能
 */

#include <autoconf.h>
#include <awk_defines.h>
#include <map/awk_map.h>
#include <awk.h>
#include <string.h>
#include <math.h>

#include "awk_system_adapter.h"
#include "awk_mal_render_adapter.h"
#include "mal_map_api.h"
#include "mal_awk_convert.h" 

/************************** 导航上下文管理 **************************/
// 全局导航上下文管理
typedef struct {
    mal_map_navigation_path_t nav_path;           //!< 导航路径数据
    mal_map_navigation_config_t config;           //!< 导航配置参数
    bool is_initialized;                          //!< 是否已初始化
    bool is_navigating;                           //!< 是否正在导航
    uint32_t map_id;                              //!< 关联的地图ID
    int current_path_index;                       //!< 当前路径点索引
    float total_distance;                         //!< 总距离（米）
    float traveled_distance;                      //!< 已行驶距离（米）
} navigation_context_t;

static navigation_context_t g_nav_ctx = {0};      //!< 全局导航上下文

/************************** 私有函数声明 **************************/
static int32_t mal_map_clear_navigation_overlays(uint32_t map_id);
static int32_t mal_map_get_turn_guidance(uint32_t map_id, mal_map_turn_guidance_t* guidance);

/************************** 地图基础接口实现 **************************/

/**
 * @brief 初始化地图上下文
 * @param mal_context MAL层上下文参数
 * @return 成功返回0，失败返回错误码
 * @note 必须在所有地图操作前调用，需通过mal_map_uninit释放资源
 */
int32_t mal_map_init(mal_context_t mal_context)
{
	int32_t ret;
	awk_context_t context;
	
	// 初始化上下文结构
	memset(&context, 0, sizeof(awk_context_t));
	
	// 设置基础参数
	context.device_id = "123";
	context.key = "da4332849a96e764f0c66b2a11aff836";
	context.root_dir = CONFIG_APP_FAT_DISK;
	context.offline_map_dir = CONFIG_APP_FAT_DISK "/map";
	context.tile_disk_cache_max_size = 0;
	context.tile_mem_cache_max_size = 1536;
	context.tile_style = AWK_MAP_TILE_STYLE_STANDARD_GRID;
	context.tile_load_mode = AWK_MAP_TILE_LOAD_OFFLINE;
	context.tile_pixel_mode = (awk_pixel_mode_t)mal_context.tile_pixel_mode;
	context.tile_clip_load = false;
	context.tile_background_custom_draw = false;
	
	// 设置内存适配器
	context.fast_memory_adapter.mem_malloc = awk_fast_mem_malloc_adapter;
	context.fast_memory_adapter.mem_free = awk_fast_mem_free_adapter;
	context.memory_adapter.mem_malloc = awk_mem_malloc_adapter;
	context.memory_adapter.mem_free = awk_mem_free_adapter;
	context.memory_adapter.mem_calloc = awk_mem_calloc_adapter;
	context.memory_adapter.mem_realloc = awk_mem_realloc_adapter;
	
	// 设置文件适配器
	context.file_adapter.file_open = awk_file_open_adapter;
	context.file_adapter.file_close = awk_file_close_adapter;
	context.file_adapter.file_read = awk_file_read_adapter;
	context.file_adapter.file_write = awk_file_write_adapter;
	context.file_adapter.file_mkdir = awk_file_mkdir_adapter;
	context.file_adapter.file_exists = awk_file_exists_adapter;
	context.file_adapter.file_remove = awk_file_remove_adapter;
	context.file_adapter.file_opendir = awk_file_opendir_adapter;
	context.file_adapter.file_closedir = awk_file_closedir_adapter;
	context.file_adapter.file_readdir = awk_file_readdir_adapter;
	context.file_adapter.file_seek = awk_file_seek_adapter;
	context.file_adapter.file_flush = awk_file_flush_adapter;
	context.file_adapter.file_rmdir = awk_file_rmdir_adapter;
	context.file_adapter.file_dir_exists = awk_file_dir_exists_adapter;
	context.file_adapter.file_get_size = awk_file_get_size_adapter;
	context.file_adapter.file_get_last_access = awk_file_get_last_access_adapter;
	context.file_adapter.file_rename = awk_file_rename_adapter;
	context.file_adapter.file_unzip = awk_file_unzip_adapter;
	
	// 设置网络适配器
	context.network_adapter.send = awk_aos_network_adapter_send_adapter;
	context.network_adapter.cancel = awk_aos_network_adapter_cancel_adapter;

	// 初始化渲染适配器
	awk_render_adapter_init(mal_context.render_adapter, mal_context.map_render_callback);
	
	// 设置渲染适配器
	context.render_adapter.begin_drawing = awk_render_begin_drawing_adapter;
	context.render_adapter.commit_drawing = awk_render_commit_drawing_adapter;
	context.render_adapter.draw_point = awk_render_point_adapter;
	context.render_adapter.draw_polyline = awk_render_polyline_adapter;
	context.render_adapter.draw_polygon = awk_render_polygon_adapter;
	context.render_adapter.draw_bitmap = awk_render_bitmap_adapter;
	context.render_adapter.draw_color = awk_render_color_adapter;
	context.render_adapter.draw_text = awk_render_draw_text_adapter;
	context.render_adapter.measure_text = awk_render_measure_text_adapter;
	
	// 设置线程和系统适配器
	context.thread_adapter.get_thread_id = awk_get_thread_id_adapter;
	context.system_adapter.get_system_time = awk_get_system_time_adapter;
	context.system_adapter.log_printf = awk_printf_adapter;
	
	// 调用AWK初始化
	ret = awk_init(&context);
	return ret;
}

/**
 * @brief 反初始化地图
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_uninit(void)
{
	awk_render_adapter_deinit();
	return awk_uninit();
}

/**
 * @brief 创建地图视图
 * @param param 创建参数
 * @return 成功返回map_id（正数），失败返回负数错误码
 * @note 返回的map_id需通过mal_map_destroy_view释放
 */
int32_t mal_map_create_view(mal_map_view_create_param_t param)
{
	int32_t map_id;
	
	// 创建地图视图
	map_id = awk_map_create_view(mal_to_awk_map_view_param_t(param.view_param));
	if (map_id < 0) {
		return map_id;
	}
	
	// 设置初始中心点和缩放级别
	awk_map_set_center(map_id, mal_to_awk_map_coord2d_t(param.map_center));
	awk_map_set_level(map_id, param.zoom);

	// 设置渲染回调
	awk_map_render_callback_t render_callback;
	render_callback.on_point_begin_draw = awk_map_on_point_begin_draw_callback;
	render_callback.on_point_end_draw = awk_map_on_point_end_draw_callback;
	render_callback.on_line_begin_draw = awk_map_on_line_begin_draw_callback;
	render_callback.on_line_end_draw = awk_map_on_line_end_draw_callback;
	render_callback.on_polygon_begin_draw = awk_map_on_polygon_begin_draw_callback;
	render_callback.on_polygon_end_draw = awk_map_on_polygon_end_draw_callback;
	render_callback.on_poi_begin_draw = awk_map_on_poi_begin_draw_callback;
	render_callback.on_poi_end_draw = awk_map_on_poi_end_draw_callback;
	render_callback.on_tile_begin_draw = awk_map_on_tile_begin_draw_callback;
	render_callback.on_tile_end_draw = awk_map_on_tile_end_draw_callback;
	
	// 设置渲染事件回调
	awk_map_set_render_callback(render_callback);
	return map_id;
}

// ... 其他基础接口实现（保持原有代码，添加详细注释）...
int32_t mal_map_destroy_view(uint32_t map_id)
{
	return awk_map_destroy_view(map_id);
}

int32_t mal_map_do_render(void)
{
	return awk_map_do_render();
}

int32_t mal_map_pause_render(uint32_t map_id)
{
	return awk_map_pause_render(map_id);
}

int32_t mal_map_resume_render(uint32_t map_id)
{
	return awk_map_resume_render(map_id);
}

int32_t mal_map_add_texture(const mal_map_texture_data_t *texture_data)
{
	if (!texture_data) {
        return MAL_API_NULL_PARAM;
    }
	awk_map_texture_data_t awk_tex;
	mal_to_awk_map_texture_data_t(texture_data, &awk_tex);
	return awk_map_add_texture(&awk_tex);
}

int32_t mal_map_update_texture(uint32_t texture_id, const mal_map_texture_data_t *texture_data)
{
	awk_map_texture_data_t awk_tex;
	mal_to_awk_map_texture_data_t(texture_data, &awk_tex);
	return awk_map_update_texture(texture_id, &awk_tex);
}

int32_t mal_map_remove_texture(uint32_t texture_id)
{
	return awk_map_remove_texture(texture_id);
}

int32_t mal_map_init_point_overlay(mal_map_point_overlay_t *point_overlay)
{
	if (!point_overlay) {
        return MAL_API_NULL_PARAM;
    }
	awk_map_point_overlay_t awk_overlay = {0};
	mal_to_awk_map_point_overlay_t(point_overlay, &awk_overlay);
	int32_t result = awk_map_init_point_overlay(&awk_overlay);
    if (result != MAL_API_SUCCESS) {
        return result;
    }
	awk_to_mal_map_point_overlay_t(&awk_overlay, point_overlay);
	return result;
}

int32_t mal_map_init_line_overlay(mal_map_polyline_overlay_t *line_overlay)
{
	if (!line_overlay) {
		return MAL_API_NULL_PARAM;
	}
	awk_map_polyline_overlay_t awk_line_overlay = {0};
	mal_to_awk_map_polyline_overlay_t(line_overlay, &awk_line_overlay);
	int32_t result = awk_map_init_line_overlay(&awk_line_overlay);
	if (result != MAL_API_SUCCESS) {
        return result;
    }
	awk_to_mal_map_polyline_overlay_t(&awk_line_overlay, line_overlay);
	return result;
}

int32_t mal_map_init_polygon_overlay(mal_map_polygon_overlay_t *polygon_overlay)
{
	if (!polygon_overlay) {
		return MAL_API_NULL_PARAM;
	}
	awk_map_polygon_overlay_t awk_polygon_overlay = {0};
	mal_to_awk_map_polygon_overlay_t(polygon_overlay, &awk_polygon_overlay);
	int32_t result = awk_map_init_polygon_overlay(&awk_polygon_overlay);
	if (result != MAL_API_SUCCESS) {
        return result;
    }
	awk_to_mal_map_polygon_overlay_t(&awk_polygon_overlay, polygon_overlay);
	return result;
}

int32_t mal_map_add_overlay(uint32_t map_id, mal_map_base_overlay_t *overlay)
{
	// 两个结构体的第一个成员的类型相同，那么该结构体的起始地址与其第一个成员的地址相同(C继承的标准手法)
	// 这里的mal_map_base_overlay_t并没有代表实际类型，实际可能是点、线、面
	if (!overlay) {
		return awk_map_add_overlay(map_id, NULL);
	}
	switch (overlay->geometry_type)
	{
		case MAL_MAP_OVERLAY_TYPE_POINT: {
			awk_map_point_overlay_t awk_overlay = {0};
			mal_to_awk_map_point_overlay_t((mal_map_point_overlay_t*)overlay, &awk_overlay);
			return awk_map_add_overlay(map_id, (awk_map_base_overlay_t *)&awk_overlay);
		}
		case MAL_MAP_OVERLAY_TYPE_LINE: {
			awk_map_polyline_overlay_t awk_line_overlay = {0};
			mal_to_awk_map_polyline_overlay_t((mal_map_polyline_overlay_t*)overlay, &awk_line_overlay);
			return awk_map_add_overlay(map_id, (awk_map_base_overlay_t *)&awk_line_overlay);
		}
		case MAL_MAP_OVERLAY_TYPE_POLYGON: {
			awk_map_polygon_overlay_t awk_polygon_overlay = {0};
			mal_to_awk_map_polygon_overlay_t((mal_map_polygon_overlay_t*)overlay, &awk_polygon_overlay);
			return awk_map_add_overlay(map_id, (awk_map_base_overlay_t *)&awk_polygon_overlay);
		}
		default:
			return awk_map_add_overlay(map_id, NULL);
	}
}

int32_t mal_map_update_overlay(uint32_t map_id, mal_map_base_overlay_t *overlay)
{
	if (!overlay) {
		return awk_map_update_overlay(map_id, NULL);
	}
	switch (overlay->geometry_type)
	{
		case MAL_MAP_OVERLAY_TYPE_POINT: {
			awk_map_point_overlay_t awk_overlay = {0};
			mal_to_awk_map_point_overlay_t((mal_map_point_overlay_t*)overlay, &awk_overlay);
			return awk_map_update_overlay(map_id, (awk_map_base_overlay_t *)&awk_overlay);
		}
		case MAL_MAP_OVERLAY_TYPE_LINE: {
			awk_map_polyline_overlay_t awk_line_overlay = {0};
			mal_to_awk_map_polyline_overlay_t((mal_map_polyline_overlay_t*)overlay, &awk_line_overlay);
			return awk_map_update_overlay(map_id, (awk_map_base_overlay_t *)&awk_line_overlay);
		}
		case MAL_MAP_OVERLAY_TYPE_POLYGON: {
			awk_map_polygon_overlay_t awk_polygon_overlay = {0};
			mal_to_awk_map_polygon_overlay_t((mal_map_polygon_overlay_t*)overlay, &awk_polygon_overlay);
			return awk_map_update_overlay(map_id, (awk_map_base_overlay_t *)&awk_polygon_overlay);
		}
		default:
			return awk_map_update_overlay(map_id, NULL);
	}
}

int32_t mal_map_remove_overlay(uint32_t map_id, uint32_t overlay_id)
{
	return awk_map_remove_overlay(map_id, overlay_id);
}

/**
 * 私有方法不对外暴露
 */
mal_map_base_overlay_t * awk_to_mal_map_base_overlay_t(const awk_map_base_overlay_t* src) {
	if (!src) {
		return NULL;
	}
	switch (src->geometry_type)
	{
		case AWK_MAP_OVERLAY_TYPE_POINT: {
			mal_map_base_overlay_t* mal_overylay = (mal_map_base_overlay_t*)awk_mem_malloc_adapter(sizeof(mal_map_point_overlay_t));
			awk_to_mal_map_point_overlay_t((awk_map_point_overlay_t*)src, (mal_map_point_overlay_t*)mal_overylay);
			return mal_overylay;
		}
		case AWK_MAP_OVERLAY_TYPE_LINE: {
			mal_map_base_overlay_t* mal_overylay = (mal_map_base_overlay_t*)awk_mem_malloc_adapter(sizeof(mal_map_polyline_overlay_t));
			awk_to_mal_map_polyline_overlay_t((awk_map_polyline_overlay_t*)src, (mal_map_polyline_overlay_t*)mal_overylay);
			return mal_overylay;
		}
		case AWK_MAP_OVERLAY_TYPE_POLYGON: {
			mal_map_base_overlay_t* mal_overylay = (mal_map_base_overlay_t*)awk_mem_malloc_adapter(sizeof(mal_map_polygon_overlay_t));
			awk_to_mal_map_polygon_overlay_t((awk_map_polygon_overlay_t*)src, (mal_map_polygon_overlay_t*)mal_overylay);
			return mal_overylay;
		}
		default:
			// 不支持的转换类型
			return NULL;
	}
}

// 统一走内存copy，外部释放的规则，否则后续有新的SDK接入，结构不一致后，此处复制上层需要修改
const mal_map_base_overlay_t *mal_map_find_overlay(uint32_t map_id, uint32_t overlay_id)
{
	// 如果后续结构不一致了，此处不能强转，所以是不是应
	const awk_map_base_overlay_t* awk_map_base_overlay = awk_map_find_overlay(map_id, overlay_id);
	if (!awk_map_base_overlay) {
        return NULL;
    }
	return awk_to_mal_map_base_overlay_t(awk_map_base_overlay);
}

uint32_t mal_map_get_overlay_count(uint32_t map_id)
{
	return awk_map_get_overlay_count(map_id);
}

const mal_map_base_overlay_t *mal_map_get_overlay(uint32_t map_id, uint32_t index)
{
	// 返回指针生命周期由底层管理，调用者不free, 后续兼容建议让接口调用方释放内存，此处进行copy, 其实正常应用调用者传入buffer
	const awk_map_base_overlay_t* awk_map_base_overlay = awk_map_get_overlay(map_id, index);
	return awk_to_mal_map_base_overlay_t(awk_map_base_overlay);
}

int32_t mal_map_release_overlay(mal_map_base_overlay_t * overlay) {
	if (!overlay) {
		return MAL_API_NULL_PARAM;
	}
	// 处理含动态内存的类型
	if (overlay->geometry_type == MAL_MAP_OVERLAY_TYPE_POLYGON) {
		mal_map_polygon_overlay_t *poly = (mal_map_polygon_overlay_t *)overlay;
		awk_mem_free_adapter(poly->points); // 安全：即使 points == NULL，free 也安全
	}
	// 其他类型（POINT/LINE）无内部堆内存，直接 free 即可
	awk_mem_free_adapter(overlay);
	return MAL_API_SUCCESS;
}

int32_t mal_map_set_view_port(uint32_t map_id, mal_map_view_port_t view_port)
{
	return awk_map_set_view_port(map_id, mal_to_awk_map_view_port_t(view_port));
}

int32_t mal_map_set_render_callback(mal_map_render_callback_t callback)
{
	return awk_map_set_render_callback(mal_to_awk_map_render_callback_t(callback));
}

int32_t mal_map_set_center(uint32_t map_id, mal_map_coord2d_t coord2d)
{
	return awk_map_set_center(map_id, mal_to_awk_map_coord2d_t(coord2d));
}

int32_t mal_map_set_level(uint32_t map_id, float level)
{
	return awk_map_set_level(map_id, level);
}

int32_t mal_map_set_roll_angle(uint32_t map_id, float roll_angle)
{
	return awk_map_set_roll_angle(map_id, roll_angle);
}

int32_t mal_map_get_posture(uint32_t map_id, mal_map_posture_t *posture)
{
	awk_map_posture_t awk_map_posture = {0};
	int32_t ret = awk_map_get_posture(map_id, &awk_map_posture);
	awk_to_mal_map_posture_t(&awk_map_posture, posture);
	// awk_map_posture为栈变量无须清理内存
	return ret;
}

int32_t mal_map_lonlat_to_xy(uint32_t map_id, mal_map_coord2d_t lonlat, int32_t *x, int32_t *y)
{
	return awk_map_lonlat_to_xy(map_id, mal_to_awk_map_coord2d_t(lonlat), x, y);
}

int32_t mal_map_xy_to_lonlat(uint32_t map_id, int32_t x, int32_t y, mal_map_coord2d_t *lonlat)
{
	awk_map_coord2d_t awk_map_coord2d = {0};
	int32_t ret = awk_map_xy_to_lonlat(map_id, x, y, &awk_map_coord2d);
	awk_to_mal_map_coord2d_t(&awk_map_coord2d, lonlat);
	return ret;
}

int32_t mal_map_touch_begin(uint32_t map_id, int32_t x, int32_t y)
{
	return awk_map_touch_begin(map_id, x, y);
}

int32_t mal_map_touch_update(uint32_t map_id, int32_t x, int32_t y)
{
	return awk_map_touch_update(map_id, x, y);
}

int32_t mal_map_touch_end(uint32_t map_id, int32_t x, int32_t y)
{
	return awk_map_touch_end(map_id, x, y);
}

mal_map_point_overlay_t **mal_map_click_points(uint32_t map_id, int32_t x, int32_t y, int32_t *overlay_count)
{
	awk_map_point_overlay_t **awk_click_points = awk_map_click_points(map_id, x, y, overlay_count);
	if (!awk_click_points || !overlay_count || *overlay_count <= 0) {
		return NULL;
	}
	mal_map_point_overlay_t **mal_list = awk_mem_malloc_adapter((*overlay_count) * sizeof(*mal_list));
	if (!mal_list) {
		return NULL;
	} 

	for (int32_t i = 0; i < *overlay_count; ++i) {
        mal_list[i] = awk_mem_malloc_adapter(sizeof(mal_map_point_overlay_t));
        if (!mal_list[i]) {
			// 已分配内存全部释放
            for (int32_t j = 0; j < i; ++j) {
				awk_mem_free_adapter(mal_list[j]);
			}
            awk_mem_free_adapter(mal_list);
            return NULL;
        }
        awk_to_mal_map_point_overlay_t(awk_click_points[i], mal_list[i]);
    }
	
	// 释放awk_click_points
	awk_map_release_overlays((awk_map_base_overlay_t **)awk_click_points, *overlay_count);
	return mal_list;
}

int32_t mal_map_release_overlays(mal_map_base_overlay_t **overlays, int32_t overlay_count)
{
	if (!overlays || overlay_count <= 0) {
        return 0;
    }
    for (int32_t i = 0; i < overlay_count; ++i) {
        if (overlays[i] == NULL) {
			continue;
		}

        // 处理含动态内存的类型
        if (overlays[i]->geometry_type == MAL_MAP_OVERLAY_TYPE_POLYGON) {
            mal_map_polygon_overlay_t *poly = (mal_map_polygon_overlay_t *)overlays[i];
            awk_mem_free_adapter(poly->points); // 安全：即使 points == NULL，free 也安全
        }
        // 其他类型（POINT/LINE）无内部堆内存，直接 free 即可
        awk_mem_free_adapter(overlays[i]);
    }
   awk_mem_free_adapter(overlays);;
    return 0; // 0 表示成功

}

/************************** 循迹导航功能实现 **************************/

/**
 * @brief 初始化循迹导航
 * @param map_id 地图ID
 * @param config 导航配置
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_navigation_init(uint32_t map_id, const mal_map_navigation_config_t* config)
{
    if (!config) {
        return MAL_API_NULL_PARAM;
    }
    
    // 重置导航上下文
    memset(&g_nav_ctx, 0, sizeof(navigation_context_t));
    
    // 保存配置和地图ID
    g_nav_ctx.config = *config;
    g_nav_ctx.map_id = map_id;
    g_nav_ctx.is_initialized = true;
    
    // 初始化AWK层的导航功能
    awk_navigation_config_t awk_config = {
        .path_width = config->path_width,
        .path_color = config->path_color,
        .traveled_color = config->traveled_color,
        .position_marker_size = config->position_marker_size
    };
    
    int32_t ret = awk_map_navigation_init(map_id, &awk_config);
    if (ret != MAL_API_SUCCESS) {
        g_nav_ctx.is_initialized = false;
        return ret;
    }
    
    return MAL_API_SUCCESS;
}

/**
 * @brief 设置导航路径
 * @param map_id 地图ID
 * @param path_points 路径点数组
 * @param point_count 路径点数量
 * @param start_name 起点名称
 * @param end_name 终点名称
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_set_navigation_path(uint32_t map_id, 
                                  const mal_map_coord2d_t* path_points, 
                                  int32_t point_count,
                                  const char* start_name,
                                  const char* end_name)
{
    if (!path_points || point_count <= 0 || !start_name || !end_name) {
        return MAL_API_NULL_PARAM;
    }
    
    if (!g_nav_ctx.is_initialized || g_nav_ctx.map_id != map_id) {
        return MAL_API_INIT_FAILED;
    }
    
    // 转换坐标点到AWK格式
    awk_map_coord2d_t* awk_points = awk_mem_malloc_adapter(point_count * sizeof(awk_map_coord2d_t));
    if (!awk_points) {
        return MAL_API_INVALID_PARAM;
    }
    
    for (int32_t i = 0; i < point_count; i++) {
        awk_points[i] = mal_to_awk_map_coord2d_t(path_points[i]);
    }
    
    // 调用AWK层设置路径
    int32_t ret = awk_map_set_navigation_path(map_id, awk_points, point_count, start_name, end_name);
    
    // 释放临时内存
    awk_mem_free_adapter(awk_points);
    
    if (ret == MAL_API_SUCCESS) {
        // 保存路径信息到导航上下文
        g_nav_ctx.current_path_index = 0;
        g_nav_ctx.traveled_distance = 0.0f;
        
        // 计算总距离（简化计算，实际应该使用更精确的球面距离）
        if (point_count > 1) {
            g_nav_ctx.total_distance = 0.0f;
            for (int32_t i = 1; i < point_count; i++) {
                double dx = path_points[i].lon - path_points[i-1].lon;
                double dy = path_points[i].lat - path_points[i-1].lat;
                g_nav_ctx.total_distance += sqrt(dx*dx + dy*dy) * 111319.0f; // 近似转换为米
            }
        }
        
        // 初始化导航路径覆盖物
        mal_map_navigation_path_t* nav_path = &g_nav_ctx.nav_path;
        nav_path->is_navigating = false;
        nav_path->total_distance = g_nav_ctx.total_distance;
        nav_path->traveled_distance = 0.0f;
    }
    
    return ret;
}

/**
 * @brief 开始循迹导航
 * @param map_id 地图ID
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_start_navigation(uint32_t map_id)
{
    if (!g_nav_ctx.is_initialized || g_nav_ctx.map_id != map_id) {
        return MAL_API_INIT_FAILED;
    }
    
    // 检查是否有有效的路径
    if (g_nav_ctx.total_distance <= 0) {
        return MAL_API_INVALID_PARAM;
    }
    
    // 调用AWK层开始导航
    int32_t ret = awk_map_start_navigation(map_id);
    if (ret == MAL_API_SUCCESS) {
        g_nav_ctx.is_navigating = true;
        g_nav_ctx.nav_path.is_navigating = true;
        
        // 设置地图为导航模式（车头向上）
        mal_map_set_navigation_view(map_id, 0.0f, 0); // 0-车头向上模式
        
        // 自动缩放以显示完整路径
        mal_map_zoom_to_path(map_id, 50); // 50像素边距
    }
    
    return ret;
}

/**
 * @brief 暂停导航
 * @param map_id 地图ID
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_pause_navigation(uint32_t map_id)
{
    if (!g_nav_ctx.is_initialized || g_nav_ctx.map_id != map_id) {
        return MAL_API_INIT_FAILED;
    }
    
    if (!g_nav_ctx.is_navigating) {
        return MAL_API_SUCCESS; // 已经是暂停状态
    }
    
    int32_t ret = awk_map_pause_navigation(map_id);
    if (ret == MAL_API_SUCCESS) {
        g_nav_ctx.is_navigating = false;
        g_nav_ctx.nav_path.is_navigating = false;
    }
    
    return ret;
}

/**
 * @brief 恢复导航
 * @param map_id 地图ID
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_resume_navigation(uint32_t map_id)
{
    if (!g_nav_ctx.is_initialized || g_nav_ctx.map_id != map_id) {
        return MAL_API_INIT_FAILED;
    }
    
    if (g_nav_ctx.is_navigating) {
        return MAL_API_SUCCESS; // 已经在导航中
    }
    
    int32_t ret = awk_map_resume_navigation(map_id);
    if (ret == MAL_API_SUCCESS) {
        g_nav_ctx.is_navigating = true;
        g_nav_ctx.nav_path.is_navigating = true;
    }
    
    return ret;
}

/**
 * @brief 停止导航
 * @param map_id 地图ID
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_stop_navigation(uint32_t map_id)
{
    if (!g_nav_ctx.is_initialized || g_nav_ctx.map_id != map_id) {
        return MAL_API_INIT_FAILED;
    }
    
    int32_t ret = awk_map_stop_navigation(map_id);
    
    // 重置导航状态
    g_nav_ctx.is_navigating = false;
    g_nav_ctx.nav_path.is_navigating = false;
    g_nav_ctx.current_path_index = 0;
    g_nav_ctx.traveled_distance = 0.0f;
    g_nav_ctx.nav_path.traveled_distance = 0.0f;
    
    // 清除导航覆盖物
    mal_map_clear_navigation_overlays(map_id);
    
    return ret;
}

/**
 * @brief 更新当前位置（导航核心）
 * @param map_id 地图ID
 * @param current_pos 当前位置坐标
 * @param accuracy 定位精度（米）
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_update_navigation_position(uint32_t map_id, 
                                          const mal_map_coord2d_t* current_pos,
                                          float accuracy)
{
    if (!current_pos) {
        return MAL_API_NULL_PARAM;
    }
    
    if (!g_nav_ctx.is_initialized || g_nav_ctx.map_id != map_id) {
        return MAL_API_INIT_FAILED;
    }
    
    if (!g_nav_ctx.is_navigating) {
        return MAL_API_SUCCESS; // 不在导航状态，静默成功
    }
    
    // 转换坐标格式
    awk_map_coord2d_t awk_pos = mal_to_awk_map_coord2d_t(*current_pos);
    
    // 调用AWK层更新位置
    int32_t ret = awk_map_update_navigation_position(map_id, &awk_pos, accuracy);
    
    if (ret == MAL_API_SUCCESS) {
        // 更新导航上下文中的位置信息
        // 这里可以添加偏航检测、进度计算等逻辑
        
        // 触发触觉反馈（如果配置了）
        if (g_nav_ctx.config.vibration_intensity > 0) {
            // 检查是否需要转向提示
            mal_map_turn_guidance_t guidance;
            if (mal_map_get_turn_guidance(map_id, &guidance) == MAL_API_SUCCESS) {
                if (guidance.distance_to_next < 100) { // 100米内有关键转向
                    mal_map_trigger_haptic_feedback(map_id, 0); // 转向提示振动
                }
            }
        }
        
        // 检查偏航
        float deviation = mal_map_check_path_deviation(map_id, current_pos, 50.0f); // 50米最大偏航
        if (deviation > 0) {
            // 偏航处理
            if (deviation > 100.0f) { // 偏航超过100米
                mal_map_trigger_haptic_feedback(map_id, 1); // 偏航警告振动
                
                // 自动重新路径规划（可选）
                if (g_nav_ctx.config.auto_reroute) {
                    mal_map_recalculate_path(map_id, current_pos);
                }
            }
        }
    }
    
    return ret;
}

/**
 * @brief 设置导航视角模式
 * @param map_id 地图ID
 * @param heading 车头方向（度，0-360）
 * @param mode 视角模式（0-车头向上，1-北向上，2-概览模式）
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_set_navigation_view(uint32_t map_id, float heading, int mode)
{
    return awk_map_set_navigation_view(map_id, heading, mode);
}

/**
 * @brief 自动缩放地图以显示完整路径
 * @param map_id 地图ID
 * @param padding 边距（像素）
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_zoom_to_path(uint32_t map_id, int padding)
{
    return awk_map_zoom_to_path(map_id, padding);
}

/**
 * @brief 触发触觉反馈（振动）
 * @param map_id 地图ID
 * @param pattern 振动模式
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_trigger_haptic_feedback(uint32_t map_id, int pattern)
{
    if (g_nav_ctx.config.vibration_intensity > 0) {
        return awk_map_trigger_haptic_feedback(map_id, pattern, g_nav_ctx.config.vibration_intensity);
    }
    return MAL_API_SUCCESS;
}

/**
 * @brief 检查当前位置是否偏离导航路径
 * @param map_id 地图ID
 * @param current_pos 当前位置坐标
 * @param max_deviation 最大允许偏离距离（米）
 * @return 返回实际偏离距离（米）
 */
float mal_map_check_path_deviation(uint32_t map_id, const mal_map_coord2d_t* current_pos, float max_deviation)
{
    awk_map_coord2d_t awk_pos = mal_to_awk_map_coord2d_t(*current_pos);
    return awk_map_check_path_deviation(map_id, &awk_pos, max_deviation);
}

/**
 * @brief 重新计算路径规划（偏航时调用）
 * @param map_id 地图ID
 * @param current_pos 当前位置坐标
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_recalculate_path(uint32_t map_id, const mal_map_coord2d_t* current_pos)
{
    awk_map_coord2d_t awk_pos = mal_to_awk_map_coord2d_t(*current_pos);
    return awk_map_recalculate_path(map_id, &awk_pos);
}

/************************** 私有函数实现 **************************/

/**
 * @brief 清除导航覆盖物
 * @param map_id 地图ID
 * @return 成功返回0，失败返回错误码
 */
static int32_t mal_map_clear_navigation_overlays(uint32_t map_id)
{
    // 清除路径线
    if (g_nav_ctx.nav_path.base_path.points) {
        mal_map_remove_overlay(map_id, g_nav_ctx.nav_path.base_path.base.overlay_id);
        awk_mem_free_adapter(g_nav_ctx.nav_path.base_path.points);
    }
    
    // 清除起点标记
    if (g_nav_ctx.nav_path.start_marker.base.overlay_id != 0) {
        mal_map_remove_overlay(map_id, g_nav_ctx.nav_path.start_marker.base.overlay_id);
    }
    
    // 清除终点标记
    if (g_nav_ctx.nav_path.end_marker.base.overlay_id != 0) {
        mal_map_remove_overlay(map_id, g_nav_ctx.nav_path.end_marker.base.overlay_id);
    }
    
    // 清除当前位置标记
    if (g_nav_ctx.nav_path.current_position.base.overlay_id != 0) {
        mal_map_remove_overlay(map_id, g_nav_ctx.nav_path.current_position.base.overlay_id);
    }
    
    // 清除已行驶路径
    if (g_nav_ctx.nav_path.traveled_path.points) {
        mal_map_remove_overlay(map_id, g_nav_ctx.nav_path.traveled_path.base.overlay_id);
        awk_mem_free_adapter(g_nav_ctx.nav_path.traveled_path.points);
    }
    
    memset(&g_nav_ctx.nav_path, 0, sizeof(mal_map_navigation_path_t));
    
    return MAL_API_SUCCESS;
}

/**
 * @brief 获取转向提示信息
 * @param map_id 地图ID
 * @param guidance 输出参数，转向提示信息
 * @return 成功返回0，失败返回错误码
 */
static int32_t mal_map_get_turn_guidance(uint32_t map_id, mal_map_turn_guidance_t* guidance)
{
    if (!guidance) {
        return MAL_API_NULL_PARAM;
    }
    
    // 调用AWK层获取转向提示
    awk_turn_guidance_t awk_guidance;
    int32_t ret = awk_map_get_turn_guidance(map_id, &awk_guidance);
    if (ret == MAL_API_SUCCESS) {
        guidance->distance_to_next = awk_guidance.distance_to_next;
        guidance->turn_type = awk_guidance.turn_type;
        strncpy(guidance->turn_instruction, awk_guidance.turn_instruction, 
                sizeof(guidance->turn_instruction) - 1);
        guidance->turn_instruction[sizeof(guidance->turn_instruction) - 1] = '\0';
    }
    
    return ret;
}