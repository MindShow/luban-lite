/**
* Copyright (C) 2022-2023 RockEnergy Technology
* NULL
* Authors:wei_Fang <fanghm@rockenergy.cn>
* creat time:2025/07/21 13:20:36
*/
#include "com_thread1.h"
#include "UI_port.h"
#include "ui_dispatch.h"
#include <string.h>

#define COM_UART_DEVICE      RK_UART_ID
#define COM_UART_BAUD_RATE   115200
#define COM_UART_BUFFER_SIZE 256
#define UART_RINGBUF_SIZE    256

#define UART_MB_SIZE  16    // 可缓存16个消息
rt_mailbox_t uart_mb;       // 创建邮箱（线程安全的消息队列）

static uint8_t uart_send_rbuf[128];
static uint8_t send_index = 0;

static rt_thread_t recv_thread = RT_NULL;
static rt_thread_t send_thread = RT_NULL;

ProtocolFrame frame_list[5];
static uint8_t frame_index = 0;

static struct rt_ringbuffer uart_ring;
static uint8_t uart_ring_buf[UART_RINGBUF_SIZE];
static struct rt_semaphore rx_sem;
static rt_device_t uart_dev = RT_NULL;

static rt_err_t uart_rx_ind(rt_device_t dev, rt_size_t size)
{
    uint8_t tmp_buf[64];
    rt_size_t rlen = rt_device_read(dev, 0, tmp_buf, sizeof(tmp_buf));
    // rt_kprintf("RX:%db\n", rlen);
    if (rlen > 0)
    {
        rt_ringbuffer_put(&uart_ring, tmp_buf, rlen);
        rt_sem_release(&rx_sem);
    }
    return RT_EOK;
}

rt_err_t ui_event_report(uint8_t ctrl_id, uint8_t event_code, uint8_t param_data, uint8_t param_len)
{
    if (frame_index >= 5)  // 留出event_code和ID
        return -RT_EFULL;

    ProtocolFrame *f = &frame_list[frame_index];
    f->op = OP_RESP_UI;
    f->target_type = 0x01;
    f->target_id = ctrl_id;
    f->attribute = PROP_EVENT;
    f->data_len = param_len;
    f->data[0] = event_code;
    f->data[1] = param_data;

    frame_index = (frame_index + 1) % 5;
    send_index++;

    return RT_EOK;
}

static int open_uart_device(void)
{
    uart_dev = rt_device_find(COM_UART_DEVICE);
    if (!uart_dev)
    {
        rt_kprintf("UART %s not found!\n", COM_UART_DEVICE);
        return -RT_ERROR;
    }

    rt_err_t err = rt_device_open(uart_dev, RT_DEVICE_OFLAG_RDWR | RT_DEVICE_FLAG_INT_RX);
    if (err != RT_EOK)
    {
        rt_kprintf("Failed to open UART! Error: %d\n", err);
        return err;
    }

    struct serial_configure config = RT_SERIAL_CONFIG_DEFAULT;
    config.baud_rate = COM_UART_BAUD_RATE;
    config.bufsz = COM_UART_BUFFER_SIZE;
    rt_device_control(uart_dev, RT_DEVICE_CTRL_CONFIG, &config);
    rt_device_set_rx_indicate(uart_dev, uart_rx_ind);

    rt_kprintf("UART %s opened.\n", COM_UART_DEVICE);
    return RT_EOK;
}

static void send_protocol_frame(ProtocolFrame *frame)
{
    uint8_t out_buf[128];
    uint16_t out_len;
    if (protocol_build_frame(frame, out_buf, &out_len) == RT_EOK)
    {
        rt_device_write(uart_dev, 0, out_buf, out_len);
    }
}

static void handle_ui_update(ProtocolFrame *frame)
{
    UIUpdateMsg msg = {
        .ctrl_id = frame->target_id,
        .property_id = frame->attribute,
        .data_type = frame->target_type,
        .data_len = frame->data_len
    };
    rt_kprintf("UI update: ctrl_id=0x%x, property=0x%x, target_type=0x%x data_len=%d\n",
               msg.ctrl_id, msg.property_id, msg.data_type, msg.data_len);
    switch (frame->attribute)
    {
    case PROP_VISIBLE:
    case PROP_ENABLE:
    case PROP_VALUE:
    case PROP_OPACITY:
    case PROP_EVENT:
    case PROP_COLOR_BG:
    case PROP_COLOR_TEXT:
        msg.data.int_value = frame->data[0];
        break;
    
    case PROP_STATE:
    case PROP_FLAG:
    case PROP_POSITION:
    case PROP_SIZE:
        msg.data.bytes[0] = frame->data[0];
        msg.data.bytes[1] = frame->data[1]; 
        break;

    case PROP_TEXT:
        memcpy(msg.data.text, frame->data, frame->data_len);
        msg.data.text[frame->data_len] = '\0';
        break;

    default:
        memcpy(msg.data.bytes, frame->data, frame->data_len);
        break;
    }

    if (ui_dispatch_send(&msg) != RT_EOK)
    {
        rt_kprintf("UI msg send failed!\n");
    }
}

static void handle_received_frame(ProtocolFrame *frame)
{
    switch (frame->op)
    {
    case OP_WRITE_UI:
        rt_kprintf("Received UI update: ctrl_id=%d, attr=%d, data_len=%d\n",
                   frame->target_id, frame->attribute, frame->data_len);
        handle_ui_update(frame);
        break;
    case OP_READ_UI:
        rt_kprintf("Received UI read request: ctrl_id=%d, attr=%d\n",
                   frame->target_id, frame->attribute);

        break;
    default:
        rt_kprintf("Unhandled op: 0x%02X\n", frame->op);
        break;
    }
}

static void com_recv_thread(void *parameter)
{
    rt_ringbuffer_init(&uart_ring, uart_ring_buf, UART_RINGBUF_SIZE);
    rt_sem_init(&rx_sem, "rx_sem", 0, RT_IPC_FLAG_FIFO);
    rt_kprintf("UART RX thread started.\n");
    if (open_uart_device() != RT_EOK)
    {
        rt_kprintf("UART open failed, thread exit.\n");
        return;
    }

    uint8_t temp_buf[64];
    uint8_t parse_buf[128];
    uint16_t parse_len = 0;

    ProtocolFrame frame;
    uint16_t consumed;

    while (1)
    {
        if (rt_sem_take(&rx_sem, RT_WAITING_FOREVER) == RT_EOK)
        {
            rt_size_t rlen = rt_ringbuffer_get(&uart_ring, temp_buf, sizeof(temp_buf));
            if (rlen > 0)
            {
                if (parse_len + rlen > sizeof(parse_buf))
                {
                    rt_kprintf("Parse buffer overflow.\n");
                    parse_len = 0;
                    continue;
                }

                memcpy(parse_buf + parse_len, temp_buf, rlen);
                parse_len += rlen;

                rt_err_t result = protocol_parse_frame(parse_buf, parse_len, &frame, &consumed);
                if (result == RT_EOK)
                {
                    handle_received_frame(&frame);
                    memmove(parse_buf, parse_buf + consumed, parse_len - consumed);
                    parse_len -= consumed;
                }else{
                    rt_kprintf("[protocol ERRO]\n");
                    memmove(parse_buf, parse_buf + consumed, parse_len - consumed);
                    parse_len -= consumed;
                }
            }
        }
    }
}

static void com_send_thread(void *parameter)
{
    uint8_t out_buf[128];
    uint16_t out_len;

    while (1) {
        if(send_index){
            uint8_t index;
            rt_kprintf("send_thread: index=%d send_index=%d\n", frame_index, send_index);
            if(frame_index == 0) index = 5;
            else index = --frame_index;
            if (protocol_build_frame(&frame_list[index], out_buf, &out_len) != RT_EOK){
            rt_kprintf("Failed to build protocol frame\n");
            return -RT_ERROR;
            }
            
            rt_device_write(uart_dev, 0, out_buf, out_len);
            send_index--;
        }
        rt_thread_mdelay(30);  // 每100ms发送一次
    }

}

int com_thread_init(void)
{
    recv_thread = rt_thread_create("recv_thread",
                                       com_recv_thread,
                                       RT_NULL,
                                       1024, 21, 10);
    if(recv_thread != RT_NULL)
        rt_thread_startup(recv_thread);

    send_thread = rt_thread_create("send_thread",
                                       com_send_thread,
                                       RT_NULL,
                                       1024, 23, 10);
    if(send_thread != RT_NULL)
        rt_thread_startup(send_thread);
    uart_mb = rt_mb_create("uart_mb", UART_MB_SIZE, RT_IPC_FLAG_FIFO);

    return -RT_ERROR;
}

INIT_APP_EXPORT(com_thread_init);

