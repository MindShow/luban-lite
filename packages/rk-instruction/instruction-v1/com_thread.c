// /**
// * Copyright (C) 2022-2023 RockEnergy Technology
// * NULL
// * Authors:wei_Fang <fanghm@rockenergy.cn>
// * creat time:2025/07/08 13:15:36
// */
// #include "com_thread.h"
// #include "UI_port.h"
// #include "lvgl.h"
// #include <string.h>

// /* 线程配置 */
// #define COM_THREAD_STACK_SIZE 2048
// #define COM_THREAD_PRIORITY   25
// #define COM_THREAD_TIMESLICE  10

// /* 串口配置 */
// #define COM_UART_DEVICE      RK_UART_ID
// #define COM_UART_BAUD_RATE   115200
// #define COM_UART_BUFFER_SIZE 256

// #define PWM_GPIO_PIN 	rt_pin_get("PB.9")
// #define Bright_Timer    "hrtimer0"
// /* 全局变量 */
// static rt_thread_t com_thread = RT_NULL;
// static rt_device_t uart_dev = RT_NULL;
// static struct rt_semaphore rx_sem;

// rt_device_t Hrtimer0_dev = RT_NULL;
// static rt_bool_t pin_state = RT_FALSE; // 当前引脚状态

// /* 串口接收回调 (信号量触发方式) */
// static rt_err_t uart_rx_ind(rt_device_t dev, rt_size_t size) {
//     if (size > 0) {
//         rt_sem_release(&rx_sem);
//     }
//     return RT_EOK;
// }

// #if 1
// static rt_uint64_t pwm_duty = 70;      // 占空比 (0-100%)
// static rt_uint64_t pwm_freq = 1000;    // PWM 频率 (Hz)
// // 计算 PWM 周期 (纳秒)
// static rt_uint64_t period_ns = 1000;
// // 计算高电平时间 (占空比 * 周期)
// static rt_uint64_t high_time_ns = 700;
// // 计算低电平时间 (周期 - 高电平)
// static rt_uint64_t low_time_ns = 300;
// /* Timer1 timeout callback function */
// static rt_err_t Hrtimer0_cb(rt_device_t dev, rt_size_t size)          
// {
//     rt_hwtimerval_t tm = {0};
//     tm.sec = 0;
//     if (pin_state == RT_TRUE) {
//         // 当前高电平 → 切换到低电平
//         rt_pin_write(PWM_GPIO_PIN, PIN_LOW);
//         pin_state = RT_FALSE;
//         // 设置低电平持续时间
//         tm.usec = low_time_ns;
//         if (!rt_device_write(Hrtimer0_dev, 0, &tm, sizeof(tm))) {
//         rt_kprintf("set timeout value failed\n");
//         }
//     } else {
//         // 当前低电平 → 切换到高电平
//         rt_pin_write(PWM_GPIO_PIN, PIN_HIGH);
//         pin_state = RT_TRUE;
//         // 设置高电平持续时间
//         tm.usec = high_time_ns;
//         if (!rt_device_write(Hrtimer0_dev, 0, &tm, sizeof(tm))) {
//         rt_kprintf("set timeout value failed\n");
//         }
//     }
//     return RT_EOK; // 继续定时器
// }
// /***TIMER初始化***/
// static rt_err_t Init_Buzzer(void){
//     rt_err_t ret=0;
//     rt_hwtimerval_t tm = {0};
//     rt_hwtimer_mode_t mode = HWTIMER_MODE_PERIOD;
    
//     // 初始化 GPIO
//     rt_pin_mode(PWM_GPIO_PIN, PIN_MODE_OUTPUT);
//     rt_pin_write(PWM_GPIO_PIN, PIN_LOW);

// 	/***开一个定时器 ***/
//     Hrtimer0_dev = rt_device_find(Bright_Timer);
//     if (Hrtimer0_dev == RT_NULL) rt_kprintf("Can't find %s device!\n", Bright_Timer);
//     /* Open the device in read-write mode */
//     ret = rt_device_open(Hrtimer0_dev, RT_DEVICE_OFLAG_RDWR);
//     if (ret != RT_EOK) rt_kprintf("Failed to open %s device!\n", Bright_Timer);

//     tm.sec = 0;
//     tm.usec = 1000;               //1ms > 1KHZ
//     rt_device_set_rx_indicate(Hrtimer0_dev, Hrtimer0_cb);

//     ret = rt_device_control(Hrtimer0_dev, HWTIMER_CTRL_MODE_SET, &mode);
//     if (ret != RT_EOK) rt_kprintf("Failed to set mode! ret is %d\n", ret);

//     if (!rt_device_write(Hrtimer0_dev, 0, &tm, sizeof(tm))) {
//         rt_kprintf("set timeout value failed\n");
//     }
    
//     return ret;
// }

// void pwm_set_duty(rt_uint8_t duty)
// {
//     // 更新占空比参数
//     pwm_duty = (duty > 100) ? 100 : duty;
//     high_time_ns = (period_ns * pwm_duty) / 100;
//     low_time_ns = period_ns - high_time_ns;
// }
// #endif

// /* 发送数据帧 */
// static void send_protocol_frame(ProtocolFrame *frame) {
//     RawFrame raw_frame;
//     if (protocol_build_frame(frame, &raw_frame) == RT_EOK) {
//         rt_device_write(uart_dev, 0, raw_frame.raw, raw_frame.length);
//         rt_kprintf("Frame send: op=0x%02X, len=%d\n", frame->op, raw_frame.length);
//     } else {
//         rt_kprintf("Failed to build frame!\n");
//     }
// }

// // UI线程发送事件上报
// void report_ui_event(uint8_t ctrl_id, uint8_t event_type, uint8_t value) {
//     ProtocolFrame frame = {
//         .op = UI_REPORT,     // 使用写UI操作
//         .type = ARC,           // UI类型
//         .id = ctrl_id,         // ID=控件ID
//         .attribute = event_type, // 属性=事件类型
//         .data = &value,        // 数据=事件值
//         .data_len = 1
//     };
//     send_protocol_frame(&frame);
// }

// /* 打开串口设备 */
// static int open_uart_device(void) {
//     /* 查找串口设备 */
//     uart_dev = rt_device_find(COM_UART_DEVICE);
//     if (!uart_dev) {
//         rt_kprintf("UART device %s not found!\n", COM_UART_DEVICE);
//         return -RT_ERROR;
//     }
    
//     /* 以中断接收及轮询发送模式打开串口设备 */
//     rt_err_t err = rt_device_open(uart_dev, RT_DEVICE_OFLAG_RDWR | RT_DEVICE_FLAG_INT_RX);
//     if (err != RT_EOK) {
//         rt_kprintf("Failed to open UART device! Error: %d\n", err);
//         return err;
//     }
    
//     /* 配置串口参数 */
//     struct serial_configure config = RT_SERIAL_CONFIG_DEFAULT;
//     config.baud_rate = COM_UART_BAUD_RATE;
//     config.data_bits = DATA_BITS_8;
//     config.stop_bits = STOP_BITS_1;
//     config.parity = PARITY_NONE;
//     config.bufsz = COM_UART_BUFFER_SIZE;
    
//     rt_device_control(uart_dev, RT_DEVICE_CTRL_CONFIG, &config);
    
//     /* 设置接收回调函数 */
//     rt_device_set_rx_indicate(uart_dev, uart_rx_ind);
    
//     rt_kprintf("UART device %s opened successfully!\n", COM_UART_DEVICE);
//     return RT_EOK;
// }

// /* 处理UI数据请求 */
// static void handle_ui_request(ProtocolFrame *frame) {
//     // 实际项目中应通过消息队列向UI线程请求数据
//     uint8_t response_value = 0; // 示例值
    
//     ProtocolFrame response = {
//         .op = UI_REPORT,
//         .type = frame->type,
//         .id = frame->id,
//         .attribute = frame->attribute,
//         .data = &response_value,
//         .data_len = 1
//     };
//     send_protocol_frame(&response);
// }

// /* 处理UI更新 */
// static void handle_ui_update(ProtocolFrame *frame) {
//     UIUpdateMsg msg = {
//         .type = frame->type,
//         .ctrl_id = frame->id,
//         .property = frame->attribute,
//         .value = frame->data
//     };
//     // 实际项目中应通过消息队列发送到UI线程
//     switch (msg.type)
//     {
//     case ARC:
//         rt_kprintf("msg.value=%d\n", msg.value);
//         TO_set_Arc(msg.ctrl_id, msg.property, msg.value);
//         break;
//     case BUTTON:
//         TO_set_Button(msg.ctrl_id, msg.property, msg.value);
//         /* code */
//         break;
//     case IMAGE:
//         TO_set_Image(msg.ctrl_id, msg.property, msg.value);
//         /* code */
//         break;
//     case LIST:
//         // lv_list_add_text(msg.ctrl_id, msg.value);
//         /* code code code code!!!*/
//         break;
//     case LABEL:
//         //lv_label_set_text(msg.ctrl_id, msg.value);
//         /* code */
//         break;
//     case CONTAINER:
//         /* code */
//         break;
//     case PANEL:
//         /* code */
//         break;
//     case SPAN:
//         // lv_span_set_text(msg.ctrl_id, msg.value);
//         /* code */
//         break;
//     case TAB:
//         /* code */
//         break;
//     case TABVIEW:
//         // lv_tabview_add_tab(msg.ctrl_id, msg.value);
//         /* code */
//         break;
//     case CALENDER:
//         // lv_calendar_set_today_date(msg.ctrl_id, msg.value);
//         /* code */
//         break;
//     case CHECKBOX:
//         // lv_checkbox_set_text(msg.ctrl_id, msg.value);
//         // lv_obj_has_state(msg.ctrl_id, LV_STATE_CHECKED);
//         /* code */
//         break;
//     case DROPDOWN:
//         // lv_dropdown_set_selected(msg.ctrl_id, msg.value);
//         /* code */
//         break;
//     case KEYBOARD:
//         // lv_obj_remove_flag(msg.ctrl_id, msg.value);
//         /* code */
//         break;
//     case ROLLER:
//         // lv_roller_set_selected(msg.ctrl_id, msg.value);
//         /* code */
//         break;
//     case SPINBOX:
//         // lv_roller_set_value(msg.ctrl_id, msg.value);
//         /* code */
//         break;
//     case SILDER:
//         rt_kprintf("msg.value=%d\n", msg.value);
//         TO_set_Slider(msg.ctrl_id, msg.property, msg.value);
//         break;
//     case SWITCH1:
//         // lv_obj_add_flag(msg.ctrl_id, msg.value);
//         /* code */
//         break;
//     case BAR:
//         // lv_bar_set_value(msg.ctrl_id, msg.value);
//         /* code */
//         break;
//     case CHART:
//     // ???
//         /* code */
//         break;
//     case CANVAS:
//         // lv_obj_remove_flag(msg.ctrl_id, msg.value);
//         /* code */
//         break;
//     case LED:
//         // lv_led_set_bright(msg.ctrl_id, msg.value);
//         /* code */
//         break;
//     case LINE:
//         // NULL
//         /* code */
//         break;
//     case SPINNER:
//         /* code */
//         break;
//     default:
//         break;
//     }
    
// }

// /* 处理系统配置 */
// static void handle_system_config(ProtocolFrame *frame) {
//     switch (frame->op) {
//         case OP_WRITE_VAR:
//             // 系统变量更新处理
//             break;
            
//         case OP_WRITE_PERIPH:
//             switch (frame->type) {
//                 case 0:
//                     pwm_set_duty(frame->data[0]);
//                     break;
//                 case 1:
                    
//                     break;
//             }
//             break;
//     }
// }

// /* 通讯线程入口函数 */
// static void com_thread_entry(void *parameter) {
//     rt_kprintf("Communication thread started!\n");
//     uint8_t rx_buffer[PROTOCOL_MAX_FRAME_LEN];
//     uint16_t rx_len = 0;
//     ProtocolFrame parsed_frame;

//     Init_Buzzer();
//     /* 打开串口设备 */
//     if (open_uart_device() != RT_EOK) {
//         rt_kprintf("Failed to open UART device! Thread exiting.\n");
//         return;
//     }
//     rt_sem_init(&rx_sem, "rx_sem", 0, RT_IPC_FLAG_FIFO);

//     char* testbuf="hello rk-instruction";
//     ProtocolFrame frame = {
//         .op = UI_REPORT,    // 使用写UI操作
//         .type = LABEL,      // 类型=事件类型
//         .id = 0xF1,             // ID=控件ID
//         .attribute = 0x02,      // 属性=事件类型
//         .data = testbuf,        // 数据=事件值
//         .data_len = strlen(testbuf)
//     };
//     send_protocol_frame(&frame); // 发送初始测试
//     /* 主循环 */
//     while (1) {
//         /* 等待串口数据 */
//         if (rt_sem_take(&rx_sem, RT_WAITING_FOREVER) == RT_EOK) {
//             /* 读取并处理数据 */
//             uint16_t size = rt_device_read(uart_dev, 0, rx_buffer + rx_len, MIN((sizeof(rx_buffer) - rx_len), PROTOCOL_MAX_FRAME_LEN));
//             if (size > 0) {
//                 rt_kprintf("Rece %d bytes\n", size);
//                 // for (size_t i = 0; i < size; i++)
//                 // {
//                 //     rt_kprintf("%02x ", rx_buffer[rx_len + i]);
//                 // }
//                 // rt_kprintf("\n");
//                 rx_len += size;
//                 if (protocol_parse_frame(rx_buffer, rx_len, &parsed_frame) == RT_EOK) {

//                     rt_kprintf("Parsed frame: op=0x%02X, type=0x%02X, id=0x%02X, attr=0x%02X, data_len=%d\n",
//                                parsed_frame.op, parsed_frame.type, parsed_frame.id, parsed_frame.attribute, parsed_frame.data_len);
//                     if(parsed_frame.data_len > 0) {
//                         rt_kprintf("Data: ");
//                         for (uint16_t i = 0; i < parsed_frame.data_len; i++) {
//                             rt_kprintf("%02X ", parsed_frame.data[i]);
//                         }
//                         rt_kprintf("\n");
//                     }

//                     /* 根据操作类型处理 */
//                     switch (parsed_frame.op) {
//                         case OP_READ_UI:
//                             rt_kprintf("OP_READ_UI");
//                             handle_ui_request(&parsed_frame);
//                             break;
//                         case OP_WRITE_UI:
//                             rt_kprintf("OP_WRITE_UI");
//                             handle_ui_update(&parsed_frame);
//                             break;
//                         case OP_READ_PERIPH:
//                             rt_kprintf("OP_READ_PERIPH");
//                             handle_system_config(&parsed_frame);
//                             break;
//                         case OP_WRITE_PERIPH:
//                             rt_kprintf("OP_WRITE_PERIPH");
//                             handle_system_config(&parsed_frame);
//                             break;
//                         case OP_READ_VAR:
//                             rt_kprintf("OP_READ_VAR");
//                             handle_system_config(&parsed_frame);
//                             break;
//                         case OP_WRITE_VAR:
//                             rt_kprintf("OP_WRITE_VAR");
//                             handle_system_config(&parsed_frame);
//                             break;
//                         default:
//                             rt_kprintf("ERRO OP:%02X\n", parsed_frame.op);
//                             break;
//                     }
//                     /* 清理已处理数据 */
//                     memset(rx_buffer, 0, rx_len);
//                     rx_len = 0;
//                 }else{
//                     rt_kprintf("CRC error! Discarding data.\n");
//                     rx_len = 0; // 丢弃无效数据
//                 }
//             }
//         }
//     }
//     rt_sem_detach(&rx_sem);
// }

// /* 初始化通讯线程 */
// int com_thread_init(void) {
//     /* 创建线程 */
//     com_thread = rt_thread_create("com_thread",
//                                 com_thread_entry,
//                                 RT_NULL,
//                                 COM_THREAD_STACK_SIZE,
//                                 COM_THREAD_PRIORITY,
//                                 COM_THREAD_TIMESLICE);
    
//     if (com_thread) {
//         rt_thread_startup(com_thread);
//         rt_kprintf("Communication thread created successfully!\n");
//         return RT_EOK;
//     }
//     rt_kprintf("Failed to create communication thread!\n");
//     return -RT_ERROR;
// }

// /* 模块初始化函数 */
// INIT_APP_EXPORT(com_thread_init);
