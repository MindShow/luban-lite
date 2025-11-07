#ifndef DISPLAY_DEVICE_H
#define DISPLAY_DEVICE_H

#include "engines/gfx/soft_engine.h"
#include <pthread.h>

namespace OHOS
{
class DisplayDevice : public SoftEngine
{
public:
    DisplayDevice() {}
    virtual ~DisplayDevice() {}
    static DisplayDevice *GetInstance();

    void Flush(const Rect&) override;
    BufferInfo *GetFBBufferInfo() override;
    void UpdateFBBuffer();

    static pthread_mutex_t mutex_;
    static DisplayDevice *instance_;
    
private:
   
    bool isRegister_ = false;
    void *fbAddr = nullptr;
    int loop = 0;
};
} // namespace OHOS

#endif // DISPLAY_DEVICE_H