// /**
// * Copyright (C) 2022-2023 RockEnergy Technology
// * NULL
// * Authors:wei_Fang <fanghm@rockenergy.cn>
// * creat time:2025/05/06 11:23:25
// */

// #ifndef RK_SEND_H
// #define RK_SEND_H

// #include <stdio.h>
// #include <stdlib.h>
// #include <stdint.h>


// #define INSTRUCT_UART RK_UART_ID

// #define RK_SEND_MAX_LEN 64
// #define RK_HEADF 0xEE
// #define RK_END0F 0xFF
// #define RK_END1F 0xEF
// #define RK_END2F 0xFF
// #define RK_HEADF_LEN 2
// #define RK_ENDF_LEN 6

// #define HANDSHAKE 0X01 // 握手指令
// #define UI_EVENT 0XC1 // UI事件指令
// #define UI_INFO 0XC2 // UI信息指令
// #define DEV_SET 0XD1 // 设备设置指令
// #define DEV_GET 0XD2 // 设备获取指令


// void RK_Send_Init(void);

// uint8_t RK_panle_change(int obj_id, int value, void *data);

// uint8_t RK_arc_change(int obj_id, int value, void *data);
// uint8_t RK_button_sta(int obj_id, int sta, void *data);
// uint8_t RK_keyboard_sta(int obj_id, int sta, void *data);
// uint8_t RK_message_sta(int obj_id, int sta, void *data);
// uint8_t RK_roller_change(int obj_id, int value, void *data);
// uint8_t RK_silder_change(int obj_id, int value, void *data);
// uint8_t RK_switch_change(int obj_id, int value, void *data);


// #endif // RK_SEND_H
