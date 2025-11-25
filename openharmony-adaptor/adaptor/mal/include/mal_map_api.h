#ifndef MAL_MAP_ADAPTER_H
#define MAL_MAP_ADAPTER_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/************************** 前置声明 **************************/
typedef struct mal_context mal_context_t;
typedef struct mal_map_view_create_param mal_map_view_create_param_t;
typedef struct mal_map_view_param mal_map_view_param_t;
typedef struct mal_map_coord2d mal_map_coord2d_t;
typedef struct mal_map_texture_data mal_map_texture_data_t;
typedef struct mal_map_point_overlay mal_map_point_overlay_t;
typedef struct mal_map_polyline_overlay mal_map_polyline_overlay_t;
typedef struct mal_map_polygon_overlay mal_map_polygon_overlay_t;
typedef struct mal_map_base_overlay mal_map_base_overlay_t;
typedef struct mal_map_view_port mal_map_view_port_t;
typedef struct mal_map_render_callback mal_map_render_callback_t;
typedef struct mal_map_posture mal_map_posture_t;
typedef struct mal_map_navigation_path mal_map_navigation_path_t;
typedef struct mal_map_navigation_config mal_map_navigation_config_t;
typedef struct mal_map_turn_guidance mal_map_turn_guidance_t;

/************************** 错误码定义 **************************/
#define MAL_API_SUCCESS              0   //!< 成功
#define MAL_API_NULL_PARAM          -1   //!< 空指针参数
#define MAL_API_INVALID_PARAM       -2   //!< 无效参数
#define MAL_API_CONVERT_FAILED      -3   //!< 数据转换失败
#define MAL_API_UNSUPPORTED_TYPE   -101  //!< 不支持的类型
#define MAL_API_INIT_FAILED        -102  //!< 初始化失败
#define MAL_API_WARN_CONVERT_BACK_FAILED 1  //!< 反向转换警告（操作成功但反向转换失败）

/************************** 基础数据结构定义 **************************/

/**
 * @brief 覆盖物类型枚举
 */
typedef enum {
    MAL_MAP_OVERLAY_TYPE_POINT,    //!< 点覆盖物
    MAL_MAP_OVERLAY_TYPE_LINE,     //!< 线覆盖物
    MAL_MAP_OVERLAY_TYPE_POLYGON   //!< 面覆盖物
} mal_map_overlay_type_t;

/**
 * @brief 基础覆盖物结构体
 */
struct mal_map_base_overlay {
    uint32_t overlay_id;                   //!< 覆盖物ID（由底层分配）
    mal_map_overlay_type_t geometry_type;  //!< 覆盖物类型
};

/**
 * @brief 经纬度坐标结构体
 */
struct mal_map_coord2d {
    double lon;  //!< 经度
    double lat;  //!< 纬度
};

/**
 * @brief 视口参数结构体
 */
struct mal_map_view_port {
    int32_t x;      //!< 左上角X坐标
    int32_t y;      //!< 左上角Y坐标
    int32_t width;  //!< 宽度
    int32_t height; //!< 高度
};

/**
 * @brief 地图视图参数结构体
 */
struct mal_map_view_param {
    mal_map_view_port_t port;           //!< 视口宽高
};

/**
 * @brief 地图视图创建参数结构体
 */
struct mal_map_view_create_param {
    mal_map_view_param_t view_param;    //!< 视图基础参数
    mal_map_coord2d_t map_center;       //!< 初始中心点
    float zoom;                         //!< 初始缩放级别
};

/**
 * @brief 地图姿态结构体
 */
struct mal_map_posture {
    mal_map_coord2d_t center;  //!< 中心点坐标
    float zoom_level;          //!< 缩放级别
    float roll_angle;          //!< 旋转角（度）
    float pitch_angle;         //!< 俯仰角（度）
};

};
/**
 * @brief 纹理数据结构体
 */
struct mal_map_texture_data {
    int32_t width;       //!< 宽度
    int32_t height;      //!< 高度
    uint8_t *data;       //!< 纹理数据（RGB/RGBA格式）
    int32_t format;      //!< 纹理格式（如RGB888、RGBA8888）
};

/**
 * @brief 点覆盖物结构体
 */
struct mal_map_point_overlay {
    mal_map_base_overlay_t base;  //!< 基础成员（必须作为第一个成员）
    mal_map_coord2d_t coord;      //!< 点坐标
    float size;                   //!< 点大小
    uint32_t color;               //!< 点颜色（ARGB）
    uint32_t texture_id;          //!< 纹理ID（可选）
};

/**
 * @brief 线覆盖物结构体
 */
struct mal_map_polyline_overlay {
    mal_map_base_overlay_t base;  //!< 基础成员（必须作为第一个成员）
    mal_map_coord2d_t *points;    //!< 线顶点数组（动态分配）
    int32_t point_count;          //!< 顶点数量
    float width;                  //!< 线宽
    uint32_t color;               //!< 线颜色（ARGB）
    bool is_geodesic;             //!< 是否为大地线
};

/**
 * @brief 面覆盖物结构体
 */
struct mal_map_polygon_overlay {
    mal_map_base_overlay_t base;  //!< 基础成员（必须作为第一个成员）
    mal_map_coord2d_t *points;    //!< 面顶点数组（动态分配）
    int32_t point_count;          //!< 顶点数量
    uint32_t fill_color;          //!< 填充颜色（ARGB）
    uint32_t stroke_color;        //!< 边框颜色（ARGB）
    float stroke_width;           //!< 边框宽度
};

/************************** 循迹导航相关数据结构 **************************/

/**
 * @brief 转向提示信息结构体
 */
struct mal_map_turn_guidance {
    int distance_to_next;                   //!< 距离下一个转向点距离（米）
    char turn_instruction[64];              //!< 转向指令文字
    int turn_type;                          //!< 转向类型：0-直行,1-左转,2-右转,3-掉头等
};

/**
 * @brief 导航配置参数结构体
 */
struct mal_map_navigation_config {
    float path_width;                       //!< 路径线宽
    uint32_t path_color;                    //!< 路径颜色
    uint32_t traveled_color;                //!< 已行驶路径颜色
    float position_marker_size;             //!< 位置标记大小
    bool show_turn_guidance;                //!< 是否显示转向提示
    int vibration_intensity;                //!< 振动强度
    bool auto_reroute;                      //!< 是否自动重新路径规划
};

/**
 * @brief 循迹导航路径结构体
 */
struct mal_map_navigation_path {
    mal_map_polyline_overlay_t base_path;     //!< 基础路径线
    mal_map_point_overlay_t start_marker;     //!< 起点标记
    mal_map_point_overlay_t end_marker;       //!< 终点标记
    mal_map_point_overlay_t current_position; //!< 当前位置标记
    mal_map_polyline_overlay_t traveled_path; //!< 已行驶路径
    bool is_navigating;                       //!< 是否正在导航
    float total_distance;                     //!< 总距离（米）
    float traveled_distance;                  //!< 已行驶距离
};

/**
 * @brief 地图渲染回调函数结构体
 */
struct mal_map_render_callback {
    void (*on_point_begin_draw)(uint32_t map_id);
    void (*on_point_end_draw)(uint32_t map_id);
    void (*on_line_begin_draw)(uint32_t map_id);
    void (*on_line_end_draw)(uint32_t map_id);
    void (*on_polygon_begin_draw)(uint32_t map_id);
    void (*on_polygon_end_draw)(uint32_t map_id);
    void (*on_poi_begin_draw)(uint32_t map_id);
    void (*on_poi_end_draw)(uint32_t map_id);
    void (*on_tile_begin_draw)(uint32_t map_id);
    void (*on_tile_end_draw)(uint32_t map_id);
};

/**
 * @brief 地图上下文结构体
 */
struct mal_context {
    int32_t tile_pixel_mode;           //!< 瓦片像素模式
    //void *render_adapter;              //!< 渲染适配器
    //void *map_render_callback;         //!< 地图渲染回调
    mal_render_adapter_t *render_adapter;              //!< 渲染适配器
    mal_map_render_callback_t *map_render_callback;    //!< 地图渲染回调
    const char *device_id;             //!< 设备ID（可选）
    const char *key;                   //!< 授权密钥（可选）
};

/************************** 地图基础功能接口 **************************/

/**
 * @brief 初始化地图上下文
 * @param mal_context mal层上下文
 * @return 成功返回0，失败返回错误码（见MAL_API_XXX定义）
 * @note 必须在所有地图操作前调用，需通过mal_map_uninit释放资源
 */
int32_t mal_map_init(mal_context_t mal_context);

/**
 * @brief 反初始化地图
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_uninit(void);

/**
 * @brief 创建地图视图
 * @param param 创建参数
 * @return 成功返回map_id（正数），失败返回负数错误码
 * @note 返回的map_id需通过mal_map_destroy_view释放
 */
int32_t mal_map_create_view(mal_map_view_create_param_t param);

/**
 * @brief 销毁地图视图
 * @param map_id 地图ID
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_destroy_view(uint32_t map_id);

/**
 * @brief 执行地图渲染
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_do_render(void);

/**
 * @brief 暂停地图渲染
 * @param map_id 地图ID
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_pause_render(uint32_t map_id);

/**
 * @brief 恢复地图渲染
 * @param map_id 地图ID
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_resume_render(uint32_t map_id);

/************************** 纹理管理接口 **************************/

/**
 * @brief 添加纹理
 * @param texture_data 纹理数据
 * @return 成功返回texture_id（正数），失败返回负数错误码
 * @note 返回的texture_id需通过mal_map_remove_texture释放
 */
int32_t mal_map_add_texture(const mal_map_texture_data_t *texture_data);

/**
 * @brief 更新纹理
 * @param texture_id 纹理ID
 * @param texture_data 新纹理数据
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_update_texture(uint32_t texture_id, const mal_map_texture_data_t *texture_data);

/**
 * @brief 移除纹理
 * @param texture_id 纹理ID
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_remove_texture(uint32_t texture_id);

/************************** 覆盖物管理接口 **************************/

/**
 * @brief 初始化点覆盖物
 * @param point_overlay 点覆盖物（输入输出参数，初始化后会填充overlay_id）
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_init_point_overlay(mal_map_point_overlay_t *point_overlay);

/**
 * @brief 初始化线覆盖物
 * @param line_overlay 线覆盖物（输入输出参数，初始化后会填充overlay_id）
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_init_line_overlay(mal_map_polyline_overlay_t *line_overlay);

/**
 * @brief 初始化面覆盖物
 * @param polygon_overlay 面覆盖物（输入输出参数，初始化后会填充overlay_id）
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_init_polygon_overlay(mal_map_polygon_overlay_t *polygon_overlay);

/**
 * @brief 添加覆盖物到地图
 * @param map_id 地图ID
 * @param overlay 覆盖物（需先通过init函数初始化）
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_add_overlay(uint32_t map_id, mal_map_base_overlay_t *overlay);

/**
 * @brief 更新地图上的覆盖物
 * @param map_id 地图ID
 * @param overlay 覆盖物（需已添加到地图）
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_update_overlay(uint32_t map_id, mal_map_base_overlay_t *overlay);

/**
 * @brief 从地图移除覆盖物
 * @param map_id 地图ID
 * @param overlay_id 覆盖物ID
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_remove_overlay(uint32_t map_id, uint32_t overlay_id);

/**
 * @brief 查找地图上的覆盖物
 * @param map_id 地图ID
 * @param overlay_id 覆盖物ID
 * @return 成功返回覆盖物指针（需通过mal_map_release_overlay释放），失败返回NULL
 */
const mal_map_base_overlay_t *mal_map_find_overlay(uint32_t map_id, uint32_t overlay_id);

/**
 * @brief 获取地图上覆盖物数量
 * @param map_id 地图ID
 * @return 覆盖物数量（>=0）
 */
uint32_t mal_map_get_overlay_count(uint32_t map_id);

/**
 * @brief 获取指定索引的覆盖物
 * @param map_id 地图ID
 * @param index 索引（0 <= index < 覆盖物数量）
 * @return 成功返回覆盖物指针（需通过mal_map_release_overlay释放），失败返回NULL
 */
const mal_map_base_overlay_t *mal_map_get_overlay(uint32_t map_id, uint32_t index);

/**
 * @brief 释放单个覆盖物内存
 * @param overlay 覆盖物指针（由find/get接口返回）
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_release_overlay(mal_map_base_overlay_t *overlay);

/************************** 地图视图控制接口 **************************/

/**
 * @brief 设置地图视口
 * @param map_id 地图ID
 * @param view_port 视口参数
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_set_view_port(uint32_t map_id, mal_map_view_port_t view_port);

/**
 * @brief 设置渲染回调
 * @param callback 回调函数结构体
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_set_render_callback(mal_map_render_callback_t callback);

/**
 * @brief 设置地图中心坐标
 * @param map_id 地图ID
 * @param coord2d 中心点经纬度
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_set_center(uint32_t map_id, mal_map_coord2d_t coord2d);

/**
 * @brief 设置地图缩放级别
 * @param map_id 地图ID
 * @param level 缩放级别（>=0）
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_set_level(uint32_t map_id, float level);

/**
 * @brief 设置地图旋转角
 * @param map_id 地图ID
 * @param roll_angle 旋转角（度）
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_set_roll_angle(uint32_t map_id, float roll_angle);

/**
 * @brief 获取地图姿态
 * @param map_id 地图ID
 * @param posture 输出参数，用于存储地图姿态
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_get_posture(uint32_t map_id, mal_map_posture_t *posture);

/************************** 坐标转换接口 **************************/

/**
 * @brief 经纬度转屏幕坐标
 * @param map_id 地图ID
 * @param lonlat 经纬度坐标
 * @param x 输出参数，屏幕X坐标
 * @param y 输出参数，屏幕Y坐标
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_lonlat_to_xy(uint32_t map_id, mal_map_coord2d_t lonlat, int32_t *x, int32_t *y);

/**
 * @brief 屏幕坐标转经纬度
 * @param map_id 地图ID
 * @param x 屏幕X坐标
 * @param y 屏幕Y坐标
 * @param lonlat 输出参数，经纬度坐标
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_xy_to_lonlat(uint32_t map_id, int32_t x, int32_t y, mal_map_coord2d_t *lonlat);

/************************** 触摸事件处理接口 **************************/

/**
 * @brief 处理触摸开始事件
 * @param map_id 地图ID
 * @param x 触摸点X坐标
 * @param y 触摸点Y坐标
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_touch_begin(uint32_t map_id, int32_t x, int32_t y);

/**
 * @brief 处理触摸更新事件
 * @param map_id 地图ID
 * @param x 触摸点X坐标
 * @param y 触摸点Y坐标
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_touch_update(uint32_t map_id, int32_t x, int32_t y);

/**
 * @brief 处理触摸结束事件
 * @param map_id 地图ID
 * @param x 触摸点X坐标
 * @param y 触摸点Y坐标
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_touch_end(uint32_t map_id, int32_t x, int32_t y);

/************************** 点击查询接口 **************************/

/**
 * @brief 获取点击位置的点覆盖物列表
 * @param map_id 地图ID
 * @param x 点击X坐标
 * @param y 点击Y坐标
 * @param overlay_count 输出参数，覆盖物数量
 * @return 成功返回点覆盖物列表（需通过mal_map_release_overlays释放），失败返回NULL
 */
mal_map_point_overlay_t **mal_map_click_points(uint32_t map_id, int32_t x, int32_t y, int32_t *overlay_count);

/**
 * @brief 释放覆盖物列表内存
 * @param overlays 覆盖物列表（由click_points接口返回）
 * @param overlay_count 覆盖物数量
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_release_overlays(mal_map_base_overlay_t **overlays, int32_t overlay_count);

/************************** 循迹导航功能接口 **************************/

/**
 * @brief 初始化循迹导航
 * @param map_id 地图ID
 * @param config 导航配置
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_navigation_init(uint32_t map_id, const mal_map_navigation_config_t* config);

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
                                  const char* end_name);

/**
 * @brief 开始循迹导航
 * @param map_id 地图ID
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_start_navigation(uint32_t map_id);

/**
 * @brief 暂停导航
 * @param map_id 地图ID
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_pause_navigation(uint32_t map_id);

/**
 * @brief 恢复导航
 * @param map_id 地图ID
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_resume_navigation(uint32_t map_id);

/**
 * @brief 停止导航
 * @param map_id 地图ID
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_stop_navigation(uint32_t map_id);

/**
 * @brief 更新当前位置（导航核心）
 * @param map_id 地图ID
 * @param current_pos 当前位置坐标
 * @param accuracy 定位精度（米）
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_update_navigation_position(uint32_t map_id, 
                                          const mal_map_coord2d_t* current_pos,
                                          float accuracy);

/**
 * @brief 设置导航视角模式
 * @param map_id 地图ID
 * @param heading 车头方向（度，0-360）
 * @param mode 视角模式（0-车头向上，1-北向上，2-概览模式）
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_set_navigation_view(uint32_t map_id, float heading, int mode);

/**
 * @brief 自动缩放地图以显示完整路径
 * @param map_id 地图ID
 * @param padding 边距（像素），建议值30-100
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_zoom_to_path(uint32_t map_id, int padding);

/**
 * @brief 触发触觉反馈（振动）
 * @param map_id 地图ID
 * @param pattern 振动模式：
 *                - 0: 转向提示（短振动）
 *                - 1: 偏航警告（长振动）
 *                - 2: 到达提醒（连续短振动）
 *                - 3: 通用提示（单次振动）
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_trigger_haptic_feedback(uint32_t map_id, int pattern);

/**
 * @brief 检查当前位置是否偏离导航路径
 * @param map_id 地图ID
 * @param current_pos 当前位置坐标
 * @param max_deviation 最大允许偏离距离（米）
 * @return 返回实际偏离距离（米），如果<=max_deviation表示在允许范围内，
 *         如果>max_deviation表示已偏离，返回-1表示计算失败
 */
float mal_map_check_path_deviation(uint32_t map_id, const mal_map_coord2d_t* current_pos, float max_deviation);

/**
 * @brief 重新计算路径规划（偏航时调用）
 * @param map_id 地图ID
 * @param current_pos 当前位置坐标
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_recalculate_path(uint32_t map_id, const mal_map_coord2d_t* current_pos);

/**
 * @brief 获取转向提示信息
 * @param map_id 地图ID
 * @param guidance 输出参数，转向提示信息
 * @return 成功返回0，失败返回错误码
 */
int32_t mal_map_get_turn_guidance(uint32_t map_id, mal_map_turn_guidance_t* guidance);

#ifdef __cplusplus
}
#endif

#endif // MAL_MAP_ADAPTER_H