#ifndef VIBRATOR_MODULE_H
#define VIBRATOR_MODULE_H

#include "jsi_types.h"
#include "jsi.h"
#include "js_async_work.h"
#include "non_copyable.h"

namespace OHOS {
namespace ACELite {

struct VibratorParams
{
    JSIValue args = JSI::CreateUndefined();
    JSIValue thisVal = JSI::CreateUndefined();
};
    

class VibratorModule final : public MemoryHeap {
public:
    ACE_DISALLOW_COPY_AND_MOVE(VibratorModule);
    VibratorModule() = default;
    ~VibratorModule() = default;
    static JSIValue Vibrate(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum);

private:
    static JSIValue ExecuteAsyncWork(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum, AsyncWorkHandler ExecuteFunc);
    static void ExecuteVibrate(void* data);
    static void SuccessCallBack(const JSIValue thisVal, const JSIValue args, JSIValue jsiValue);
    static void FailCallBack(const JSIValue thisVal, const JSIValue args, int ret);
};

void InitVibratorModule(JSIValue exports)
{
    JSI::SetModuleAPI(exports, "vibrate", VibratorModule::Vibrate);
}

} //namespace ACELite
} //namespace OHOS
#endif // VIBRATOR_MODULE_H