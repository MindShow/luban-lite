/*
 * Copyright (c) 2006-2018, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdio.h>
#include <string.h>
#include "com_21.h"
#include "ui.h"

#define MAX_RETRY 3                 // 最大重试次数
static rt_tick_t send_tick;         // 记录发送时间戳
static uint8_t retry_count = 0;     // 重试计数器
static uint8_t last_send_data[54];  // 存储上次发送的数据

#define THREAD_PRIORITY 26
#define THREAD_STACK_SIZE 1024
#define THREAD_TIMESLICE 10

static rt_thread_t Read_thread;
static rt_thread_t Send_thread;

static struct rt_semaphore rx_sem;
// rt_mutex_t serial_mutex; // 互斥锁
rt_device_t serial;

static struct AutoCooker Cooker1;
static uint8_t reply = 0;
uint8_t send_info[64] = {0};


rt_err_t uart2_input(rt_device_t dev, rt_size_t size)
{
    if (size > 0)
    rt_sem_release(&rx_sem);

    return RT_EOK;
}

static uint8_t ADDCRC(void)
{
    uint16_t add = 0;
    for(int i=0; i<52; i++)
    {
        add += send_info[i];
        // rt_kprintf("%dADDCRC 0x%x\r\n",i , add);
    }
    return add;
}
static uint16_t ADDCRC16(void)
{
    uint16_t crc = 0;
    for(int i=4; i<50; i++)
    {
        crc += send_info[i];
        // rt_kprintf("%dADDCRC 0x%x\r\n", i, crc);
    }
    return crc;
}

static void U2thread_Read(void *parameter)
{
    uint8_t rebyte;
    char info5[32] = {0};
    //uint16_t get_cnt = 0, last = 0;
    static uint8_t state = 0;

    while (1) {
    // Wait until we have some data
        if (rt_device_read(serial, -1, &rebyte, 1) != 1) {
            rt_sem_take(&rx_sem, RT_WAITING_FOREVER);
            continue;
        }
        switch(state)
        {
        case 0:
            if(rebyte == 0xBB){info5[state] = rebyte; state = 1;}
            else state = 0;
            break;
        case 1:
            if(rebyte != 0x00){info5[state] = rebyte; state = 2;}
            else state = 0;
            break;
        case 2:
            if(rebyte == 0x55){info5[state] = rebyte; state = 0;}
        default:
            state = 0;
            break;
        }
        //rt_kprintf("info[%d]: %x\n", state-1, info5[state-1]);

        if(0xBB == info5[0] && 0x55 == info5[2]){
            //rt_kprintf("reply\t");
            reply = 0;
            // Clear the buffer for the next frame
            memset(info5, 0, sizeof(info5));
            rt_thread_mdelay(10);
        }
    }
}


static void U2thread_Send(void *parameter)
{
    uint16_t crc16 = 0;

    send_info[0] = 0xAA;
    send_info[1] = TEST_INSTRUCT;
    send_info[2] = DATA_LEN & 0xFF;
    send_info[3] = (DATA_LEN >> 8) & 0xFF;
    send_info[4] = 0x00;
    send_info[5] = 0x00;
    send_info[6] = 0x00;
    send_info[53] = 0x55;

    while (1) {
        if(SEND_SING || (reply > 0 && rt_tick_get() - send_tick > rt_tick_from_millisecond(300))){
            if(SEND_SING){
                SEND_SING = 0;
                retry_count = 0;
                send_info[7] = 0x01;
                Cooker1.Make_Time   = value_heating_time*5*working_flag;
                Cooker1.C_Power     = value_fire_power*working_flag;
                Cooker1.C_Way       = value_rotate_mode*working_flag;
                //rt_kprintf("time:%d pwer:%d C_Way:%d\n", Cooker1.Make_Time, Cooker1.C_Power, Cooker1.C_Way);
                memcpy(send_info+8, &Cooker1, 4);

                crc16 = ADDCRC16();
                send_info[50] = crc16 & 0xFF;
                send_info[51] = (crc16 >> 8) & 0xFF;
                send_info[52] = ADDCRC();
            }else if(rt_tick_get() - send_tick > rt_tick_from_millisecond(300)){
                // 重发逻辑：超时且未达最大重试次数
                // if(++retry_count >= MAX_RETRY && 3 == reply) {
                if(++retry_count >= MAX_RETRY) {
                    //Makeing_Time = 0;
                    reply = 0;
                    continue;
                }
            }
            send_tick = rt_tick_get();  // 记录发送时间
            reply++;                    // 期待回复

            rt_thread_mdelay(1);

            rt_device_write(serial, 0, send_info, 54);
        }
        rt_thread_mdelay(10);
    }
}

int Uart2_thre_Init(void)
{
    rt_err_t ret = RT_EOK;
    static rt_uint8_t open_cnt = 0;

    serial = rt_device_find("uart2");

    if (!serial)
    {
        rt_kprintf("find uart2 failed!\n");
        return -RT_ERROR;
    }
    struct serial_configure config = RT_SERIAL_CONFIG_DEFAULT;
    config.baud_rate = BAUD_RATE_19200;
    config.data_bits = 8;
    config.stop_bits = 1;
    config.parity = PARITY_NONE;
    if (rt_device_control(serial, RT_DEVICE_CTRL_CONFIG, &config) != RT_EOK) {
        rt_kprintf("uart set baudrate fail!\n");
        return -1;
    }
    ret = rt_device_open(serial, RT_DEVICE_OFLAG_RDWR | RT_DEVICE_FLAG_INT_RX);
    if (ret != RT_EOK)
    {
        rt_kprintf("open uart2 failed : %d !\n", ret);
        return -RT_ERROR;
    }

    if (open_cnt == 0) {
        rt_device_set_rx_indicate(serial, uart2_input);     
        rt_sem_init(&rx_sem, "rx_sem", 0, RT_IPC_FLAG_FIFO);
    }
    
    /* 创建线程，名称是thread1，入口是thread1_entry*/
    Read_thread = rt_thread_create("u2_rev_thre",
                            U2thread_Read, RT_NULL,
                            THREAD_STACK_SIZE*2,
                            THREAD_PRIORITY, THREAD_TIMESLICE);

    /* 如果获得线程控制块，启动这个线程 */
    if (Read_thread != RT_NULL)
        rt_thread_startup(Read_thread);

    Send_thread = rt_thread_create("u2_send_thre",
                            U2thread_Send, RT_NULL,
                            THREAD_STACK_SIZE*2,
                            THREAD_PRIORITY-1, THREAD_TIMESLICE);

    /* 如果获得线程控制块，启动这个线程 */
    if (Send_thread != RT_NULL)
        rt_thread_startup(Send_thread);

    return 0;
}

//INIT_LATE_APP_EXPORT(Uart2_thread);
