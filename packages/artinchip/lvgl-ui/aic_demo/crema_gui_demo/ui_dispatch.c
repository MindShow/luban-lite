/**
* Copyright (C) 2022-2023 RockEnergy Technology
* NULL
* Authors:wei_Fang <fanghm@rockenergy.cn>
* creat time:2025/07/21 13:42:08
*/
#include "ui_dispatch.h"
#include "protocol_parser.h"
#include "UI_port.h"
#include <string.h>

#define COM_UART_DEVICE      RK_UART_ID

static struct rt_messagequeue ui_mq;
static uint8_t ui_mq_buf[UI_MSG_QUEUE_SIZE * UI_MSG_SIZE];


rt_err_t ui_dispatch_send(const UIUpdateMsg *msg)
{
    return rt_mq_send(&ui_mq, msg, sizeof(UIUpdateMsg));
}

static void ui_dispatch_thread(void *parameter)
{
    UIUpdateMsg msg;

    while (1)
    {
        if (rt_mq_recv(&ui_mq, &msg, sizeof(msg), RT_WAITING_FOREVER) == RT_EOK)
        {
            switch (msg.data_type)
            {
                case ARC:
                    rt_kprintf("ARC update: ctrl_id=%d, property=%d, value=%d\n",
                               msg.ctrl_id, msg.property_id, msg.data.int_value);
                    TO_set_Arc(&msg);
                    break;

                case BUTTON:
                    rt_kprintf("BUTTON update: ctrl_id=%d, property=%d, ABLE=%d V%d\n",
                               msg.ctrl_id, msg.property_id, msg.data.bytes[0], msg.data.bytes[1]);
                    TO_set_Button(&msg);
                    break;

                case IMAGE:
                    rt_kprintf("IMAGE update: ctrl_id=%d, property=%d, value=%d\n",
                               msg.ctrl_id, msg.property_id, msg.data.int_value);
                    // TO_set_Lable(msg.ctrl_id, msg.property_id, (uint8_t *)msg.data.text);
                    break;

                case LIST:
                    rt_kprintf("LIST update: ctrl_id=%d, property=%d, value=%d\n",
                               msg.ctrl_id, msg.property_id, msg.data.int_value);
                    TO_set_List(msg.ctrl_id, msg.property_id, msg.data.bytes);
                    break;
                
                case LABEL:
                    rt_kprintf("LIST update: ctrl_id=%d, property=%d, value=%d\n",
                               msg.ctrl_id, msg.property_id, msg.data.int_value);
                    TO_set_Lable(&msg);
                    break;
                
                case CONTAINER:
                    rt_kprintf("LIST update: ctrl_id=%d, property=%d, value=%d\n",
                               msg.ctrl_id, msg.property_id, msg.data.int_value);
                    TO_set_Container(msg.ctrl_id, msg.property_id, msg.data.bytes);
                    break;
                
                case PANEL:
                    rt_kprintf("LIST update: ctrl_id=%d, property=%d, value=%d\n",
                               msg.ctrl_id, msg.property_id, msg.data.int_value);
                    TO_set_Panel(msg.ctrl_id, msg.property_id, msg.data.bytes);
                    break;
                
                case SPAN:
                    rt_kprintf("LIST update: ctrl_id=%d, property=%d, value=%d\n",
                               msg.ctrl_id, msg.property_id, msg.data.int_value);
                    TO_set_Span(msg.ctrl_id, msg.property_id, msg.data.bytes);
                    break;

                case TAB:
                    rt_kprintf("LIST update: ctrl_id=%d, property=%d, value=%d\n",
                               msg.ctrl_id, msg.property_id, msg.data.int_value);
                    TO_set_Tab(msg.ctrl_id, msg.property_id, msg.data.bytes);
                    break;

                case TABVIEW:
                    rt_kprintf("LIST update: ctrl_id=%d, property=%d, value=%d\n",
                               msg.ctrl_id, msg.property_id, msg.data.int_value);
                    TO_set_Tabview(msg.ctrl_id, msg.property_id, msg.data.bytes);
                    break;
                
                case TEXTAREA:
                    rt_kprintf("LIST update: ctrl_id=%d, property=%d, value=%d\n",
                               msg.ctrl_id, msg.property_id, msg.data.int_value);
                    TO_set_Textarea(msg.ctrl_id, msg.property_id, msg.data.bytes);
                    break;
                
                case CALENDER:
                    rt_kprintf("LIST update: ctrl_id=%d, property=%d, value=%d\n",
                               msg.ctrl_id, msg.property_id, msg.data.int_value);
                    TO_set_Calendar(msg.ctrl_id, msg.property_id, msg.data.bytes);
                    break;

                case CHECKBOX:
                    rt_kprintf("LIST update: ctrl_id=%d, property=%d, value=%d\n",
                               msg.ctrl_id, msg.property_id, msg.data.int_value);
                    TO_set_Checkbox(msg.ctrl_id, msg.property_id, msg.data.bytes);
                    break;

                case DROPDOWN:
                    rt_kprintf("LIST update: ctrl_id=%d, property=%d, value=%d\n",
                               msg.ctrl_id, msg.property_id, msg.data.int_value);
                    TO_set_Dropdown(msg.ctrl_id, msg.property_id, msg.data.bytes);
                    break;
                
                case KEYBOARD:
                    rt_kprintf("LIST update: ctrl_id=%d, property=%d, value=%d\n",
                               msg.ctrl_id, msg.property_id, msg.data.int_value);
                    TO_set_Keyboard(msg.ctrl_id, msg.property_id, msg.data.bytes);
                    break;
                
                case ROLLER:
                    rt_kprintf("LIST update: ctrl_id=%d, property=%d, value=%d\n",
                               msg.ctrl_id, msg.property_id, msg.data.int_value);
                    TO_set_Roller(&msg);
                    break;

                case SPINBOX:
                    rt_kprintf("LIST update: ctrl_id=%d, property=%d, value=%d\n",
                               msg.ctrl_id, msg.property_id, msg.data.int_value);
                    TO_set_Spinbox(msg.ctrl_id, msg.property_id, msg.data.bytes);
                    break;

                case SILDER:
                    rt_kprintf("LIST update: ctrl_id=%d, property=%d, value=%d\n",
                               msg.ctrl_id, msg.property_id, msg.data.int_value);
                    TO_set_Slider(&msg);
                    break;
                
                case SWITCH1:
                    rt_kprintf("LIST update: ctrl_id=%d, property=%d, value=%d\n",
                               msg.ctrl_id, msg.property_id, msg.data.int_value);
                    TO_set_Switch(msg.ctrl_id, msg.property_id, msg.data.bytes);
                    break;

                case BAR:
                    rt_kprintf("LIST update: ctrl_id=%d, property=%d, value=%d\n",
                               msg.ctrl_id, msg.property_id, msg.data.int_value);
                    TO_set_Bar(&msg);
                    break;

                case CHART:
                    rt_kprintf("LIST update: ctrl_id=%d, property=%d, value=%d\n",
                               msg.ctrl_id, msg.property_id, msg.data.int_value);
                    TO_set_Chart(msg.ctrl_id, msg.property_id, msg.data.bytes);
                    break;

                case CANVAS:
                    rt_kprintf("SILDER update: ctrl_id=%d, property=%d, value=%d\n",
                               msg.ctrl_id, msg.property_id, msg.data.int_value);
                    TO_set_Canvas(msg.ctrl_id, msg.property_id, (uint8_t *)&msg.data.int_value);
                    break;

                case LED:
                    rt_kprintf("ROLLER update: ctrl_id=%d, property=%d, value=%d\n",
                               msg.ctrl_id, msg.property_id, msg.data.int_value);
                    TO_set_LED(msg.ctrl_id, msg.property_id, (uint8_t *)&msg.data.int_value);
                
                case LINE:
                    rt_kprintf("LIST update: ctrl_id=%d, property=%d, value=%d\n",
                               msg.ctrl_id, msg.property_id, msg.data.int_value);
                    
                    break;

                case SPINNER:
                    rt_kprintf("LIST update: ctrl_id=%d, property=%d, value=%d\n",
                               msg.ctrl_id, msg.property_id, msg.data.int_value);
                    TO_set_Spinner(msg.ctrl_id, msg.property_id, msg.data.bytes);
                    break;

                default:
                    rt_kprintf("Unknown UI data type: %d\n", msg.data_type);
                    break;
            }
        }
    }
}

int ui_dispatch_init(void)
{
    rt_mq_init(&ui_mq, "ui_mq",
               ui_mq_buf, UI_MSG_SIZE,
               sizeof(ui_mq_buf),
               RT_IPC_FLAG_FIFO);

    rt_thread_t tid = rt_thread_create("ui_disp",
                                       ui_dispatch_thread,
                                       RT_NULL,
                                       2048, 23, 10);
    if (tid)
        rt_thread_startup(tid);

    return 0;
}
INIT_APP_EXPORT(ui_dispatch_init);
