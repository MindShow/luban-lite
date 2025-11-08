#include "touch_input.h"
#include "gfx_utils/graphic_log.h"
#include "graphic_config.h"


#define FB_WIDTH  HORIZONTAL_RESOLUTION
#define FB_HEIGHT VERTICAL_RESOLUTION

#define THREAD_PRIORITY   10
#define THREAD_STACK_SIZE 4096
#define THREAD_TIMESLICE  15

static rt_thread_t  touch_thread = RT_NULL;
static rt_sem_t     touch_sem = RT_NULL;
static rt_device_t  dev = RT_NULL;
static struct rt_touch_data *read_data;
static struct rt_touch_info info;

static uint8_t last_state = RT_TOUCH_EVENT_NONE;
static rt_int16_t last_x = 0;
static rt_int16_t last_y = 0;

void aic_touch_inputevent_cb(rt_int16_t x, rt_int16_t y, rt_uint8_t state)
{
    // rt_kprintf("###### aic_touch_inputevent_cb touch x: %d, y: %d, state: %d\n", x, y, state);
    switch (state)
    {
    case RT_TOUCH_EVENT_UP:
        last_state = RT_TOUCH_EVENT_UP;
        break;
    case RT_TOUCH_EVENT_MOVE:
    case RT_TOUCH_EVENT_DOWN:
        last_x = x;
        last_y = y;
        last_state = RT_TOUCH_EVENT_DOWN;
        break;
#ifdef AIC_MONKEY_TEST
    case RT_TOUCH_MONKEY_TEST:
        last_x = x;
        last_y = y;
        last_state = RT_TOUCH_EVENT_DOWN;
        break;
#endif
    }
}

namespace OHOS
{

#ifdef AIC_TOUCH_PANEL_GT911
static void touch_panel_gt911_read_info(void)
{
    void *id;
    id = rt_malloc(sizeof(rt_uint8_t) * 8);
    rt_device_control(dev, RT_TOUCH_CTRL_GET_ID, id);
    rt_uint8_t * read_id = (rt_uint8_t *)id;
    rt_kprintf("id = GT%d%d%d \n", read_id[0] - '0', read_id[1] - '0', read_id[2] - '0');

    /* if possible you can set your x y coordinate */
    //rt_device_control(dev, RT_TOUCH_CTRL_SET_X_RANGE, &x);
    //rt_device_control(dev, RT_TOUCH_CTRL_SET_Y_RANGE, &y);
    rt_device_control(dev, RT_TOUCH_CTRL_GET_INFO, id);
    rt_kprintf("range_x = %d \n", (*(struct rt_touch_info*)id).range_x);
    rt_kprintf("range_y = %d \n", (*(struct rt_touch_info*)id).range_y);
    rt_kprintf("point_num = %d \n", (*(struct rt_touch_info*)id).point_num);
    rt_free(id);
}
#endif

static rt_err_t rx_callback(rt_device_t dev, rt_size_t size)
{
    if (touch_sem)
        rt_sem_release(touch_sem);
    rt_device_control(dev, RT_TOUCH_CTRL_DISABLE_INT, RT_NULL);
#ifdef AIC_PM_DEMO
    extern struct rt_event pm_event;
    rt_event_send(&pm_event, 2);
#endif
    return 0;
}

static void TouchInput::touch_entry(void *parameter) /* touch panel control entry */
{
    // ZX_DEBUG_INFO("~~~~~~~~~~~~~~~ touch_entry");
#ifdef AIC_USING_RTP /* by default, only one point is supported */
    info.point_num = 1;
#else
    rt_device_control(dev, RT_TOUCH_CTRL_GET_INFO, &info);
#endif
    // ZX_DEBUG_INFO(" touch_entry point_num: %u", info.point_num);

    read_data = (struct rt_touch_data *)rt_malloc(sizeof(struct rt_touch_data) * info.point_num);

    while (1)
    {
        rt_sem_take(touch_sem, RT_WAITING_FOREVER);
        int num = rt_device_read(dev, 0, read_data, info.point_num);
        // ZX_DEBUG_INFO(" @@@@@@ rt_device_read end num: %u", num);
        if (num > 0)
        {
            for (rt_uint8_t i = 0; i < num; i++)
            {
                // ZX_DEBUG_INFO(" touch_entry read_data[%u].event: %u", i, read_data[i].event);
                if (read_data[i].event == RT_TOUCH_EVENT_DOWN
                        || read_data[i].event == RT_TOUCH_EVENT_UP
                        || read_data[i].event == RT_TOUCH_EVENT_MOVE)
                {
                    rt_uint16_t  u16X, u16Y;
#ifdef AIC_USING_RTP
#if AIC_RTP_RECALIBRATE_ENABLE
                    if (rtp_is_recalibrate_started()) {
                        rtp_store_recalibrate_data(dev, read_data);
                        if (rtp_is_recalibrate_all_data_stored()) {
                            rtp_update_recalibrate();
                        }
                    }
#endif
                    rtp_check_event_type(read_data[i].event, read_data[i].pressure);
                    extern void lv_convert_adc_to_coord(rt_device_t rtp_dev, struct rt_touch_data *data);
                    lv_convert_adc_to_coord(dev, &read_data[i]);
#endif
                    u16X = read_data[i].x_coordinate;
                    u16Y = read_data[i].y_coordinate;

                    // rt_kprintf("[%d] %d %d\n", read_data[i].event, u16X, u16Y);
                    aic_touch_inputevent_cb(u16X, u16Y, read_data[i].event);
                }
            }
        }
        //aicos_msleep(10);
        rt_device_control(dev, RT_TOUCH_CTRL_ENABLE_INT, RT_NULL);
    }
}

static int touch_run(const char *name, rt_uint16_t x, rt_uint16_t y)
{
    dev = rt_device_find(name);
    if (dev == RT_NULL)
    {
        rt_kprintf("can't find device:%s\n", name);
        return -1;
    }

#ifdef AIC_LVGL_USB_OSD_DEMO
    rt_device_close(dev);
#endif
    if (rt_device_open(dev, RT_DEVICE_FLAG_INT_RX) != RT_EOK)
    {
        rt_kprintf("Failed to open dev %s\n", name);
        return -1;
    }
    rt_kprintf("success to open dev %s\n", name);
#ifdef AIC_USING_RTP
#ifdef RT_TOUCH_PIN_IRQ
    rt_kprintf("Using RTP requires turning off RT_TOUCH_PIN_IRQ\n");
    return -1;
#endif
    extern void lv_rtp_calibrate(rt_device_t rtp_dev, int fb_width, int fb_height);
    lv_rtp_calibrate(dev, x, y);
#endif

#ifdef AIC_TOUCH_PANEL_GT911
    touch_panel_gt911_read_info();
#endif

    touch_sem = rt_sem_create("touch_sem", 0, RT_IPC_FLAG_FIFO);
    if (touch_sem == RT_NULL)
    {
        rt_kprintf("create touch semaphore failed.\n");
        return -1;
    }

#ifndef AIC_LVGL_USB_OSD_DEMO
    rt_device_set_rx_indicate(dev, rx_callback);
#endif
    touch_thread = rt_thread_create("touch",
                                     TouchInput::touch_entry,
                                     RT_NULL,
                                     THREAD_STACK_SIZE,
                                     THREAD_PRIORITY,
                                     THREAD_TIMESLICE);

    if (touch_thread != RT_NULL) {
        rt_thread_startup(touch_thread);
        // ZX_DEBUG_INFO("success touch_thread startup end");
    }
        
    return 0;
}

static pthread_mutex_t TouchInput::mutex_ = PTHREAD_MUTEX_INITIALIZER;
static TouchInput *TouchInput::instance_ = nullptr;

void TouchInput::Init()
{
    touch_run(AIC_TOUCH_PANEL_NAME, FB_WIDTH, FB_HEIGHT);
}

TouchInput *TouchInput::GetInstance()
{
    if (TouchInput::instance_ == nullptr) {
        pthread_mutex_lock(&TouchInput::mutex_);
        if (TouchInput::instance_ == nullptr) {
            TouchInput::instance_ = new TouchInput();
        }
        pthread_mutex_unlock(&TouchInput::mutex_);
    }
    return TouchInput::instance_;
}

bool TouchInput::IsValidTouchMsg(struct touch_message *msg)
{
    if (msg->x >= FB_WIDTH || msg->y >= FB_HEIGHT)
        return false;

    if (msg->event != RT_TOUCH_EVENT_UP && msg->event != RT_TOUCH_EVENT_DOWN && msg->event != RT_TOUCH_EVENT_MOVE)
        return false;

    return true;
}

bool TouchInput::Read(DeviceData &data)
{
    msg.x = last_x;
    msg.y = last_y;
    msg.event = last_state;

    if (last_state == RT_TOUCH_EVENT_NONE) {
        return false; //表示当前空闲，继续调用Read，设备初始化状态
    }

    if (!IsValidTouchMsg(&msg)) {
        // rt_kprintf("openharmony invalid touch message skipped\n");
        return true; // 继续尝试读下一个（重要！）
    }

    data.point.x = last_x;
    data.point.y = last_y;
    data.state = (last_state == RT_TOUCH_EVENT_DOWN) ? STATE_PRESS : STATE_RELEASE;

    // 更新内部状态
    // rt_kprintf("openharmony touch message data.state = %d touch [%d, %d]\n", data.state,  data.point.x,  data.point.y);
    return false; // 表示“还有更多事件，继续调用 Read()”
}


} // namespace OHOS