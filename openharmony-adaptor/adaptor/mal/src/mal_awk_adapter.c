// mal&awk桥接适配层，　正向接口

#include <awk_defines.h>
#include <awk_map.h>
#include <awk.h>
#include <string.h>

#include "awk_system_adapter.h"
#include "awk_mal_render_adapter.h"
#include "mal_map_api.h"
#include "mal_awk_convert.h" 

#include "mal_common_defines.h"


int32_t mal_map_init(mal_context_t mal_context)
{
	int32_t ret;
	awk_context_t context;
	memset(&context, 0, sizeof(awk_context_t)); // 务必先memset
	context.device_id = "123";
	context.key = "da4332849a96e764f0c66b2a11aff836";
	context.root_dir = "CONFIG_APP_FAT_DISK"; // SDK内部文件夹根路径
	context.offline_map_dir = "CONFIG_APP_FAT_DISK/map";
	context.tile_disk_cache_max_size = 0;	//!< tile磁盘缓存最大空间，单位: MB
	context.tile_mem_cache_max_size = 1536; //!< tile内存缓存最大空间，单位：KB
	context.tile_style = AWK_MAP_TILE_STYLE_STANDARD_GRID;
	context.tile_load_mode = AWK_MAP_TILE_LOAD_OFFLINE;
	context.tile_pixel_mode = (awk_pixel_mode_t)mal_context.tile_pixel_mode;   // 对齐一致可以强转
	context.tile_clip_load = false;
	// 背景暂采用默认，不自己定制
	context.tile_background_custom_draw = false;
	context.fast_memory_adapter.mem_malloc = awk_fast_mem_malloc_adapter,
	context.fast_memory_adapter.mem_free = awk_fast_mem_free_adapter,
	// 内存相关适配
	context.memory_adapter.mem_malloc = awk_mem_malloc_adapter;
	context.memory_adapter.mem_free = awk_mem_free_adapter;
	context.memory_adapter.mem_calloc = awk_mem_calloc_adapter;
	context.memory_adapter.mem_realloc = awk_mem_realloc_adapter;
	// 文件相关适配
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
	// 网络相关适配
	context.network_adapter.send = awk_aos_network_adapter_send_adapter;
	context.network_adapter.cancel = awk_aos_network_adapter_cancel_adapter;

	// 渲染绘制相关适配
	//  将mal层的render适配对接到awk
	awk_render_adapter_init(mal_context.render_adapter, mal_context.map_render_callback);
	context.render_adapter.begin_drawing = awk_render_begin_drawing_adapter;
	context.render_adapter.commit_drawing = awk_render_commit_drawing_adapter;
	context.render_adapter.draw_point = awk_render_point_adapter;
	context.render_adapter.draw_polyline = awk_render_polyline_adapter;
	context.render_adapter.draw_polygon = awk_render_polygon_adapter;
	context.render_adapter.draw_bitmap = awk_render_bitmap_adapter;
	context.render_adapter.draw_color = awk_render_color_adapter;
	context.render_adapter.draw_text = awk_render_draw_text_adapter;
	context.render_adapter.measure_text = awk_render_measure_text_adapter;
	// 渲染生命周期回调

	// 线程相关适配
	context.thread_adapter.get_thread_id = awk_get_thread_id_adapter;
	// 其他系统相关适配
	context.system_adapter.get_system_time = awk_get_system_time_adapter;
	context.system_adapter.log_printf = awk_printf_adapter;
	ret = awk_init(&context);
	return ret;
}

int32_t mal_map_uninit(void)
{
	awk_render_adapter_deinit();
	return awk_uninit();
}

// 直接将多个接口归一以参数传递，避免UIKit分散调用
int32_t mal_map_create_view(mal_map_view_create_param_t param)
{
	int32_t map_id;
	map_id = awk_map_create_view(mal_to_awk_map_view_param_t(param.view_param)); // 创建地图，返回地图id
	if (map_id < 0)
	{
		return map_id;
	}
	// 设置视口和层级
	awk_map_set_center(map_id, mal_to_awk_map_coord2d_t(param.map_center));
	awk_map_set_level(map_id, param.zoom);

	awk_map_render_callback_t render_callback;
	// 回调需要适配转换结构数据，统一到mal层, 待确认这部分是随context初始传入，还是走param传入合适。C没法动态代理只能适配写死
	render_callback.on_point_begin_draw = awk_map_on_point_begin_draw_callback;
	render_callback.on_point_end_draw = awk_map_on_point_end_draw_callback;
	render_callback.on_line_begin_draw = awk_map_on_line_begin_draw_callback,
	render_callback.on_line_end_draw = awk_map_on_line_end_draw_callback,
	render_callback.on_polygon_begin_draw = awk_map_on_polygon_begin_draw_callback,
	render_callback.on_polygon_end_draw = awk_map_on_polygon_end_draw_callback,
	render_callback.on_poi_begin_draw = awk_map_on_poi_begin_draw_callback,
	render_callback.on_poi_end_draw = awk_map_on_poi_end_draw_callback,
	render_callback.on_tile_begin_draw = awk_map_on_tile_begin_draw_callback;
	render_callback.on_tile_end_draw = awk_map_on_tile_end_draw_callback;
	// 在线地图加载接口暂时先未适配，待有需要增加
	// 设置渲染事件回调
	awk_map_set_render_callback(render_callback);
	return map_id;
}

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
		 //  新增：轨迹导航类型
        case AWK_MAP_OVERLAY_TYPE_TRACK_NAVI: {
            mal_map_base_overlay_t* mal_overlay = (mal_map_base_overlay_t*)awk_mem_malloc_adapter(sizeof(mal_map_track_navi_overlay_t));
            awk_to_mal_map_track_navi_overlay_t(( awk_map_track_navi_overlay_t*)src, (mal_map_track_navi_overlay_t*)mal_overlay);
			return mal_overlay;
            break;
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
    awk_mem_free_adapter(overlays);
    return 0; // 0 表示成功

}
//添加的部分

void mal_to_awk_map_base_overlay_t(const mal_map_base_overlay_t* src, awk_map_base_overlay_t* dst)
{
    if (!src || !dst) return;

    // 清零目标
    memset(dst, 0, sizeof(*dst));

    // 正确字段逐项复制（注意：geometry_type 需转换）
    dst->group_id   = src->group_id;
    dst->map_id     = src->map_id;
    dst->priority   = src->priority;      // 绘制优先级
    dst->visible   = src->visible;
    dst->is_focus  = src->is_focus;
    dst->min_level = src->min_level;
    dst->max_level = src->max_level;
    dst->guid       = src->guid;

    // 枚举类型转换
    switch (src->geometry_type) {
        case MAL_MAP_OVERLAY_TYPE_POINT:
            dst->geometry_type = AWK_MAP_OVERLAY_TYPE_POINT;
            break;
        case MAL_MAP_OVERLAY_TYPE_LINE:
            dst->geometry_type = AWK_MAP_OVERLAY_TYPE_LINE;
            break;
        case MAL_MAP_OVERLAY_TYPE_POLYGON:
            dst->geometry_type = AWK_MAP_OVERLAY_TYPE_POLYGON;
            break;
        case MAL_MAP_OVERLAY_TYPE_TRACK_NAVI:
            dst->geometry_type = AWK_MAP_OVERLAY_TYPE_TRACK_NAVI;
            break;
        default:
            dst->geometry_type = AWK_MAP_OVERLAY_TYPE_UNKNOWN;
            return;
    }

    // 根据具体类型调用子类转换（如 point/line/polygon/navi）
    switch (src->geometry_type) {
        case MAL_MAP_OVERLAY_TYPE_POINT: {
            const mal_map_point_overlay_t* p = (const mal_map_point_overlay_t*)src;
            awk_map_point_overlay_t* ap = (awk_map_point_overlay_t*)dst;
            mal_to_awk_map_point_overlay_t(p, ap);
            break;
        }
        case MAL_MAP_OVERLAY_TYPE_LINE: {
            const mal_map_polyline_overlay_t* l = (const mal_map_polyline_overlay_t*)src;
            awk_map_polyline_overlay_t* al = (awk_map_polyline_overlay_t*)dst;
            mal_to_awk_map_polyline_overlay_t(l, al);
            break;
        }
        case MAL_MAP_OVERLAY_TYPE_POLYGON: {
            const mal_map_polygon_overlay_t* pg = (const mal_map_polygon_overlay_t*)src;
            awk_map_polygon_overlay_t* apg = (awk_map_polygon_overlay_t*)dst;
            mal_to_awk_map_polygon_overlay_t(pg, apg);
            break;
        }
        case MAL_MAP_OVERLAY_TYPE_TRACK_NAVI: {
            const mal_map_track_navi_overlay_t* navi = (const mal_map_track_navi_overlay_t*)src;
            awk_map_track_navi_overlay_t* anavi = (awk_map_track_navi_overlay_t*)dst;
            mal_to_awk_map_track_navi_overlay_t(navi, anavi);
            break;
        }
        default:
            break;
    }
}
