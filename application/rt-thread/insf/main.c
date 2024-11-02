/*
 * Copyright (c) 2022-2024, ArtInChip Technology Co., Ltd
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Authors: weilin.peng@artinchip.com
 */

#include <rtthread.h>
#ifdef RT_USING_ULOG
#include <ulog.h>
#endif

extern void ymodem_ota_check(void);
extern int lvgl_thread_init(void);

int main(void)
{
    ymodem_ota_check();

    //lvgl init 显示调用
    lvgl_thread_init();

    while (1)
    {
        rt_thread_delay(3000);
        //rt_kprintf("T ");
    }

    return 0;
}