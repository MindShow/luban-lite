// /**
// * Copyright (C) 2022-2023 RockEnergy Technology
// * NULL
// * Authors:wei_Fang <fanghm@rockenergy.cn>
// * creat time:2025/05/06 11:25:17
// */
// #include "rk_send.h"
// #include "ui.h"
// #ifdef KERNEL_RTTHREAD
// #include <rtthread.h>
// #endif
// #include <dfs_fs.h>

// static int g_exit = 0;
// static int g_test_mode;
// static rt_device_t g_serial;
// static struct rt_semaphore g_rx_sem;
// static rt_thread_t thread = RT_NULL;

// rt_err_t uart_input_sem(rt_device_t dev, rt_size_t size)
// {
//     if (size > 0)
//         rt_sem_release(&g_rx_sem);

//     return RT_EOK;
// }

// static uint8_t calculate_checksum(uint8_t *data, int length)
// {
//     uint8_t checksum = 0;
//     for (int i = 0; i < length; i++)
//     {
//         checksum += data[i];
//     }
//     return checksum;
// }

// /***
//  * 串口发送数据
//  */
// static int serial_send_msg(rt_device_t serial, uint8_t cmd, char *msg)
// {
// #if TEST_UART_DEBUG
//     printf("%s: %s len = %ld \n", __func__, msg, strlen(msg));
// #endif
//     int msg_len = strlen(msg);
//     uint8_t send_buf[128 + 1] = {0};
//     send_buf[0] = RK_HEADF; 
//     send_buf[1] = cmd;
//     strncpy((char *)&send_buf[2], msg, msg_len);
//     send_buf[2 + msg_len] = RK_END0F;
//     send_buf[3 + msg_len] = RK_END1F;
//     send_buf[4 + msg_len] = RK_END2F;

//     return rt_device_write(serial, 0, send_buf, strlen(send_buf));
// }
// static int serial_send_bin(rt_device_t serial, uint8_t cmd, const void *data, int data_len)
// {
//     if (data_len > 124) {
//         rt_kprintf("Payload too large: %d > %d\n", data_len, 124);
//         return -1;
//     }

//     uint8_t send_buf[128] = {
//         RK_HEADF, 
//         cmd
//     };
    
//     // 拷贝有效数据
//     if (data_len > 0 && data != NULL) {
//         memcpy(&send_buf[2], data, data_len);
//     }
    
//     // 设置结束符 (连续三个)
//     const int total_len = 2 + data_len;
//     send_buf[total_len]     = RK_END0F;
//     send_buf[total_len + 1] = RK_END1F;
//     send_buf[total_len + 2] = RK_END2F;

// #if TEST_UART_DEBUG
//     printf("%s: cmd=0x%02X len=%d\n", __func__, cmd, total_len + 3);
// #endif

//     return rt_device_write(serial, 0, send_buf, total_len + 3);
// }

// /*** 
//  * 事件解析发送指令
//  * ***/
// uint8_t RK_arc_change(int obj_id, int value, void *data)
// {
//     uint8_t buffer[256]; // Adjust size as needed
//     uint8_t *ptr = buffer;

//     // Add fixed frame header
//     *ptr++ = RK_HEADF;
//     // Add object ID
//     *ptr++ = (uint8_t)obj_id;
//     // Add value/status
//     *ptr++ = (uint8_t)value;
//     // Add data (assuming data is a single byte for simplicity)
//     if (data != NULL)
//     {
//         *ptr++ = *(uint8_t *)data;
//     }
//     // Calculate checksum
//     uint8_t checksum = calculate_checksum(buffer + 1, ptr - buffer - 3);
//     *ptr++ = checksum;

//     // Add fixed frame end
//     *ptr++ = RK_END0F;
//     *ptr++ = RK_END1F;
//     *ptr++ = RK_END2F;

//     // Calculate total length
//     int length = ptr - buffer;

//     // Send the instruction through the serial port
//     if (rt_device_write(g_serial, 0, buffer, length) != length)
//     {
//         rt_kprintf("Failed to send instruction.\n");
//         return 1; // Error
//     }

//     return 0; // Success
// }



// /***
//  * 指令解析-发送UI事件
//  */
// // 指令解析-发送UI事件
// // 解析串口收到的指令，根据指令内容执行对应UI事件
// uint8_t RK_send_ui_event(uint8_t *instr, int len)
// {
//     if (instr == NULL || len < 3) {
//         rt_kprintf("Invalid packet\n");
//         return 1;
//     }
//     lv_res_t res;
//     lv_coord_t coord;
//     uint8_t cmd = instr[1];
//     uint8_t obj = instr[2];
//     char buf[16];  // 用于整型转字符串

//     switch (cmd) {
//         case HANDSHAKE:
//             rt_kprintf("HANDSHAKE OK, param=%d\n", obj);
//             break;
            
//         case UI_EVENT: {
//             rt_kprintf("UI Event: Update widget, param=%d\n", obj);
//             //先判断控件是否存在
//             // if(NULL != widget_arry[obj]){
//             //     res = lv_event_send(widget_arry[obj], instr[4], 0); 
//             // }
            
//             // 发送操作结果 (整数转字符串)
//             snprintf(buf, sizeof(buf), "%d", res);
//             serial_send_bin(g_serial, UI_EVENT, buf, strlen(buf));
//             break;
//         }
            
//         case UI_INFO: {
//             rt_kprintf("UI INFO: GET widget INFO, param=%d\n", obj);
            
//             // 获取坐标值并发送
//             // if(NULL != widget_arry[obj]){
//             //     coord = lv_obj_get_x(widget_arry[obj]);
//             // }
//             snprintf(buf, sizeof(buf), "%d", coord);
//             serial_send_bin(g_serial, UI_INFO, buf, strlen(buf));
//             break;
//         }
            
//         case DEV_SET:
//             rt_kprintf("DEV SET: Param=%d\n", obj);
//             serial_send_bin(g_serial, DEV_SET, "1", 1);  // 发送字符'1'
//             break;
            
//         case DEV_GET:
//             rt_kprintf("DEV GET: param=%d\n", obj);
//             serial_send_bin(g_serial, DEV_GET, "1", 1);
//             break;
            
//         default:
//             rt_kprintf("Unknown cmd: 0x%02X\n", cmd);
//             return 1;
//     }

//     return 0;
// }





// static int serial_receive_via_sem(rt_device_t serial, int len, char *buf)
// {
//     int ret = 0;
//     int count = 0;

//     while (1) {
//         rt_sem_take(&g_rx_sem, 1000);
//         ret = rt_device_read(serial, -1, buf, len);
// #if TEST_UART_DEBUG
//         printf("%s: %d: %s\n", __func__, ret, buf);
// #endif
//         if(ret > 0)
//             break;

//         count ++;
//         if(count > 10)
//             break;
//     }

//     return ret;
// }



//  /***
//   * 串口接收数据线程
//   */
// static void RK_thread(void *parameter)
// {
//     int ret = 0;
//     uint8_t str_buf[128 + 1] = {0};
//     rt_kprintf("INIT rk-instruction successed!!\n");
//     while (1) {
//         memset(str_buf, 0 , 128);
//         ret = serial_receive_via_sem(g_serial, 128, str_buf);

//         rt_thread_mdelay(10);
//         if(ret >0) {
//             RK_send_ui_event(str_buf, strlen(str_buf));
//         }

//         if(g_exit)
//             break;
//     }
//     printf("thread exit\n");
//     rt_sem_detach(&g_rx_sem);
//     rt_device_close(g_serial);
//     rt_thread_delete(rt_thread_self());
// }

// /***
//  * 线程初始化
//  */

// static int serial_config_uart(void)
// {
//     struct serial_configure config = RT_SERIAL_CONFIG_DEFAULT;
//     config.baud_rate = BAUD_RATE_115200;
//     config.data_bits = 8;
//     config.stop_bits = 1;
//     config.parity = PARITY_NONE;

//     if (rt_device_control(g_serial, RT_DEVICE_CTRL_CONFIG, &config) != RT_EOK) {
//         rt_kprintf("uart set baudrate fail!\n");
//         return -1;
//     }

//     return 0;
// }
// static void serial_init_variable(void)
// {
//     g_exit = 0;
//     rt_sem_init(&g_rx_sem, "rk_rx_sem", 0, RT_IPC_FLAG_FIFO);
//     rt_device_set_rx_indicate(g_serial, uart_input_sem);
// }

// void thread_init(void)
// {
//     rt_err_t ret = RT_EOK;
//     char uart_name[RT_NAME_MAX] = INSTRUCT_UART;

//     g_serial = rt_device_find(uart_name);
//     if (!g_serial)
//     {
//         printf("find %s failed!\n", uart_name);
//         return RT_ERROR;
//     }

//     serial_config_uart();
//     serial_init_variable();

//     ret = rt_device_open(g_serial, RT_DEVICE_OFLAG_RDWR | RT_DEVICE_FLAG_INT_RX);
//     if (ret != RT_EOK)
//     {
//         printf("open %s failed !\n", uart_name);
//         return RT_ERROR;
//     }

//     thread = rt_thread_create("RK_thread", RK_thread, RT_NULL, 
//                               1024, 25, 10);
//     if (thread != RT_NULL)
//     {
//         rt_thread_startup(thread);
//     }else{
//         rt_kprintf("Failed to create thread.\n");
//     }
// }


// INIT_LATE_APP_EXPORT(thread_init);

