#ifndef BRIGHTNESS_MODULE_H
#define BRIGHTNESS_MODULE_H

#include "jsi_types.h"
#include "jsi.h"
#include "js_async_work.h"
#include "non_copyable.h"

namespace OHOS {
namespace ACELite {

struct BrightnessParams
{
    JSIValue args = JSI::CreateUndefined();
    JSIValue thisVal = JSI::CreateUndefined();
};


class BrightnessModule final : public MemoryHeap {
public:
    ACE_DISALLOW_COPY_AND_MOVE(BrightnessModule);
    BrightnessModule() = default;
    ~BrightnessModule() = default;
    static JSIValue SetValue(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum);
    static JSIValue GetValue(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum);
    static JSIValue SetMode(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum);
    static JSIValue GetMode(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum);
    static JSIValue SetKeepScreenOn(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum);
private:
    static JSIValue ExecuteAsyncWork(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum, AsyncWorkHandler ExecuteFunc);
    static void ExecuteSetBrightness(void* data);
    static void ExecuteGetBrightness(void* data);
    static void ExecuteSetMode(void* data);
    static void ExecuteGetMode(void* data);
    static void ExecuteSetKeepScreenOn(void* data);
    static bool SetScreenBrightness(uint8_t brightness);
    static bool SetBrightnessMode(uint8_t mode);
    static bool GetBrightnessMode(uint8_t* mode);
    static bool SetKeepScreenOn(bool keepScreenOn);
    static bool GetScreenBrightness(uint8_t* brightness);
    static void SuccessCallBack(const JSIValue thisVal, const JSIValue args, JSIValue jsiValue);
    static void FailCallBack(const JSIValue thisVal, const JSIValue args, int ret);

    static uint8_t brightness_value;
    static uint8_t brightness_mode;
};

void InitBrightnessModule(JSIValue exports) {
    JSI::SetModuleAPI(exports, "setValue", BrightnessModule::SetValue);
    JSI::SetModuleAPI(exports, "getValue", BrightnessModule::GetValue);
    JSI::SetModuleAPI(exports, "setMode", BrightnessModule::SetMode);
    JSI::SetModuleAPI(exports, "getMode", BrightnessModule::GetMode);
    JSI::SetModuleAPI(exports, "setKeepScreenOn", BrightnessModule::SetKeepScreenOn);
}

} // namespace ACELite
} // namespace OHOS
#endif // BRIGHTNESS_MODULE_H
