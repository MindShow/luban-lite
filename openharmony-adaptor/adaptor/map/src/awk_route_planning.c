#include <awk.h>
#include <awk_map.h>
#include <stdarg.h>
#include <stddef.h>
#include <unistd.h>
#include <aic_common.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <limits.h>
#include <ctype.h>
#include <float.h>
#include <dfs_file.h>
#include <dfs_private.h>
#include "awk_test_defines.h"

#include "../../../packages/third-party/cJSON-1.7.16/cJSON.h"
#include "../../../packages/third-party/sqlite/sqlite3.h"

static char *strdup(const char *s)
{
    if (s == NULL) {
        return NULL;
    }

    size_t len = strlen(s);

    char *new_str = (char *)malloc(len + 1);
    if (new_str == NULL) {  // 内存分配失败
        perror("malloc failed");  // 打印错误原因
        return NULL;
    }
    strcpy(new_str, s);

    return new_str;
}
static float orientation_to_angle(const char* orient)
{
    if (!orient) return 0.0f;
    if (strcmp(orient, "北") == 0) return 0.0f;
    if (strcmp(orient, "东北") == 0) return 45.0f;
    if (strcmp(orient, "东") == 0) return 90.0f;
    if (strcmp(orient, "东南") == 0) return 135.0f;
    if (strcmp(orient, "南") == 0) return 180.0f;
    if (strcmp(orient, "西南") == 0) return 225.0f;
    if (strcmp(orient, "西") == 0) return 270.0f;
    if (strcmp(orient, "西北") == 0) return 315.0f;
    return 0.0f; // 默认直行
}
static int decode_polyline(const char* polyline_str, awk_map_coord2d_t* out_points, int max_points)
{
    if (!polyline_str || !out_points) return 0;
    int count = 0;
    char* str_copy = strdup(polyline_str);
    if (!str_copy) return 0;

    char* token = strtok(str_copy, ";");
    while (token && count < max_points) {
        double lng, lat;
        if (sscanf(token, "%lf,%lf", &lng, &lat) == 2) {
            out_points[count].lon = lng;
            out_points[count].lat = lat;
            count++;
        }
        token = strtok(NULL, ";");
    }

    free(str_copy);
    return count;
}

//通过sqlite3数据库保存数据到本地
// 全局数据库句柄
sqlite3 *db = NULL;
// 初始化数据库与表
static int init_database(const char *save_path)
{
    int rc;
    char *err_msg = RT_NULL;

    DB_LOG("INFO", "准备打开数据库: %s", save_path);

    // 打开数据库
    rc = sqlite3_open(save_path, &db);
    if (rc != SQLITE_OK)
    {
        DB_LOG("ERROR", "无法打开数据库: %s", sqlite3_errmsg(db));
        sqlite3_close(db);
        db = RT_NULL;
        return -RT_ERROR;
    }
    DB_LOG("INFO", "成功打开数据库");
    const char *create_sql = 
        "BEGIN TRANSACTION;"
        "CREATE TABLE IF NOT EXISTS tracks ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "name TEXT NOT NULL,"
            "desc TEXT,"
            "point_count INTEGER,"
            "via_count INTEGER,"
            "turn_count INTEGER"
        ");"
        "CREATE TABLE IF NOT EXISTS track_points ("
            "track_id INTEGER,"
            "point_index INTEGER,"
            "lon REAL,"
            "lat REAL,"
            "FOREIGN KEY (track_id) REFERENCES tracks(id) ON DELETE CASCADE"
        ");"
        "CREATE TABLE IF NOT EXISTS via_points ("
            "track_id INTEGER,"
            "via_index INTEGER,"
            "FOREIGN KEY (track_id) REFERENCES tracks(id) ON DELETE CASCADE"
        ");"
        "CREATE TABLE IF NOT EXISTS turn_points ("
            "track_id INTEGER,"
            "turn_index INTEGER,"
            "bear REAL,"
            "turn_message TEXT,"
            "turn_location_message TEXT,"
            "FOREIGN KEY (track_id) REFERENCES tracks(id) ON DELETE CASCADE"
        ");"
        "COMMIT TRANSACTION;";
    // 启用SQLite外键约束（RT-Thread默认关闭）
    rc = sqlite3_exec(db, "PRAGMA foreign_keys = ON;", RT_NULL, RT_NULL, &err_msg);
    if (rc != SQLITE_OK)
    {
        DB_LOG("WARNING", "启用外键约束失败: %s（非致命错误，继续执行）", err_msg);
        sqlite3_free(err_msg);
        err_msg = RT_NULL;
    }
    else
    {
        DB_LOG("INFO", "外键约束已启用");
    }

    // 设置SQLite线程模式（适配RT-Thread线程环境）
    rc = sqlite3_exec(db, "PRAGMA thread_mode = MULTITHREAD;", RT_NULL, RT_NULL, &err_msg);
    if (rc != SQLITE_OK)
    {
        DB_LOG("WARNING", "设置线程模式失败: %s", err_msg);
        sqlite3_free(err_msg);
        err_msg = RT_NULL;
    }

    // 批量执行表创建SQL
    rc = sqlite3_exec(db, create_sql, RT_NULL, RT_NULL, &err_msg);
    if (rc != SQLITE_OK)
    {
        DB_LOG("ERROR", "创建表失败: %s", err_msg);
        sqlite3_free(err_msg);
        sqlite3_close(db);
        db = RT_NULL;
        return -RT_ERROR;
    }

    // 优化SQLite配置
    sqlite3_exec(db, "PRAGMA cache_size = 1000;", RT_NULL, RT_NULL, RT_NULL);  // 减小缓存
    sqlite3_exec(db, "PRAGMA synchronous = NORMAL;", RT_NULL, RT_NULL, RT_NULL); // 平衡性能与安全性
    sqlite3_exec(db, "PRAGMA journal_mode = WAL;", RT_NULL, RT_NULL, RT_NULL);   // 启用WAL模式提升并发

    DB_LOG("INFO", "成功创建 route_planning.db 所有表");
    return RT_EOK;
}

// 插入一条轨迹数据
static int insert_track(awk_map_track_info_t *track)
{
    sqlite3_stmt *stmt;

    // 插入主表：tracks
    const char *sql_insert_track =
        "INSERT INTO tracks (name, desc, point_count, via_count, turn_count) "
        "VALUES (?, ?, ?, ?, ?);";

    int rc = sqlite3_prepare_v2(db, sql_insert_track, -1, &stmt, NULL);
    if (rc != SQLITE_OK)
    {
        fprintf(stderr, "准备插入轨迹失败: %s\n", sqlite3_errmsg(db));
        return -1;
    }

    sqlite3_bind_text(stmt, 1, track->name, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, track->desc, -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 3, (int)track->point_size);
    sqlite3_bind_int(stmt, 4, (int)track->via_point_index_size);
    sqlite3_bind_int(stmt, 5, (int)track->turn_point_size);

    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE)
    {
        fprintf(stderr, "插入轨迹失败: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return -1;
    }

    int track_id = (int)sqlite3_last_insert_rowid(db);
    sqlite3_finalize(stmt);

    // 插入轨迹点
    const char *sql_insert_point =
        "INSERT INTO track_points (track_id, point_index, lon, lat) VALUES (?, ?, ?, ?);";
    sqlite3_prepare_v2(db, sql_insert_point, -1, &stmt, NULL);

    for (size_t i = 0; i < track->point_size; ++i)
    {
        sqlite3_bind_int(stmt, 1, track_id);
        sqlite3_bind_int(stmt, 2, (int)i);
        sqlite3_bind_double(stmt, 3, track->points[i].lon);
        sqlite3_bind_double(stmt, 4, track->points[i].lat);
        sqlite3_step(stmt);
        sqlite3_reset(stmt);
    }
    sqlite3_finalize(stmt);
    stmt = NULL;
    // 插入途径点
    const char *sql_insert_via =
        "INSERT INTO via_points (track_id, via_index) VALUES (?, ?);";
    sqlite3_prepare_v2(db, sql_insert_via, -1, &stmt, NULL);
    printf("插入的途径轨迹点：%d\n",track->via_point_indexes[0]);
    for (size_t i = 0; i < track->via_point_index_size; ++i)
    {
        sqlite3_bind_int(stmt, 1, track_id);
        sqlite3_bind_int(stmt, 2, track->via_point_indexes[i]);
        sqlite3_step(stmt);
        sqlite3_reset(stmt);
    }
    sqlite3_finalize(stmt);
    stmt = NULL;
    // 插入转向点
    const char *sql_insert_turn =
        "INSERT INTO turn_points (track_id, turn_index, bear, turn_message, turn_location_message) "
        "VALUES (?, ?, ?, ?, ?);";
    sqlite3_prepare_v2(db, sql_insert_turn, -1, &stmt, NULL);

    for (size_t i = 0; i < track->turn_point_size; ++i)
    {
        sqlite3_bind_int(stmt, 1, track_id);
        sqlite3_bind_int(stmt, 2, track->turn_points[i].index);
        sqlite3_bind_double(stmt, 3, track->turn_points[i].bear);
        sqlite3_bind_text(stmt, 4, track->turn_points[i].turn_message, -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 5, track->turn_points[i].turn_location_message, -1, SQLITE_STATIC);
        sqlite3_step(stmt);
        sqlite3_reset(stmt);
    }
    sqlite3_finalize(stmt);
    stmt = NULL;
    printf("已插入轨迹信息\n");
    return track_id;
}
//只保留最新数据
static void keep_latest_tracks(int max_keep)
{
    if (max_keep <= 0)
    {
        DB_LOG("ERROR", "max_keep must be positive");
        return;
    }

    sqlite3_stmt *query_del_ids_stmt = RT_NULL;
    sqlite3_stmt *delete_sub_stmt = RT_NULL;
    sqlite3_stmt *delete_main_stmt = RT_NULL;
    int rc;

    // 使用RT-Thread兼容的事务开启方式
    rc = sqlite3_exec(db, "BEGIN TRANSACTION;", RT_NULL, RT_NULL, RT_NULL);
    if (rc != SQLITE_OK)
    {
        DB_LOG("ERROR", "BEGIN TRANSACTION failed: %s", sqlite3_errmsg(db));
        return;
    }

    // 查询需要删除的track_id（优化SQL语句兼容性）
    const char *sql_query_del_ids = 
        "SELECT id FROM tracks "
        "WHERE id NOT IN (SELECT id FROM tracks ORDER BY id DESC LIMIT ?);";
    rc = sqlite3_prepare_v2(db, sql_query_del_ids, -1, &query_del_ids_stmt, RT_NULL);
    if (rc != SQLITE_OK)
    {
        DB_LOG("ERROR", "Prepare query_del_ids failed: %s", sqlite3_errmsg(db));
        goto rollback;
    }
    sqlite3_bind_int(query_del_ids_stmt, 1, max_keep);

    // 循环读取需要删除的track_id
    while (sqlite3_step(query_del_ids_stmt) == SQLITE_ROW)
    {
        int track_id = sqlite3_column_int(query_del_ids_stmt, 0);
        DB_LOG("INFO", "Deleting track_id: %d", track_id);

        // 删除子表数据（优化数组定义，避免栈溢出）
        const char *tables[] = {"track_points", "via_points", "turn_points"};
        const size_t table_count = sizeof(tables) / sizeof(tables[0]);
        
        for (size_t i = 0; i < table_count; i++)
        {
            char delete_sql[128]; // 嵌入式环境减小缓冲区，避免栈浪费
            int snprintf_rc = rt_snprintf(delete_sql, sizeof(delete_sql),
                                         "DELETE FROM %s WHERE track_id = ?;", tables[i]);
            
            if (snprintf_rc < 0 || snprintf_rc >= (int)sizeof(delete_sql))
            {
                DB_LOG("ERROR", "snprintf overflow for table %s", tables[i]);
                goto rollback;
            }

            // 预编译删除子表SQL
            rc = sqlite3_prepare_v2(db, delete_sql, -1, &delete_sub_stmt, RT_NULL);
            if (rc != SQLITE_OK)
            {
                DB_LOG("ERROR", "Prepare delete_sub_stmt for %s failed: %s", tables[i], sqlite3_errmsg(db));
                goto rollback;
            }

            // 绑定参数并执行删除
            sqlite3_bind_int(delete_sub_stmt, 1, track_id);
            rc = sqlite3_step(delete_sub_stmt);
            if (rc != SQLITE_DONE)
            {
                DB_LOG("ERROR", "Delete %s failed (track_id=%d): %s", tables[i], track_id, sqlite3_errmsg(db));
                sqlite3_finalize(delete_sub_stmt);
                delete_sub_stmt = RT_NULL;
                goto rollback;
            }

            // 及时释放stmt资源，避免内存泄漏
            sqlite3_finalize(delete_sub_stmt);
            delete_sub_stmt = RT_NULL;
        }

        // 删除主表记录
        const char *sql_delete_main = "DELETE FROM tracks WHERE id = ?;";
        rc = sqlite3_prepare_v2(db, sql_delete_main, -1, &delete_main_stmt, RT_NULL);
        if (rc != SQLITE_OK)
        {
            DB_LOG("ERROR", "Prepare delete_main_stmt failed (track_id=%d): %s", track_id, sqlite3_errmsg(db));
            goto rollback;
        }

        sqlite3_bind_int(delete_main_stmt, 1, track_id);
        rc = sqlite3_step(delete_main_stmt);
        if (rc != SQLITE_DONE)
        {
            DB_LOG("ERROR", "Delete tracks failed (track_id=%d): %s", track_id, sqlite3_errmsg(db));
            sqlite3_finalize(delete_main_stmt);
            delete_main_stmt = RT_NULL;
            goto rollback;
        }

        sqlite3_finalize(delete_main_stmt);
        delete_main_stmt = RT_NULL;
    }

    // 提交事务
    rc = sqlite3_exec(db, "COMMIT;", RT_NULL, RT_NULL, RT_NULL);
    if (rc != SQLITE_OK)
    {
        DB_LOG("ERROR", "COMMIT failed: %s", sqlite3_errmsg(db));
        goto rollback;
    }

    DB_LOG("INFO", "Successfully kept latest %d tracks", max_keep);

cleanup:
    // 统一资源释放（RT-Thread环境需确保所有stmt都被释放）
    if (query_del_ids_stmt) sqlite3_finalize(query_del_ids_stmt);
    if (delete_sub_stmt) sqlite3_finalize(delete_sub_stmt);
    if (delete_main_stmt) sqlite3_finalize(delete_main_stmt);
    return;

rollback:
    sqlite3_exec(db, "ROLLBACK;", RT_NULL, RT_NULL, RT_NULL);
    DB_LOG("ERROR", "Rollback transaction due to error");
    goto cleanup;
}

/**
 * @brief 解析gpx
 *        步行轨迹：https://restapi.amap.com/v3/direction/walking?parameters
 *        骑行轨迹：https://restapi.amap.com/v4/direction/bicycling?parameters
 * @param gpx_data 数据内容     
 * @param length 长度
 * @return const awk_map_track_info_t
 */

awk_map_track_info_t* awk_map_track_parser_json(const char *gpx_data, size_t length)
{
    if (!gpx_data) return NULL;

    cJSON* root = cJSON_Parse(gpx_data);
    if (!root)
    {
        const char* err = cJSON_GetErrorPtr();
        if (err)
        {
            long offset = err - gpx_data;  // 计算偏移量
            printf("JSON parse error at offset %ld\n", offset);
            // 可选：打印上下文
            if (offset > 5) {
                printf("Context: ...%.*s...\n", 20, err - 5);
            }
        } 
        else
        {
            printf("Unknown JSON parse error\n");
        }
        return NULL;
    }
    // 分配结构体内存
    awk_map_track_info_t* info = (awk_map_track_info_t*)calloc(1, sizeof(awk_map_track_info_t));
    if (!info)
    {
        cJSON_Delete(root);
        return NULL;
    }
    // 检查状态码
    cJSON* errcode = cJSON_GetObjectItem(root, "errcode");
    if (errcode)
    {
        if (errcode->valueint != 0)
        {
            printf("API error: %s\n", cJSON_GetStringValue(cJSON_GetObjectItem(root, "errmsg")));
            cJSON_Delete(root);
            return NULL;
        }

        // 获取 paths 数组
        cJSON* data = cJSON_GetObjectItem(root, "data");
        cJSON* paths = cJSON_GetObjectItem(data, "paths");
        if (!paths || !cJSON_IsArray(paths) || cJSON_GetArraySize(paths) == 0)
        {
            cJSON_Delete(root);
            return NULL;
        }

        // 使用第一条路线
        cJSON* path = cJSON_GetArrayItem(paths, 0);
        // 设置 name 和 desc 
        info->name = strdup("骑行轨迹");
        info->desc = (char*)malloc(64);
        int minutes = 0;
        int secs = 0;
        cJSON* distance = cJSON_GetObjectItem(path, "distance"); // 米
        cJSON* dur = cJSON_GetObjectItem(path, "duration");
        if (cJSON_IsNumber(dur))
        {
            int seconds = (int)dur->valuedouble; // 或 valuedouble，但 duration 通常是整数
            minutes = seconds / 60;
            secs = seconds % 60;
        }
        snprintf(info->desc, 64, "距离: %.1lfkm, 预计耗时: %d分%d秒", distance ? distance->valueint / 1000.0 : 0.0, minutes, secs);
        info->desc[63] = '\0';
        //提取所有 points
        cJSON* steps = cJSON_GetObjectItem(path, "steps");
        if (!steps || !cJSON_IsArray(steps)) {
            goto cleanup;
        }
        // 先统计总点数
        int total_points = 0;
        for (int i = 0; i < cJSON_GetArraySize(steps); i++) {
            cJSON* step = cJSON_GetArrayItem(steps, i);
            cJSON* poly = cJSON_GetObjectItem(step, "polyline");
            if (poly && poly->valuestring) {
                // 粗略估算：按分号数量+1
                const char* p = poly->valuestring;
                int cnt = 1;
                while (*p) if (*(p++) == ';') cnt++;
                total_points += cnt;
            }
        }
        info->points = (awk_map_coord2d_t*)malloc(total_points * sizeof(awk_map_coord2d_t));
        info->point_size = 0;
        // 再次遍历，真正解码
        for (int i = 0; i < cJSON_GetArraySize(steps); i++)
        {
            cJSON* step = cJSON_GetArrayItem(steps, i);
            cJSON* poly = cJSON_GetObjectItem(step, "polyline");
            if (poly && poly->valuestring)
            {
                int decoded = decode_polyline(poly->valuestring, &info->points[info->point_size], total_points - info->point_size);
                info->point_size += decoded;
            }
        }
        // 构造转向点 turn_points
        int step_count = cJSON_GetArraySize(steps);
        info->turn_point_size = step_count;
        info->turn_points = (awk_map_track_turn_point_info_t*)calloc(step_count, sizeof(awk_map_track_turn_point_info_t));
        // 计算每个 step 的起始点在 points 中的索引
        int current_index = 0;
        for (int i = 0; i < step_count; i++)
        {
            cJSON* step = cJSON_GetArrayItem(steps, i);
            cJSON* instr = cJSON_GetObjectItem(step, "instruction");
            cJSON* orient = cJSON_GetObjectItem(step, "orientation");
            cJSON* road = cJSON_GetObjectItem(step, "road");

            awk_map_track_turn_point_info_t* tp = &info->turn_points[i];
            tp->index = current_index; // 当前 step 的第一个点
            tp->bear = orientation_to_angle(orient ? orient->valuestring : NULL);
            tp->turn_message = strdup(instr ? instr->valuestring : "继续前行");
            tp->turn_location_message = strdup(road ? road->valuestring : "");

            // 更新 current_index：加上当前 step 的点数
            cJSON* poly = cJSON_GetObjectItem(step, "polyline");
            if (poly && poly->valuestring)
            {
                const char* p = poly->valuestring;
                int cnt = 1;
                while (*p) if (*(p++) == ';') cnt++;
                current_index += cnt;
            }
            else
            {
                current_index++; // 至少一个点
            }
        }
        //途经点
        int via = total_points/2;
        info->via_point_indexes = (int32_t*)malloc(sizeof(int32_t));
        if (!info->via_point_indexes)
        {
            goto cleanup;
        }
        info->via_point_indexes[0] = via;
        info->via_point_index_size = 1;

        cJSON_Delete(root);
    }
    else if(!errcode)//步行轨迹
    {
        cJSON* status = cJSON_GetObjectItem(root, "status");
        if (!status || strcmp(status->valuestring, "1") != 0)
        {
            printf("API 状态异常: %s\n", cJSON_GetStringValue(cJSON_GetObjectItem(root, "info")));
            cJSON_Delete(root);
            return NULL;
        }
        cJSON* route = cJSON_GetObjectItem(root, "route");
        cJSON* paths = cJSON_GetObjectItem(route, "paths");
        //使用第一条路段
        cJSON* path = cJSON_GetArrayItem(paths, 0);
        cJSON* steps = cJSON_GetObjectItem(path, "steps");
        
        info->name = strdup("步行路线");
        int distance = cJSON_GetObjectItem(path, "distance") ? atoi(cJSON_GetObjectItem(path, "distance")->valuestring) : 0;
        info->desc = (char*)malloc(64);
        int minutes = 0, secs = 0;
        cJSON* dur = cJSON_GetObjectItem(path, "duration");
        if (cJSON_IsNumber(dur))
        {
            int seconds = (int)dur->valuedouble; 
            minutes = seconds / 60;
            secs = seconds % 60;
        }
        snprintf(info->desc, 64, "距离: %.1lfkm, 预计耗时: %d分%d秒", distance ? distance / 1000.0 : 0.0, minutes, secs);
        info->desc[63] = '\0';

        //提取所有轨迹点
        int total_points = 0;
        for (int i = 0; i < cJSON_GetArraySize(steps); i++)
        {
            cJSON* step = cJSON_GetArrayItem(steps, i);
            cJSON* poly = cJSON_GetObjectItem(step, "polyline");
            if (poly && poly->valuestring) {
                const char* p = poly->valuestring;
                int cnt = 1;
                while (*p) if (*(p++) == ';') cnt++;
                total_points += cnt;
            }
        }
        info->points = (awk_map_coord2d_t*)malloc(total_points * sizeof(awk_map_coord2d_t));
        info->point_size = 0;

        for (int i = 0; i < cJSON_GetArraySize(steps); i++) {
            cJSON* step = cJSON_GetArrayItem(steps, i);
            cJSON* poly = cJSON_GetObjectItem(step, "polyline");
            if (poly && poly->valuestring) {
                int decoded = decode_polyline(
                    poly->valuestring,
                    &info->points[info->point_size],
                    total_points - info->point_size
                );
                info->point_size += decoded;
            }
        }
        //构造转向点
        int step_count = cJSON_GetArraySize(steps);
        info->turn_point_size = step_count;
        info->turn_points = (awk_map_track_turn_point_info_t*)calloc(step_count, sizeof(awk_map_track_turn_point_info_t));

        int current_index = 0;
        for (int i = 0; i < step_count; i++)
        {
            cJSON* step = cJSON_GetArrayItem(steps, i);
            cJSON* instr = cJSON_GetObjectItem(step, "instruction");
            cJSON* orient = cJSON_GetObjectItem(step, "orientation");
            // road 可能是空数组 []，需特殊处理
            cJSON* road = cJSON_GetObjectItem(step, "road");
            char* road_name = "";
            if (road && cJSON_IsString(road))
            {
                road_name = road->valuestring;
            } 
            else if (road && cJSON_IsArray(road) && cJSON_GetArraySize(road) > 0) 
            {
                //不做处理road为空
            }

            awk_map_track_turn_point_info_t* tp = &info->turn_points[i];
            tp->index = current_index;
            tp->bear = orientation_to_angle(orient ? orient->valuestring : NULL);
            tp->turn_message = strdup(instr ? instr->valuestring : "继续前行");
            tp->turn_location_message = strdup(road_name);

            cJSON* poly = cJSON_GetObjectItem(step, "polyline");
            if (poly && poly->valuestring)
            {
                const char* p = poly->valuestring;
                int cnt = 1;
                while (*p) if (*(p++) == ';') cnt++;
                current_index += cnt;
            }
            else
            {
                current_index++;
            }
        }
        int via = total_points/2;
        info->via_point_indexes = (int32_t*)malloc(sizeof(int32_t));
        if (!info->via_point_indexes)
        {
            goto cleanup;
        }
        info->via_point_indexes[0] = via;
        info->via_point_index_size = 1;
        cJSON_Delete(root);
    }

    if(init_database(SAVE_TRACK_INFO_PATH) < 0)
    {
        return info;
    }
    if(insert_track(info) < 0)
    {
        printf("插入数据失败\n");
        return info;
    }
    keep_latest_tracks(MAX_KEEP_TRACK_INFO);
    printf("已使用sqlite3保存数据\n");
    sqlite3_close(db);
    db = NULL;

    return info;

cleanup:
    // 清理已分配内存
    if (info->name) free(info->name);
    if (info->desc) free(info->desc);
    if (info->points) free(info->points);
    if (info->turn_points)
    {
        for (size_t i = 0; i < info->turn_point_size; i++)
        {
            if (info->turn_points[i].turn_message) free(info->turn_points[i].turn_message);
            if (info->turn_points[i].turn_location_message) free(info->turn_points[i].turn_location_message);
        }
        free(info->turn_points);
    }
    free(info);
    cJSON_Delete(root);
    return NULL;
}

static int get_latest_track_id(sqlite3 *read_db, int *latest_id)
{
    if (!read_db)
    {
        DB_LOG("ERROR", "数据库未打开");
        return -RT_ERROR;
    }
    sqlite3_stmt *stmt = RT_NULL;
    int rc;
    const char *sql = "SELECT id FROM tracks ORDER BY id DESC LIMIT 1;";
    printf("准备预编译数据库\n");
    rc = sqlite3_prepare_v2(read_db, sql, -1, &stmt, RT_NULL);
    if (rc != SQLITE_OK)
    {
        DB_LOG("ERROR", "获取最新track_id失败: %s", sqlite3_errmsg(read_db));
        return -RT_ERROR;
    }
    printf("开始执行查询\n");
    rc = sqlite3_step(stmt);
    if (rc == SQLITE_ROW)
    {
        *latest_id = sqlite3_column_int(stmt, 0);
    } 
    else
    {
        DB_LOG("ERROR", "数据库中无轨迹数据");
        sqlite3_finalize(stmt);
        return -RT_ERROR;
    }
    printf("已获取最新track id: %d", *latest_id);
    sqlite3_finalize(stmt);
    stmt = NULL;

    DB_LOG("INFO", "获取最新track_id: %d", *latest_id);
    return RT_EOK;
}

int read_track_data(sqlite3 *read_db, awk_map_track_info_t *track)
{
    if (read_db == RT_NULL || track == RT_NULL) {
        DB_LOG("ERROR", "无效的输入参数");
        return -RT_ERROR;
    }
    
    // 获取最新的track_id
    int latest_id;
    int rc = get_latest_track_id(read_db, &latest_id);
    if (rc != RT_EOK)
    {
        return rc;
    }
    
    sqlite3_stmt *stmt = RT_NULL;
    // 读取主表 tracks
    const char* sql_track = "SELECT name, desc, point_count, via_count, turn_count FROM tracks WHERE id = ?;";
    rc = sqlite3_prepare_v2(read_db, sql_track, -1, &stmt, RT_NULL);
    if (rc != SQLITE_OK)
    {
        DB_LOG("ERROR", "准备查询主表失败: %s", sqlite3_errmsg(read_db));
        return -RT_ERROR;
    }
    
    sqlite3_bind_int(stmt, 1, latest_id);
    rc = sqlite3_step(stmt);
    if (rc == SQLITE_ROW)
    {
        // 注意：sqlite3_column_text返回的是临时指针，需拷贝数据
        track->name = rt_strdup((const char*)sqlite3_column_text(stmt, 0));
        track->desc = rt_strdup((const char*)sqlite3_column_text(stmt, 1));
        track->point_size = (size_t)sqlite3_column_int(stmt, 2);
        track->via_point_index_size = (size_t)sqlite3_column_int(stmt, 3);
        track->turn_point_size = (size_t)sqlite3_column_int(stmt, 4);
    } 
    else
    {
        DB_LOG("ERROR", "未找到track_id=%d的数据", latest_id);
        sqlite3_finalize(stmt);
        stmt = NULL;
        return -RT_ERROR;
    }
    sqlite3_finalize(stmt);
    stmt = RT_NULL;
    printf("成功读取主表内容\n");
    // 读取轨迹点 track_points
    const char* sql_points = "SELECT point_index, lon, lat FROM track_points WHERE track_id = ? ORDER BY point_index;";
    rc = sqlite3_prepare_v2(read_db, sql_points, -1, &stmt, RT_NULL);
    if (rc != SQLITE_OK)
    {
        DB_LOG("ERROR", "准备查询轨迹点失败: %s", sqlite3_errmsg(read_db));
        return -RT_ERROR;
    }
    track->points = rt_malloc(track->point_size * sizeof(awk_map_coord2d_t));
    sqlite3_bind_int(stmt, 1, latest_id);
    int i = 0;
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        if (i >= track->point_size)
        {
            DB_LOG("WARNING", "轨迹点数量超过预期，截断多余数据");
            break;
        }
        track->points[i].lon = sqlite3_column_double(stmt, 1);
        track->points[i].lat = sqlite3_column_double(stmt, 2);
        i++;
    }
    
    if (i < track->point_size)
    {
        DB_LOG("WARNING", "轨迹点数量不足，预期%d条，实际%d条", track->point_size, i);
        track->point_size = i; // 更新实际数量
    }
    printf("成功读取轨迹点\n");
    sqlite3_finalize(stmt);
    stmt = RT_NULL;

    // 读取途经点 via_points
    const char* sql_via = "SELECT via_index FROM via_points WHERE track_id = ? ORDER BY via_index;";
    rc = sqlite3_prepare_v2(read_db, sql_via, -1, &stmt, RT_NULL);
    if (rc != SQLITE_OK)
    {
        DB_LOG("ERROR", "准备查询途经点失败: %s", sqlite3_errmsg(read_db));
        return -RT_ERROR;
    }
    track->via_point_indexes = rt_malloc(track->via_point_index_size * sizeof(int));
    sqlite3_bind_int(stmt, 1, latest_id);
    i = 0;
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        if (i >= track->via_point_index_size) {
            DB_LOG("WARNING", "途经点数量超过预期，截断多余数据");
            break;
        }
        track->via_point_indexes[i] = sqlite3_column_int(stmt, 0);
        i++;
    }
    
    if (i < track->via_point_index_size) {
        DB_LOG("WARNING", "途经点数量不足，预期%d条，实际%d条", track->via_point_index_size, i);
        track->via_point_index_size = i;
    }
    printf("成功读取途径点\n");
    sqlite3_finalize(stmt);
    stmt = RT_NULL;

    // 读取转向点 turn_points
    const char* sql_turn = "SELECT turn_index, bear, turn_message, turn_location_message FROM turn_points WHERE track_id = ? ORDER BY turn_index;";
    rc = sqlite3_prepare_v2(read_db, sql_turn, -1, &stmt, RT_NULL);
    if (rc != SQLITE_OK) {
        DB_LOG("ERROR", "准备查询转向点失败: %s", sqlite3_errmsg(read_db));
        return -RT_ERROR;
    }

    sqlite3_bind_int(stmt, 1, latest_id);
    i = 0;
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        if (i >= track->turn_point_size) {
            DB_LOG("WARNING", "转向点数量超过预期，截断多余数据");
            break;
        }
        track->turn_points[i].index = sqlite3_column_int(stmt, 0);
        track->turn_points[i].bear = (float)sqlite3_column_double(stmt, 1);
        // 拷贝字符串数据，避免临时指针失效
        track->turn_points[i].turn_message = rt_strdup((const char*)sqlite3_column_text(stmt, 2));
        track->turn_points[i].turn_location_message = rt_strdup((const char*)sqlite3_column_text(stmt, 3));
        i++;
    }
    if (i < track->turn_point_size) {
        DB_LOG("WARNING", "转向点数量不足，预期%d条，实际%d条", track->turn_point_size, i);
        track->turn_point_size = i;
    }
    
    sqlite3_finalize(stmt);
    stmt = NULL;
    DB_LOG("INFO", "成功读取最新轨迹数据（track_id=%d）", latest_id);
    return RT_EOK;
}