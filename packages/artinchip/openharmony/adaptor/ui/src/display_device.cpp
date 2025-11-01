#include "display_device.h"
#include "components/root_view.h"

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

namespace OHOS
{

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

    if (result < 0) {
        LOG_E("get device fb info failed!\n");
#ifdef KERNEL_RTTHREAD
        rt_thread_suspend(rt_thread_self());
        rt_schedule();
#endif
    }

    g_ge = mpp_ge_open();
    if (!g_ge) {
        LOG_E("ge open fail\n");
#ifdef KERNEL_RTTHREAD
        rt_thread_suspend(rt_thread_self());
        rt_schedule();
#endif
    }

#ifdef AIC_PAN_DISPLAY

    fb_size = info.height * info.stride;

    buf1 = (void *)(info.framebuffer + fb_size);
    buf2 = (void *)info.framebuffer;
#else
    buf1 = (void *)info.framebuffer;
    buf2 = NULL;
#endif
    rt_kprintf("openharmony GetFBBufferInfo end! buf1: %p\n", buf1);
}

}

DisplayDevice *DisplayDevice::GetInstance()
{
    static DisplayDevice instance;
    if (!instance.isRegister_) {
        FbdevInit();
        instance.isRegister_ = true;

    }
    return &instance;
}

BufferInfo *DisplayDevice::GetFBBufferInfo()
{
    static BufferInfo bufferInfo;

    bufferInfo.rect = {0, 0, info.width - 1, info.height - 1};
    bufferInfo.mode = RGB888;
    bufferInfo.color = 0x44;
    bufferInfo.phyAddr = buf1;
    bufferInfo.virAddr = buf1;

    bufferInfo.stride = info.width * info.stride;
    bufferInfo.width = info.width;
    bufferInfo.height = info.height;
    this->fbAddr = buf1;
    return &bufferInfo;
}

void DisplayDevice::UpdateFBBuffer()
{
    BufferInfo *bufferInfo = DisplayDevice::GetInstance()->GetFBBufferInfo();
    if (this->fbAddr != bufferInfo->phyAddr) {
        this->fbAddr = bufferInfo->phyAddr;
        RootView::GetInstance()->UpdateBufferInfo(bufferInfo);
    }
}

void DisplayDevice::Flush(const Rect& flushRect)
{
    // flush cache
    aicos_dcache_clean_invalid_range((ulong *)buf1, (ulong)ALIGN_UP(fb_size, CACHE_LINE_SIZE));
#ifdef AIC_PAN_DISPLAY
    int index;
    if(buf1 == info.framebuffer) {
        index = 0;
    } else {
        index = 1;
    }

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
#endif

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