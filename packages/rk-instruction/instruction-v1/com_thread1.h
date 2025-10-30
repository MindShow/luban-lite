/**
* Copyright (C) 2022-2023 RockEnergy Technology
* NULL
* Authors:wei_Fang <fanghm@rockenergy.cn>
* creat time:2025/07/21 13:21:25
*/
#ifndef __COM_THREAD_H__
#define __COM_THREAD_H__

#include <rtthread.h>
#include <rtdevice.h>
#include "protocol_parser.h"


/* 将 UI 控件事件封装为协议帧并发送（如按钮点击、滑动变化）*/
rt_err_t ui_event_report(uint8_t ctrl_id, uint8_t event_code, uint8_t param_data, uint8_t param_len);

/* 线程初始化函数 */
int com_thread_init(void);

#endif //__COM_THREAD1_H__
