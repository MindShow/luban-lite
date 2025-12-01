#include <awk_map.h>
#include <stdio.h>
#include <dfs_file.h>
#include <dfs_private.h>
#include <string.h>
#include "sys/types.h"
#include "unistd.h"
#include "../../../packages/third-party/sqlite/sqlite3.h"
#include "awk_test_defines.h"

//测试例 route_test(); 读取json数据并解析，json数据未上传
//测试例 read_sqlite(); 读取保存的sqlite数据库文件

static char* read_file_content(const char* path, size_t* file_size)
{
    if (!path) return NULL;
    int fd = open(path, O_RDONLY);
    if (fd < 0) {
        perror("open");
        return NULL;
    }
    struct stat st;
    if (fstat(fd, &st) != 0)
    {
        perror("fstat");
        close(fd);
        return NULL;
    }
    if (!S_ISREG(st.st_mode))
    {
        fprintf(stderr, "%s is not a regular file\n", path);
        close(fd);
        return NULL;
    }
    size_t size = (size_t)st.st_size;   //获取文件大小
    char* buffer = (char*)malloc(size + 1);
    if (!buffer)
    {
        perror("malloc");
        close(fd);
        return NULL;
    }
    // 循环读取，确保读满 size 字节
    ssize_t total_read = 0;
    while (total_read < (ssize_t)size)
    {
        ssize_t n = read(fd, buffer + total_read, size - total_read);
        if (n <= 0)
        {
            // n == 0 表示 EOF（但文件大小已知，不应提前结束）
            // n < 0 表示错误
            fprintf(stderr, "Read error or unexpected EOF\n");
            free(buffer);
            close(fd);
            return NULL;
        }
        total_read += n;
    }

    close(fd);
    size_t final_size = size;
    if (size >= 3 && 
        (unsigned char)buffer[0] == 0xEF && 
        (unsigned char)buffer[1] == 0xBB && 
        (unsigned char)buffer[2] == 0xBF) {
        // 跳过 BOM 头，将后面的内容前移 3 字节
        memmove(buffer, buffer + 3, size - 3);
        final_size -= 3;  // 更新实际有效数据长度
        buffer[final_size] = '\0';  // 确保字符串结尾
        if (file_size) *file_size = final_size;
        return buffer;
    }
    buffer[size] = '\0';  // 确保字符串结尾
    if (file_size) *file_size = size;
    return buffer;
}

int route_test()
{
    const char* json_path = "/data/cycling.json";
    size_t len = 0;
    char* content = read_file_content(json_path, &len);
    if (!content)
    {
        return -1;
    }
    printf("已读取文件\n");
    awk_map_track_info_t *info = awk_map_track_parser_json(content, len);
    fprintf(stdout, "轨迹名称：%s，轨迹描述：%s，轨迹点数量：%d\n", 
        info ? info->name : "<null>", 
        info ? info->desc : "<null>", 
        info ? (int)info->point_size : 0);
    printf("途径点数：%ld, 途径轨迹点信息：%d\n", info->via_point_index_size, info->via_point_indexes[0]);
    for(int i = 0; i < info->point_size; i++)
    {
        printf("轨迹点%d: 经度：%0.4f, 纬度: %0.4f\n", i, info->points[i].lon, info->points[i].lat);
    }
    
    printf("转向点数量：%d\n", (int)info->turn_point_size);
    for(int i = 0; i < info->turn_point_size; i++)
    {
        printf("转向信息：%s, 转向位置信息：%s\n",info->turn_points[i].turn_message, info->turn_points[i].turn_location_message);
    }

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

    return 0;
}
MSH_CMD_EXPORT(route_test, route_test);

int read_sqlite()
{
    sqlite3 *read_db = NULL;
    awk_map_track_info_t track;
    memset(&track, 0, sizeof(track));

    if (sqlite3_open(SAVE_TRACK_INFO_PATH, &read_db) != SQLITE_OK) {
        fprintf(stderr, "打开数据库失败\n");
        return -1;
    }
    printf("成功打开数据库\n");
    sqlite3_busy_timeout(read_db, 1000);

    if (read_track_data(read_db, &track) == 0) {
        printf("名称: %s\n", track.name);
        printf("描述: %s\n", track.desc);
        printf("轨迹点数: %ld\n", track.point_size);
        printf("途径点数：%ld\n", track.via_point_index_size);
        for (int i = 0; i < track.turn_point_size; i++)
        {
            printf("转向信息：%s, 转向点位置信息：%s\n", track.turn_points[i].turn_message, track.turn_points[i].turn_location_message);
        }
        for (int i = 0; i < track.via_point_index_size; i++)
        {
            printf("途径轨迹点：%d\n", track.via_point_indexes[i]);
        }
        for (int i = 0; i < track.point_size; i++)
        {
            printf("轨迹点%d: lon=%.6f, lat=%.6f\n", i, track.points[i].lon, track.points[i].lat);
        }
    }

    sqlite3_close(read_db);
    return 0;
}
MSH_CMD_EXPORT(read_sqlite, read_sqlite);