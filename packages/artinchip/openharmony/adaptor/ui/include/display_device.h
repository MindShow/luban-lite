#ifndef DISPLAY_DEVICE_H
#define DISPLAY_DEVICE_H

#include "engines/gfx/soft_engine.h"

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
    
private:
   
    bool isRegister_ = false;
    void *fbAddr = nullptr;
};
} // namespace OHOS

#endif // DISPLAY_DEVICE_H