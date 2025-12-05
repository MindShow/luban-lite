#ifndef LOCATION_MODULE_H
#define LOCATION_MODULE_H

#include "jsi_types.h"
#include "jsi.h"
#include "js_async_work.h"
#include "non_copyable.h"

namespace OHOS {
namespace ACELite {

struct LocationParams
{
    JSIValue args = JSI::CreateUndefined();
    JSIValue thisVal = JSI::CreateUndefined();
};

class LocationModule final : public MemoryHeap {
public:
    ACE_DISALLOW_COPY_AND_MOVE(LocationModule);
    LocationModule() = default;
    ~LocationModule() = default;
    static JSIValue GetLocation(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum);
    static JSIValue GetLocationType(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum);
    static JSIValue GetSupportedCoordTypes(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum);
    static JSIValue Subscribe(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum);
    static JSIValue Unsubscribe(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum);
private:
    static JSIValue ExecuteAsyncWork(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum, AsyncWorkHandler ExecuteFunc);
    static void ExecuteGetLocation(void* data);
    static bool GetLocation(double* longitude, double* latitude, double* altitude, double* accuracy, double* time);
    static void ExecuteGetLocationType(void* data);
    static void ExecuteSubscribe(void* data);
    static bool Subscribe(double* longitude, double* latitude, double* altitude, double* accuracy, double* time);
    static void SuccessCallBack(const JSIValue thisVal, const JSIValue args, JSIValue jsiValue);
    static void FailCallBack(const JSIValue thisVal, const JSIValue args, int ret);

};

void InitLocationModule(JSIValue exports) {
    JSI::SetModuleAPI(exports, "getLocation", LocationModule::GetLocation);
    JSI::SetModuleAPI(exports, "getLocationType", LocationModule::GetLocationType);
    JSI::SetModuleAPI(exports, "getSupportedCoordTypes", LocationModule::GetSupportedCoordTypes);
    JSI::SetModuleAPI(exports, "subscribe", LocationModule::Subscribe);
    JSI::SetModuleAPI(exports, "unsubscribe", LocationModule::Unsubscribe);
}

} // namespace ACELite
} // namespace OHOS
#endif // LOCATION_MODULE_H
