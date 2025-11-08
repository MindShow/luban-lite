#include "display_device.h"
#include "components/root_view.h"
#include "hilog_lite_adaptor.h"

#ifdef __cplusplus
extern "C" {
#endif

#include "mpp_fb.h"
#include "mpp_ge.h"
#ifdef __cplusplus
}
#endif
// #include "mpp_log.h"

static struct mpp_fb *g_fb = 0;
static struct mpp_ge *g_ge = NULL;
static struct aicfb_screeninfo info;

void *buf1 = NULL;
void *buf2 = NULL;

static int fb_size = 0;

#define FB_WIDTH  HORIZONTAL_RESOLUTION
#define FB_HEIGHT VERTICAL_RESOLUTION

/* -test- */ 
static uint32_t make_color(uint16_t cf, uint32_t rgb888)
{
    rt_kprintf("openharmony make_color cf: %u\n", cf);
    uint8_t r, g, b;

    r = (rgb888 >> 16) & 0xFF;
    g = (rgb888 >> 8) & 0xFF;
    b = (rgb888 >> 0) & 0xFF;

    switch (cf)
    {
    case RTGRAPHIC_PIXEL_FORMAT_RGB565:
        return ((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | (((b) & 0xF8) >> 3));
    case RTGRAPHIC_PIXEL_FORMAT_RGB666:
        return ((((r) & 0xFC) << 10) | (((g) & 0xFC) << 4) | (((b) & 0xFC) >> 2));
    case RTGRAPHIC_PIXEL_FORMAT_RGB888:
        return ((((r) & 0xFF) << 16) | (((g) & 0xFF) << 8) | ((b) & 0xFF));
    case RTGRAPHIC_PIXEL_FORMAT_ARGB888:
        return ((0xFFU << 24) | (((r) & 0xFF) << 16) | (((g) & 0xFF) << 8) | ((b) & 0xFF));
    default:
        return 0;
    }
}

static void fill_color(uint8_t *buf, uint32_t width, uint32_t height,
                       uint16_t cf, uint32_t ARGB8888)
{
    uint8_t pixel_size;

    if (RTGRAPHIC_PIXEL_FORMAT_RGB565 == cf)
    {
        pixel_size = 2;
    }
    else if (RTGRAPHIC_PIXEL_FORMAT_RGB888 == cf)
    {
        pixel_size = 3;
    }
    else if (RTGRAPHIC_PIXEL_FORMAT_ARGB888 == cf)
    {
        pixel_size = 4;
    }
    else
    {
        RT_ASSERT(0);
    }
    rt_kprintf("openharmony fill_color pixel_size: %u\n", pixel_size);
    uint32_t i, j, k, c;
    c = make_color(cf, ARGB8888);
    for (i = 0; i < height; i++)
    {
        for (j = 0; j < width; j++)
        {
            for (k = 0; k < pixel_size; k++)
            {
                *buf++ = (c >> (k << 3)) & 0xFF;
            }
        }
    }
}
/* --- */ 

static void display_cal_frame_rate()
{
#if DISP_SHOW_FPS == 1
    static int start_cal = 0;
    static int frame_cnt = 0;
    static u64 start_us, end_us;
    int interval = 1000 * 1000;
    int time_diff = 0;

    if (start_cal == 0) {
        start_cal = 1;
        start_us = (long)aic_get_time_us();
    }

    end_us = (long)aic_get_time_us();
    time_diff = (int)(end_us - start_us);
    if (time_diff >= interval) {
        frame_cnt = 0;
        start_cal = 0;
    } else {
        frame_cnt++;
    }
#else
    return;
#endif
    return;
}

static void fb_clean(void* ptr, int value, size_t num)
{
    memset(ptr, value, num);
    aicos_dcache_clean_invalid_range(ptr, num);
}

namespace OHOS
{

static pthread_mutex_t DisplayDevice::mutex_ = PTHREAD_MUTEX_INITIALIZER;
static DisplayDevice *DisplayDevice::instance_ = nullptr;

extern "C" {
void FbdevInit()
{
    int result;
    g_fb = mpp_fb_open();
    if (!g_fb) {
        LOG_E("can't find aic framebuffer device!\n");
#ifdef KERNEL_RTTHREAD
        rt_thread_suspend(rt_thread_self()); /* permanently suspended */
        rt_schedule();
#endif
    }

    result = mpp_fb_ioctl(g_fb, AICFB_GET_SCREENINFO, &info);

    rt_kprintf("openharmony mpp_fb_ioctl info width: %u, height: %u, stride: %u, smem_len: %u\n", info.width, info.height, info.stride, info.smem_len);

    if (result < 0) {
        LOG_E("get device fb info failed!\n");
#ifdef KERNEL_RTTHREAD
        rt_thread_suspend(rt_thread_self());
        rt_schedule();
#endif
    }

    fb_size = info.height * info.stride;

    fb_clean(info.framebuffer, 0, fb_size);

#ifdef AIC_PAN_DISPLAY
    fb_clean(info.framebuffer + info.smem_len, 0, fb_size);
#endif

    g_ge = mpp_ge_open();
    if (!g_ge) {
        LOG_E("ge open fail\n");
#ifdef KERNEL_RTTHREAD
        rt_thread_suspend(rt_thread_self());
        rt_schedule();
#endif
    }

    
#ifdef AIC_PAN_DISPLAY
    buf1 = (void *)(info.framebuffer + fb_size);
    buf2 = (void *)info.framebuffer;
#else
    buf1 = (void *)info.framebuffer;
    buf2 = NULL;
#endif
    rt_kprintf("openharmony GetFBBufferInfo end! buf1: %p\n", buf1);
}

}

void DisplayDevice::Init()
{
    FbdevInit();
    // memset(buf1, 0, fb_size);
}

DisplayDevice *DisplayDevice::GetInstance()
{
    if (DisplayDevice::instance_ == nullptr) {
        pthread_mutex_lock(&DisplayDevice::mutex_);
        if (DisplayDevice::instance_ == nullptr) {
            DisplayDevice::instance_ = new DisplayDevice();
        }
        pthread_mutex_unlock(&DisplayDevice::mutex_);
    }
    return DisplayDevice::instance_;
}

BufferInfo *DisplayDevice::GetFBBufferInfo()
{
    static BufferInfo bufferInfo;

    bufferInfo.rect = {0, 0, info.width - 1, info.height - 1};
    bufferInfo.mode = ARGB8888;
    bufferInfo.color = 0x44;
    bufferInfo.phyAddr = buf1;
    bufferInfo.virAddr = buf1;

    bufferInfo.stride = info.height * info.stride;
    bufferInfo.width = info.width;
    bufferInfo.height = info.height;
    this->fbAddr = buf1;
    return &bufferInfo;
}

void DisplayDevice::UpdateFBBuffer()
{
    BufferInfo *bufferInfo = DisplayDevice::GetInstance()->GetFBBufferInfo();
    if (this->fbAddr != bufferInfo->phyAddr) {
        OH_ADT_DEBUG("@@@@@@@@ UpdateFBBuffer");
        this->fbAddr = bufferInfo->phyAddr;
        RootView::GetInstance()->UpdateBufferInfo(bufferInfo);
    }
}

void DisplayDevice::Flush(const Rect& flushRect)
{
    // if (loop == 0) {fill_color((uint8_t *)buf1, FB_WIDTH, FB_HEIGHT, RTGRAPHIC_PIXEL_FORMAT_ARGB888, 0x00FF00);} 
    // if (loop == 1) {fill_color((uint8_t *)buf1, FB_WIDTH, FB_HEIGHT, RTGRAPHIC_PIXEL_FORMAT_ARGB888, 0x0000FF);} 
    // if (loop == 2) {fill_color((uint8_t *)buf1, FB_WIDTH, FB_HEIGHT, RTGRAPHIC_PIXEL_FORMAT_ARGB888, 0xFF0000);} 
    // if (loop == 3) {fill_color((uint8_t *)buf1, FB_WIDTH, FB_HEIGHT, RTGRAPHIC_PIXEL_FORMAT_ARGB888, 0x0FFFF0);}
    // loop = (3 == loop) ? 0 : (loop + 1);

    // rt_kprintf("openharmony Fill framebuffer w=%d, h=%d, size=%d(Bytes)\n",  FB_WIDTH, FB_HEIGHT, FB_TOTAL_BYTES);
    rt_kprintf("openharmony buffer %X, %X, %X, %X, %X, %X, %X, %X, %X, %X, %X, %X\n", 
        *(uint8_t *)buf1, *(uint8_t *)(buf1+1), *(uint8_t *)(buf1+2), *(uint8_t *)(buf1+3),
        *(uint8_t *)(buf1+4), *(uint8_t *)(buf1+5), *(uint8_t *)(buf1+6), *(uint8_t *)(buf1+7),
        *(uint8_t *)(buf1+8), *(uint8_t *)(buf1+9), *(uint8_t *)(buf1+10), *(uint8_t *)(buf1+11)
    );

    rt_kprintf("openharmony flushRect x: %d, y: %d, width: %d, height: %d\n", flushRect.GetX(), flushRect.GetY(), flushRect.GetRight() + 1, flushRect.GetBottom() + 1);

    // flush cache
    aicos_dcache_clean_invalid_range((ulong *)buf1, (ulong)ALIGN_UP(fb_size, CACHE_LINE_SIZE));
#ifdef AIC_PAN_DISPLAY
    int index;
    if(buf1 == info.framebuffer) {
        index = 0;
    } else {
        index = 1;
    }
    OH_ADT_DEBUG("@@@@@@@@ index: %d", index);
    // send framebuffer to display
    mpp_fb_ioctl(g_fb, AICFB_PAN_DISPLAY , &index);
#ifndef AIC_DISP_COLOR_BLOCK
    static bool first_frame = true;
    if (first_frame) {
        mpp_fb_ioctl(g_fb, AICFB_POWERON, 0);
        first_frame = false;
    }
#endif

    // wait vsync
    mpp_fb_ioctl(g_fb, AICFB_WAIT_FOR_VSYNC, 0);
#else
#ifndef AIC_DISP_COLOR_BLOCK
    static bool first_frame = true;
    if (first_frame) {
        mpp_fb_ioctl(g_fb, AICFB_POWERON, 0);
        first_frame = false;
    }
#endif
    // wait vsync
    mpp_fb_ioctl(g_fb, AICFB_WAIT_FOR_VSYNC, 0);
#endif

    fb_clean(buf2, 0, fb_size);
    if(buf1 == info.framebuffer) {
        buf1 = (void *)(info.framebuffer + fb_size);
        buf2 = (void *)info.framebuffer;
    } else {
        buf2 = (void *)(info.framebuffer + fb_size);
        buf1 = (void *)info.framebuffer;
    }

    display_cal_frame_rate();    

// #ifdef AIC_PAN_DISPLAY
//     // if (drv->direct_mode == 1) {
//         // for (int i = 0; i < disp->inv_p; i++) {
//         //     if (disp->inv_area_joined[i] == 0) {
//         //         sync_disp_buf(drv, buf1, &disp->inv_areas[i]);
//         //     }
//         // }
//         // if (disp->inv_p) {
//             int ret = mpp_ge_emit(g_ge);
//             if (ret < 0) {
//                 LOG_E("emit fail\n");
//                 return;
//             }

//             ret = mpp_ge_sync(g_ge);
//             if (ret < 0) {
//                 LOG_E("sync fail\n");
//                 return;
//             }
//         // }
//     // }
// #endif

}
} // namespace OHOS