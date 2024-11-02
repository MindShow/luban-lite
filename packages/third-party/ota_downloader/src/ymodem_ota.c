/*
 * Copyright (c) 2006-2018, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2018-01-30     armink       the first version
 * 2018-08-27     Murphy       update log
 */

#include <rtthread.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <finsh.h>
#include <fal.h>
#include <ymodem.h>

#include <env.h>

#define DBG_ENABLE
#define DBG_SECTION_NAME               "ymodem"
#ifdef OTA_DOWNLOADER_DEBUG
#define DBG_LEVEL                      DBG_LOG
#else
#define DBG_LEVEL                      DBG_INFO
#endif
#define DBG_COLOR
#include <rtdbg.h>

#ifdef LPKG_USING_YMODEM_OTA

#define DEFAULT_DOWNLOAD_PART "os"

static size_t update_file_total_size, update_file_cur_size;
static const struct fal_partition * dl_part = RT_NULL;
static uint8_t enable_output_log = 0;

static enum rym_code ymodem_on_begin(struct rym_ctx *ctx, rt_uint8_t *buf, rt_size_t len)
{
    char *file_name, *file_size;

    /* calculate and store file size */
    file_name = (char *)&buf[0];
    file_size = (char *)&buf[rt_strlen(file_name) + 1];
    update_file_total_size = atol(file_size);
    if (enable_output_log) {rt_kprintf("Ymodem file_name %s file_size:%d\n", file_name, update_file_total_size);}

    update_file_cur_size = 0;

    /* Get download partition information and erase download partition data */
    if (update_file_total_size > dl_part->len)
    {
        if (enable_output_log) {LOG_E("Firmware is too large! File size (%d), '%s' partition size (%d)", update_file_total_size, dl_part->name, dl_part->len);}
        return RYM_CODE_CAN;
    }

    if (enable_output_log) {LOG_I("Start erase. Size (%d)", update_file_total_size);}

    /* erase DL section */
    if (fal_partition_erase(dl_part, 0, update_file_total_size) < 0)
    {
        if (enable_output_log) {LOG_E("Firmware download failed! Partition (%s) erase error!", dl_part->name);}
        return RYM_CODE_CAN;
    }

    return RYM_CODE_ACK;
}

static enum rym_code ymodem_on_data(struct rym_ctx *ctx, rt_uint8_t *buf, rt_size_t len)
{
    /* write data of application to DL partition  */
    if (fal_partition_write(dl_part, update_file_cur_size, buf, len) < 0)
    {
        if (enable_output_log) {LOG_E("Firmware download failed! Partition (%s) write data error!", dl_part->name);}
        return RYM_CODE_CAN;
    }

    update_file_cur_size += len;

    return RYM_CODE_ACK;
}

//待升级标志检查
void ymodem_ota_check(void)
{
    if (fw_env_open() == 0)
    {
        char *ota_flag = fw_getenv("ymodem_ota_flag");
        if (ota_flag != NULL && ota_flag[0] == '1') //如果需要进行ota升级，则使程序停留在main初始阶段，阻止其他业务
        {
            //提高tshell线程优先级，保证升级可靠性
            rt_thread_t thread = rt_thread_find("tshell");
            if (thread != RT_NULL)
            {
                int new_priority = 2;
                rt_thread_control(thread, RT_THREAD_CTRL_CHANGE_PRIORITY, &new_priority);
            }

            while (1)
            {
                rt_thread_delay(1000);
            }
        }
        
        fw_env_close();
    }
}

//预升级命令
void ymodem_ota_pre(uint8_t argc, char **argv)
{
    if (fw_env_open() == 0)
    {
        fw_env_write("ymodem_ota_flag", "1");
        fw_env_flush();

        rt_thread_delay(rt_tick_from_millisecond(100));

        //设备重启
        extern void rt_hw_cpu_reset(void);
        rt_hw_cpu_reset();
    }
}
MSH_CMD_EXPORT(ymodem_ota_pre, enter to update mode);

void ymodem_ota(uint8_t argc, char **argv)
{
    struct rym_ctx rctx;
    char* recv_partition = DEFAULT_DOWNLOAD_PART;
    rt_device_t dev = rt_console_get_device();
    char *os_next = "";

    enable_output_log = 0;

    //解析命令入参，判断当前待烧写的固件类型（os or rodata），分区名参考image_cfg.json
    if (!strcmp(argv[1], "os"))   // os
    {
        //根据环境变量来选择需要更新的分区
        if (fw_env_open() == 0)
        {
            char *os_now = fw_getenv("osAB_now");
            if (os_now == NULL)
            {
                rt_kprintf("ENV info error, ymodem_ota fail!");
                return;
            }
            rt_kprintf("os_now %s\n", os_now);
            
            if (os_now[0] == 'A')  //写往备份分区
            {
                recv_partition = "os_r";
                os_next = "B";
            }
            else if (os_now[0] == 'B')  //写往主分区
            {
                recv_partition = "os";
                os_next = "A";
            }
            else
            {
                rt_kprintf("ENV info error, ymodem_ota fail!");
                return;
            }
        }
        else
        {
            rt_kprintf("can't read ENV info, ymodem_ota fail!");
            return;
        }
    }
    else if (!strcmp(argv[1], "rodata"))  // rodata
    {
        recv_partition = "rodata";
    }

    if ((dl_part = fal_partition_find(recv_partition)) == RT_NULL)
    {
        rt_kprintf("Partition (%s) find error!\n", recv_partition);
        return;
    }

    if (dev != rt_console_get_device()) {enable_output_log = 1;}

    //rt_kprintf("Save firmware on \"%s\" partition with device \"%s\".\n", recv_partition, dev->parent.name);
    //rt_kprintf("Warning: Ymodem has started! This operator will not recovery.\n");
    //rt_kprintf("Please select the ota firmware file and use Ymodem to send.\n");

    if (!rym_recv_on_device(&rctx, dev, RT_DEVICE_OFLAG_RDWR | RT_DEVICE_FLAG_INT_RX,
                            ymodem_on_begin, ymodem_on_data, NULL, RT_TICK_PER_SECOND))
    {
        //烧写os分区完成后，更新环境变量中的引导位置
        if (!strcmp(argv[1], "os"))
        {
            fw_env_write("upgrade_available", "1");
            fw_env_write("bootcount", "0");
            fw_env_write("osAB_next", os_next);

            rt_kprintf("Download os firmware to flash success.\n");
            rt_kprintf("env updata done, os next is: %s\n", os_next);
        }
        else if (!strcmp(argv[1], "rodata"))  // rodata
        {
            rt_kprintf("Download rodata to flash success.\n");
        }

        fw_env_write("ymodem_ota_flag", NULL); //删除标记
        fw_env_flush();

        /* wait some time for terminal response finish */
        rt_thread_delay(rt_tick_from_millisecond(200));

        /* Reset the device, Start new firmware */
        extern void rt_hw_cpu_reset(void);
        rt_hw_cpu_reset();
    }
    else
    {
        /* wait some time for terminal response finish */
        rt_thread_delay(RT_TICK_PER_SECOND);
        rt_kprintf("Update firmware fail.\n");
    }
    fw_env_close();

    return;
}
/**
 * msh />ymodem_ota
*/
MSH_CMD_EXPORT(ymodem_ota, Use Y-MODEM to download the firmware);

#endif /* LPKG_USING_YMODEM_OTA */
