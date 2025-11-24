
#include "securec.h"
#include "stdio.h"
#include "string.h"
#include "time.h"
#include <ulog.h>

#include "ohos_init.h"
#include "rtc_cmd.h"
#include "rtc.h"

extern "C" {

// 核心功能：设置时间
rt_err_t set_system_time(date_time_t dt)
{
    time_t now;
    rt_device_t device;
    struct tm tm_new;

    /* 获取当前时间（用于初始化 tm_new） */
    now = time(RT_NULL);
    localtime_r(&now, &tm_new);  // 安全方式

    /* 更新时间字段 */
    tm_new.tm_year = dt.year  - 1900;
    tm_new.tm_mon  = dt.month - 1;
    tm_new.tm_mday = dt.day;
    tm_new.tm_hour = dt.hour;
    tm_new.tm_min  = dt.minute;
    tm_new.tm_sec  = dt.second;

    /* 转换为 time_t */
    now = mktime(&tm_new);

    /* 查找 RTC 设备 */
    device = rt_device_find("rtc");
    if (device == RT_NULL)
    {
        rt_kprintf("set_system_time: not find rtc device\n");
        return -RT_ERROR;
    }

    /* 设置 RTC 时间 */
    rt_device_control(device, RT_DEVICE_CTRL_RTC_SET_TIME, &now);

    rt_kprintf("System time set to %04d-%02d-%02d %02d:%02d:%02d\n",
               dt.year, dt.month, dt.day, dt.hour, dt.minute, dt.second);

    return RT_EOK;
}

// msh 命令函数：参数来自命令行
int set_date_time_cmd(int argc, char **argv)
{
    date_time_t dt = {0};

    if (argc != 7)
    {
        rt_kprintf("Usage: set_date_time <year> <month> <day> <hour> <minute> <second>\n");
        rt_kprintf("Example: set_date_time 2025 4 5 12 30 0\n");
        return -1;
    }

    // 解析参数
    dt.year    = atoi(argv[1]);
    dt.month   = atoi(argv[2]);
    dt.day     = atoi(argv[3]);
    dt.hour    = atoi(argv[4]);
    dt.minute  = atoi(argv[5]);
    dt.second  = atoi(argv[6]);

    // 调用核心函数
    if (set_system_time(dt) == RT_EOK)
    {
        rt_kprintf("Time set successfully.\n");
    }
    else
    {
        rt_kprintf("Failed to set time.\n");
    }

    return 0;
}

int get_data_time_cmd(int argc)
{
    time_t now;
    struct tm current_tm;

    // 获取当前时间
    now = time(RT_NULL);

    // 将 time_t 转换为 struct tm（线程安全版本）
    localtime_r(&now, &current_tm);

    // 打印当前时间（格式：YYYY-MM-DD HH:MM:SS）
    rt_kprintf("Current system time: %04d-%02d-%02d %02d:%02d:%02d\n",
               current_tm.tm_year + 1900,
               current_tm.tm_mon  + 1,
               current_tm.tm_mday,
               current_tm.tm_hour,
               current_tm.tm_min,
               current_tm.tm_sec);

    return 0;
}

// 导出为 msh 命令
MSH_CMD_EXPORT_ALIAS(set_date_time_cmd, set_sys_time, Set system time: year mon day hour min sec);

MSH_CMD_EXPORT_ALIAS(get_data_time_cmd, get_sys_time, Get current system time);

}

/*
# 设置当前时间
set_sys_time 2025 10 15 16 00 00
# 获取当前时间
get_sys_time
*/
