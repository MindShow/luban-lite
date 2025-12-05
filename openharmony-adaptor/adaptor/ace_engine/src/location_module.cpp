#include "rtthread.h"
#include <new>
#include <cstring>
#include "jsi_types.h"
#include "jsi.h"
#include "location_module.h"

namespace OHOS {
namespace ACELite {

JSIValue LocationModule::GetLocation(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum)
{
    return ExecuteAsyncWork(thisVal, args, argsNum, ExecuteGetLocation);
}

JSIValue LocationModule::GetLocationType(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum)
{
    return ExecuteAsyncWork(thisVal, args, argsNum, ExecuteGetLocationType);
}

JSIValue LocationModule::GetSupportedCoordTypes(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum)
{
    JSIValue coordTypesArray = JSI::CreateArray(2); // 创建包含2个元素的数组
    JSI::SetPropertyByIndex(coordTypesArray, 0, JSI::CreateString("wgs84"));
    JSI::SetPropertyByIndex(coordTypesArray, 1, JSI::CreateString("gcj02"));
    return coordTypesArray;
}

JSIValue LocationModule::Subscribe(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum)
{
    return ExecuteAsyncWork(thisVal, args, argsNum, ExecuteSubscribe);
}

JSIValue LocationModule::Unsubscribe(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum)
{
    // 需实现真正的取消订阅
    return JSI::CreateUndefined();
}

JSIValue LocationModule::ExecuteAsyncWork(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum, AsyncWorkHandler ExecuteFunc)
{
    JSIValue undefValue = JSI::CreateUndefined();
    if ((args == nullptr) || (argsNum == 0) || (JSI::ValueIsUndefined(args[0]))) {
        return undefValue;
    }

    LocationParams *params = new(std::nothrow) LocationParams();
    if (params == nullptr) {
        return undefValue;
    }

    params->thisVal = JSI::AcquireValue(thisVal);
    params->args = JSI::AcquireValue(args[0]);

    JsAsyncWork::DispatchAsyncWork(ExecuteFunc, reinterpret_cast<void *>(params));
    return undefValue;
}

void LocationModule::ExecuteGetLocation(void* data)
{
    LocationParams* params = reinterpret_cast<LocationParams *>(data);
    if (params == nullptr) {
        return;
    }
    JSIValue args = params->args;
    JSIValue thisVal = params->thisVal;

    JSIValue result = JSI::CreateObject();

    // 模拟从底层获取（真实场景应调用硬件接口）
    double longitude = 0.0;
    double latitude = 0.0;
    double altitude = 0.0;
    double accuracy = 0.0;
    double time = 0.0;
    bool success = GetLocation(&longitude, &latitude, &altitude, &accuracy, &time); // 假设此函数存在

    if (success) {
        JSI::SetNumberProperty(result, "longitude", longitude);
        JSI::SetNumberProperty(result, "latitude", latitude);
        JSI::SetNumberProperty(result, "altitude", altitude);
        JSI::SetNumberProperty(result, "accuracy", accuracy);
        JSI::SetNumberProperty(result, "time", time);
        SuccessCallBack(thisVal, args, result);
    } else {
        // 获取失败，调用 FailCallBack
        FailCallBack(thisVal, args, -1);  // 错误码 -1 表示获取失败
    }

    JSI::ReleaseValueList(args, thisVal, result, ARGS_END);
    delete params;
}

bool LocationModule::GetLocation(double* longitude, double* latitude, double* altitude, double* accuracy, double* time)
{
    *longitude = 113.41;
    *latitude = 29.58;
    *altitude = 11.3;
    *accuracy = 0.01;
    *time = 0.00;
    return true;
}

void LocationModule::ExecuteGetLocationType(void* data)
{
    LocationParams* params = reinterpret_cast<LocationParams *>(data);
    if (params == nullptr) {
        return;
    }
    JSIValue args = params->args;
    JSIValue thisVal = params->thisVal;

    JSIValue result = JSI::CreateObject();

    // 模拟从底层获取（真实场景应调用硬件接口）
    char *types = "gps";
    JSIValue locationTypesArray = JSI::CreateArray(1); // 创建包含2个元素的数组
    JSI::SetPropertyByIndex(locationTypesArray, 0, JSI::CreateString(types));
    bool success = true;

    if (success) {
        JSI::SetNamedProperty(result, "types", locationTypesArray);
        SuccessCallBack(thisVal, args, result);
    } else {
        // 获取失败，调用 FailCallBack
        FailCallBack(thisVal, args, -1);  // 错误码 -1 表示获取失败
    }
    JSI::ReleaseValueList(args, thisVal, result, ARGS_END);
    delete params;
}

void LocationModule::ExecuteSubscribe(void* data)
{
    LocationParams* params = reinterpret_cast<LocationParams *>(data);
    if (params == nullptr) {
        return;
    }
    JSIValue args = params->args;
    JSIValue thisVal = params->thisVal;

    JSIValue result = JSI::CreateObject();

    // 模拟从底层获取（真实场景应调用硬件接口）
    double longitude = 0.0;
    double latitude = 0.0;
    double altitude = 0.0;
    double accuracy = 0.0;
    double time = 0.0;
    bool success = Subscribe(&longitude, &latitude, &altitude, &accuracy, &time); // 假设此函数存在

    if (success) {
        JSI::SetNumberProperty(result, "longitude", longitude);
        JSI::SetNumberProperty(result, "latitude", latitude);
        JSI::SetNumberProperty(result, "altitude", altitude);
        JSI::SetNumberProperty(result, "accuracy", accuracy);
        JSI::SetNumberProperty(result, "time", time);
        SuccessCallBack(thisVal, args, result);
    } else {
        // 获取失败，调用 FailCallBack
        FailCallBack(thisVal, args, 601);  // 错误码 601	获取定位权限失败，失败原因：用户拒绝。
    }

    JSI::ReleaseValueList(args, thisVal, result, ARGS_END);
    delete params;
}

bool LocationModule::Subscribe(double* longitude, double* latitude, double* altitude, double* accuracy, double* time)
{
    *longitude = 113.41;
    *latitude = 29.58;
    *altitude = 11.3;
    *accuracy = 0.01;
    *time = 0.00;
    return true;
}


void LocationModule::SuccessCallBack(const JSIValue thisVal, const JSIValue args, JSIValue jsiValue)
{
    if (JSI::ValueIsUndefined(args)) {
        return;
    }
    JSIValue success = JSI::GetNamedProperty(args, CB_SUCCESS);
    JSIValue complete = JSI::GetNamedProperty(args, CB_COMPLETE);
    if (!JSI::ValueIsUndefined(success)) {
        if (JSI::ValueIsUndefined(jsiValue)) {
            JSI::CallFunction(success, thisVal, nullptr, 0);
        } else {
            JSI::CallFunction(success, thisVal, &jsiValue, ARGC_ONE);
        }
    }
    if (!JSI::ValueIsUndefined(complete)) {
        JSI::CallFunction(complete, thisVal, nullptr, 0);
    }
    JSI::ReleaseValueList(success, complete, ARGS_END);
}

void LocationModule::FailCallBack(const JSIValue thisVal, const JSIValue args, int ret)
{
    if (JSI::ValueIsUndefined(args)) {
        return;
    }
    JSIValue errInfo;
    errInfo = JSI::CreateString("getStatus failed");

    JSIValue errCode = JSI::CreateNumber(ret);
    JSIValue fail = JSI::GetNamedProperty(args, CB_FAIL);
    JSIValue complete = JSI::GetNamedProperty(args, CB_COMPLETE);
    JSIValue argv[ARGC_TWO] = {errInfo, errCode};

    if (!JSI::ValueIsUndefined(fail)) {
        JSI::CallFunction(fail, thisVal, argv, ARGC_TWO);
    }
    if (!JSI::ValueIsUndefined(complete)) {
        JSI::CallFunction(complete, thisVal, nullptr, 0);
    }
    JSI::ReleaseValueList(fail, complete, errInfo, errCode, ARGS_END);
}
} // namespace ACELite
} // namespace OHOS
