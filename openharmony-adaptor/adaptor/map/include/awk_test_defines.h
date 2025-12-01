#ifndef _AWK_TEST_DEFINES_H
#define _AWK_TEST_DEFINES_H

#include "../../../packages/third-party/sqlite/sqlite3.h"

#define SAVE_TRACK_INFO_PATH    "/data/route_planning.db"
#define MAX_KEEP_TRACK_INFO     1
#define DB_TAG "db_init"
#define DB_LOG(level, fmt, ...) rt_kprintf(level "[" DB_TAG "] " fmt "\n", ##__VA_ARGS__)


int read_sqlite();
int read_track_data(sqlite3 *read_db, awk_map_track_info_t *track);
awk_map_track_info_t* awk_map_track_parser_json(const char *gpx_data, size_t length);

#endif