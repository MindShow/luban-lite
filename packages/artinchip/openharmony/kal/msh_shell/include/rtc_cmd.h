#ifndef __RTC_CMD_H
#define __RTC_CMD_H

#include <rtthread.h>

#ifdef __cplusplus
extern "C" {
#endif

/* struct date_time */
typedef struct date_time
{
    int year;     /* eg: 2024 */
    int month;    /* eg:  1 (1-12) */
    int day;      /* eg: 31 (1~xx) */
    int hour;     /* eg:  8 (0~23) */
    int minute;   /* eg: 30 (0-59) */
    int second;   /* eg:  0 (0~59) */
} date_time_t; 


// 声明外部刷新函数
rt_err_t set_system_time(date_time_t dt);
int set_date_time_cmd(int argc, char *argv[]);

#ifdef __cplusplus
}
#endif


#endif