#ifndef GRAPHIC_LITE_TOUCH_INPUT_H
#define GRAPHIC_LITE_TOUCH_INPUT_H

#include "dock/pointer_input_device.h"
#include <rtthread.h>
#include <pthread.h>
#include <rtdevice.h>

namespace OHOS {
struct touch_message
{
    rt_uint16_t x;
    rt_uint16_t y;
    rt_uint8_t event;
};

class TouchInput : public PointerInputDevice {
public:
    TouchInput() {}
    virtual ~TouchInput() {}
    static TouchInput* GetInstance();
    bool Read(DeviceData& data) override;
    static void touch_entry(void *parameter);
    void Init();

    static pthread_mutex_t mutex_;
    static TouchInput *instance_;

private:

    bool IsValidTouchMsg(struct touch_message *msg);
    bool init = false;
    rt_device_t handle = nullptr;
    struct touch_message msg = {0};
};
} // namespace OHOS
#endif // GRAPHIC_LITE_TOUCH_INPUT_H