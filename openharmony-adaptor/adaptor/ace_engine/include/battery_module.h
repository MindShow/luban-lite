#ifndef BATTERY_MODULE_H
#define BATTERY_MODULE_H

#include "jsi_types.h"
#include "jsi.h"
#include "js_async_work.h"
#include "non_copyable.h"

namespace OHOS {
namespace ACELite {

 struct BatteryParams
 {
    JSIValue args = JSI::CreateUndefined();
    JSIValue thisVal = JSI::CreateUndefined();
 };
    

class BatteryModule final : public MemoryHeap {
public:
    ACE_DISALLOW_COPY_AND_MOVE(BatteryModule);
    BatteryModule() = default;
    ~BatteryModule() = default;
    static JSIValue GetStatus(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum);

private:
    static JSIValue ExecuteAsyncWork(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum, AsyncWorkHandler ExecuteFunc);
    static void ExecuteGetStatus(void* data);
    static bool GetBatteryInfoFromHardware(bool* charging, double* level);
    static void SuccessCallBack(const JSIValue thisVal, const JSIValue args, JSIValue jsiValue);
    static void FailCallBack(const JSIValue thisVal, const JSIValue args, int ret);
};

void InitBatteryModule(JSIValue exports)
{
    JSI::SetModuleAPI(exports, "getStatus", BatteryModule::GetStatus);
}

} // namespace ACELite
} // namespace OHOS
#endif // BATTERY_MODULE_H
