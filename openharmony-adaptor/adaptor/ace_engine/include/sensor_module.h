#ifndef SENSOR_MODULE_H
#define SENSOR_MODULE_H

#include "jsi_types.h"
#include "jsi.h"
#include "js_async_work.h"
#include "non_copyable.h"

namespace OHOS {
namespace ACELite {

struct SensorParams
{
    JSIValue args = JSI::CreateUndefined();
    JSIValue thisVal = JSI::CreateUndefined();
};
    

class SensorModule final : public MemoryHeap {
public:
    ACE_DISALLOW_COPY_AND_MOVE(SensorModule);
    SensorModule() = default;
    ~SensorModule() = default;
    static JSIValue SubscribeStepCounter(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum);
    static JSIValue UnsubscribeStepCounter(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum);
    static JSIValue SubscribeBarometer(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum);
    static JSIValue UnsubscribeBarometer(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum);
    static JSIValue SubscribeHeartRate(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum);
    static JSIValue UnsubscribeHeartRate(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum);
    static JSIValue SubscribeOnBodyState(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum);
    static JSIValue UnsubscribeOnBodyState(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum);
    static JSIValue GetOnBodyState(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum);
    static JSIValue SubscribeAccelerometer(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum);
    static JSIValue UnsubscribeAccelerometer(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum);
    static JSIValue SubscribeGyroscope(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum);
    static JSIValue UnsubscribeGyroscope(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum);

private:
    static JSIValue ExecuteAsyncWork(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum, AsyncWorkHandler ExecuteFunc);
    static void ExecuteSubscribeStepCounter(void* data);
    static bool SubscribeStepCounter(double* steps);
    static void ExecuteSubscribeBarometer(void* data);
    static bool SubscribeBarometer(double* pressure);
    static void ExecuteSubscribeHeartRate(void* data);
    static bool SubscribeHeartRate(double* heartRate);
    static void ExecuteSubscribeOnBodyState(void* data);
    static bool SubscribeOnBodyState(bool* value);
    static void ExecuteGetOnBodyState(void* data);
    static bool GetOnBodyState(bool* value);
    static void ExecuteSubscribeAccelerometer(void* data);
    static bool SubscribeAccelerometer(double* x, double* y, double* z);
    static void ExecuteSubscribeGyroscope(void* data);
    static bool SubscribeGyroscope(double* x, double* y, double* z);
    static void SuccessCallBack(const JSIValue thisVal, const JSIValue args, JSIValue jsiValue);
    static void FailCallBack(const JSIValue thisVal, const JSIValue args, int ret);
};

void InitSensorModule(JSIValue exports)
{
    JSI::SetModuleAPI(exports, "subscribeStepCounter", SensorModule::SubscribeStepCounter);
    JSI::SetModuleAPI(exports, "unsubscribeStepCounter", SensorModule::UnsubscribeStepCounter);
    JSI::SetModuleAPI(exports, "subscribeBarometer", SensorModule::SubscribeBarometer);
    JSI::SetModuleAPI(exports, "unsubscribeBarometer", SensorModule::UnsubscribeBarometer);
    JSI::SetModuleAPI(exports, "subscribeHeartRate", SensorModule::SubscribeHeartRate);
    JSI::SetModuleAPI(exports, "unsubscribeHeartRate", SensorModule::UnsubscribeHeartRate);
    JSI::SetModuleAPI(exports, "subscribeOnBodyState", SensorModule::SubscribeOnBodyState);
    JSI::SetModuleAPI(exports, "unsubscribeOnBodyState", SensorModule::UnsubscribeOnBodyState);
    JSI::SetModuleAPI(exports, "getOnBodyState", SensorModule::GetOnBodyState);
    JSI::SetModuleAPI(exports, "subscribeAccelerometer", SensorModule::SubscribeAccelerometer);
    JSI::SetModuleAPI(exports, "unsubscribeAccelerometer", SensorModule::UnsubscribeAccelerometer);
    JSI::SetModuleAPI(exports, "subscribeGyroscope", SensorModule::SubscribeGyroscope);
    JSI::SetModuleAPI(exports, "unsubscribeGyroscope", SensorModule::UnsubscribeGyroscope);
}

} // namespace ACELite
} // namespace OHOS
#endif //SENSOR_MODULE_H
