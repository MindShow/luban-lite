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
#include <ymodem.h>
#include <ota.h>
#include <env.h>
#include <absystem_os.h>
#include <aic_core.h>
#include <aic_hal.h>
//#include <drv_bare/uart.h>

#define DBG_ENABLE
#define DBG_SECTION_NAME               "ymodem"
#ifdef OTA_DOWNLOADER_DEBUG
#define DBG_LEVEL                      DBG_LOG
#else
#define DBG_LEVEL                      LOG_LVL_ASSERT
#endif
#define DBG_COLOR
#include <rtdbg.h>

#ifdef LPKG_USING_YMODEM_OTA
enum flag_scheme {
    FLAG_NONE,
    FLAG_BOOLEAN,
    FLAG_INCREMENTAL,
};

static uint8_t enable_output_log = 0;

static enum rym_code ymodem_on_begin(struct rym_ctx *ctx, rt_uint8_t *buf, rt_size_t len)
{
    char *file_name, *file_size;
    int ret = RT_ERROR;

    /* calculate and store file size */
    file_name = (char *)&buf[0];
    file_size = (char *)&buf[rt_strlen(file_name) + 1];

    //rt_kprintf("Ymodem file_name:%s file_size:%d\n", file_name, atol(file_size));

    if (!enable_output_log) {
        ulog_tag_lvl_filter_set("ota", LOG_LVL_ERROR);
        ulog_tag_lvl_filter_set("ota.burn", LOG_LVL_ERROR);
        ulog_tag_lvl_filter_set("absystem", LOG_LVL_ERROR);
    }else{
        ulog_tag_lvl_filter_set("ota", LOG_LVL_ASSERT);
        ulog_tag_lvl_filter_set("ota.burn", LOG_LVL_ASSERT);
        ulog_tag_lvl_filter_set("absystem", LOG_LVL_ASSERT);
    }

    ret = ota_init();
    if (ret != RT_EOK) {
        LOG_E("ota initialization failed.");
        return RYM_CODE_CAN;
    }

    return RYM_CODE_ACK;
}

static enum rym_code ymodem_on_data(struct rym_ctx *ctx, rt_uint8_t *buf, rt_size_t len)
{
    if(ota_shard_download_fun((char *)buf, len) < 0) {
        rt_kprintf ("ota download failed.\r\n");
        return RYM_CODE_CAN;
    }

    return RYM_CODE_ACK;
}



/* ***
 *使用硬件或者软件方式进入ota模式，串口发送0X41 等待上位机连接【设定超时时间，默认1分钟】。
 * 连接成功后
 *1、上报设备信息；2、获取ota升级信息；3、进入烧入模式，等待烧录完成；4、烧录完成返回结果
*/
void cgui_ota(uint8_t argc, char **argv)
{
    struct rym_ctx rctx;
    int ret;
    rt_uint8_t code = 0x43;
    rt_device_t dev = rt_console_get_device();
    enable_output_log = 0;
    rt_base_t pin = rt_pin_get("PE.13");
    if (pin < 0) return;

    /* Send 0x41 to indicate ready for OTA and wait for host connection (timeout: 1 minute) */
    uint8_t ready_signal = 0x41;
    uint8_t recv_buf = 0;
    rt_device_write(dev, 0, &ready_signal, 1);

    rt_tick_t start_tick = rt_tick_get();
    rt_tick_t timeout_tick = rt_tick_from_millisecond(60000); // 1 minute timeout

    while (1)
    {
        rt_size_t read_len = rt_device_read(dev, 0, &recv_buf, 1);
        if(read_len == 1 && recv_buf == 0x06)
        {
            ready_signal = 0x06;
            rt_device_write(dev, 0, &ready_signal, 1);
            // Received ACK (0x06) from host, proceed to OTA
            break;
        }
        // Check if host has started Ymodem transfer (for example, by checking device read or a flag)
        // Here, just break after timeout for demonstration
        if (rt_tick_get() - start_tick > timeout_tick)
        {
            rt_kprintf("Timeout waiting for host connection.\n");
            return;
        }
        // Optionally, add a small delay to avoid busy-waiting
        rt_thread_delay(rt_tick_from_millisecond(200));
        rt_device_write(dev, 0, &ready_signal, 1);
        // In a real implementation, check for incoming data or handshake here
        // For now, break to continue OTA process
    }

    rt_show_version();
    
    rt_kprintf("Save firmware on with device \"%s\".\n", dev->parent.name);
    rt_kprintf("Warning: Ymodem has started! This operator will not recovery.\n");
    rt_kprintf("Please select the ota firmware file and use Ymodem to send.\n");
    
    /* Wait for host to send baud rate information in the format "baud=xxxx" */
    char baud_buf[16] = {0};
    rt_uint32_t baud = 0;
    rt_size_t baud_len = 0;
    rt_tick_t baud_start_tick = rt_tick_get();
    rt_tick_t baud_timeout_tick = rt_tick_from_millisecond(5000); // 5 seconds timeout

    while (1)
    {
        rt_size_t read_len = rt_device_read(dev, 0, &baud_buf[baud_len], 1);
        if (read_len == 1)
        {
            if (baud_buf[baud_len] == '\n' || baud_buf[baud_len] == '\r')
            {
                baud_buf[baud_len] = '\0';
                break;
            }
            baud_len++;
            if (baud_len >= sizeof(baud_buf) - 1)
            {
                baud_buf[sizeof(baud_buf) - 1] = '\0';
                break;
            }
        }
        if (rt_tick_get() - baud_start_tick > baud_timeout_tick)
        {
            rt_kprintf("Timeout waiting for baud rate info from host.\n");
            return;
        }
        rt_thread_delay(rt_tick_from_millisecond(10));
    }

    /* Parse baud rate if received in format "baud=xxxx" */
    if (sscanf(baud_buf, "baud=%ld", &baud) == 1 && baud > 0)
    {
        rt_kprintf("baud_will_change %d\n", baud);

        dev = rt_device_find("uart0");
        if (dev == rt_console_get_device()) 
        {

        }else{
            enable_output_log = 1;
        }
        
        struct serial_configure config = RT_SERIAL_CONFIG_DEFAULT;
        config.baud_rate = baud;
        config.bufsz = 2048;
        
        if (rt_device_control(dev, RT_DEVICE_CTRL_CONFIG, &config) != RT_EOK)
        {
            rt_device_close(dev);
            if (rt_device_control(dev, RT_DEVICE_CTRL_CONFIG, &config) != RT_EOK)return;
            ret = rt_device_open(dev, RT_DEVICE_OFLAG_RDWR | RT_DEVICE_FLAG_INT_RX);
            if (ret != RT_EOK)
            {
                rt_kprintf("rt_device_open fial.\n");
                return;
            }
            //rt_kprintf("Failed to set baud rate to %d for device \"%s\".\n",baud ,dev->parent.name);
            //return;
        }
        rt_pin_write(pin, 0);
    }else{rt_kprintf("No valid baud rate info received, using default.\n");}
    
    
    if (!rym_recv_on_device(&rctx, dev, RT_DEVICE_OFLAG_RDWR | RT_DEVICE_FLAG_INT_RX,
                            ymodem_on_begin, ymodem_on_data, NULL, RT_TICK_PER_SECOND))
    {
        rt_kprintf("Download firmware to flash success.\n");
        rt_kprintf("System now will restart...\r\n");

        /* wait some time for terminal response finish */
        rt_thread_delay(rt_tick_from_millisecond(200));

        if (aic_upgrade_end()) {
            rt_kprintf("Aic upgrade end.\r\n");
        }

        /* Reset the device, Start new firmware */
        extern void rt_hw_cpu_reset(void);
        rt_hw_cpu_reset();
        /* wait some time for terminal response finish */
        rt_thread_delay(rt_tick_from_millisecond(200));
    }
    else
    {
        /* wait some time for terminal response finish */
        rt_thread_delay(RT_TICK_PER_SECOND);
        ota_deinit();
    }

    return;
}
/**
 * msh />ymodem_ota
*/
MSH_CMD_EXPORT(cgui_ota, Use Y-MODEM to download the firmware);

#endif /* LPKG_USING_YMODEM_OTA */
