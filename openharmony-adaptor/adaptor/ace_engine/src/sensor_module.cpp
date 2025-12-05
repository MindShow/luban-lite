#include "rtthread.h"
#include <new>
#include <cstring>
#include "jsi_types.h"
#include "jsi.h"
#include "sensor_module.h"
namespace OHOS {
namespace ACELite {

JSIValue SensorModule::SubscribeStepCounter(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum)
{
    return ExecuteAsyncWork(thisVal, args, argsNum, ExecuteSubscribeStepCounter);
}

JSIValue SensorModule::UnsubscribeStepCounter(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum)
{
    // 需要写函数执行实际取消订阅操作
    return JSI::CreateUndefined();
}

JSIValue SensorModule::SubscribeBarometer(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum)
{
    return ExecuteAsyncWork(thisVal, args, argsNum, ExecuteSubscribeBarometer);
}

JSIValue SensorModule::UnsubscribeBarometer(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum)
{
    // 需要写函数执行实际取消订阅操作
    return JSI::CreateUndefined();
}

JSIValue SensorModule::SubscribeHeartRate(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum)
{
    return ExecuteAsyncWork(thisVal, args, argsNum, ExecuteSubscribeHeartRate);
}

JSIValue SensorModule::UnsubscribeHeartRate(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum)
{
    // 需要写函数执行实际取消订阅操作
    return JSI::CreateUndefined();
}

JSIValue SensorModule::SubscribeOnBodyState(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum)
{
    return ExecuteAsyncWork(thisVal, args, argsNum, ExecuteSubscribeOnBodyState);
}

JSIValue SensorModule::UnsubscribeOnBodyState(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum)
{
    // 需要写函数执行实际取消订阅操作
    return JSI::CreateUndefined();
}

JSIValue SensorModule::GetOnBodyState(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum)
{
    return ExecuteAsyncWork(thisVal, args, argsNum, ExecuteGetOnBodyState);
}

JSIValue SensorModule::SubscribeAccelerometer(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum)
{
    return ExecuteAsyncWork(thisVal, args, argsNum, ExecuteSubscribeAccelerometer);
}

JSIValue SensorModule::UnsubscribeAccelerometer(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum)
{
    // 需要写函数执行实际取消订阅操作
    return JSI::CreateUndefined();
}

JSIValue SensorModule::SubscribeGyroscope(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum)
{
    return ExecuteAsyncWork(thisVal, args, argsNum, ExecuteSubscribeGyroscope);
}

JSIValue SensorModule::UnsubscribeGyroscope(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum)
{
    // 需要写函数执行实际取消订阅操作
    return JSI::CreateUndefined();
}

JSIValue SensorModule::ExecuteAsyncWork(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum, AsyncWorkHandler ExecuteFunc)
{
    JSIValue undefValue = JSI::CreateUndefined();
    if ((args == nullptr) || (argsNum == 0) || (JSI::ValueIsUndefined(args[0]))) {
        return undefValue;
    }

    SensorParams *params = new(std::nothrow) SensorParams();
    if (params == nullptr) {
        return undefValue;
    }

    params->thisVal = JSI::AcquireValue(thisVal);
    params->args = JSI::AcquireValue(args[0]);

    JsAsyncWork::DispatchAsyncWork(ExecuteFunc, reinterpret_cast<void *>(params));
    return undefValue;
}

void SensorModule::ExecuteSubscribeStepCounter(void* data)
{
    SensorParams* params = reinterpret_cast<SensorParams *>(data);
    if (params == nullptr) {
        return;
    }
    JSIValue args = params->args;
    JSIValue thisVal = params->thisVal;

    JSIValue result = JSI::CreateObject();

    // 模拟从底层获取（真实场景应调用硬件接口）
    double steps = 0;
    bool success = SubscribeStepCounter(&steps); // 假设此函数存在

    if (success) {
        JSI::SetNumberProperty(result, "steps", steps);
        SuccessCallBack(thisVal, args, result);
    } else {
        // 获取失败，调用 FailCallBack
        FailCallBack(thisVal, args, -1);  // 错误码 -1 表示获取失败
    }

    JSI::ReleaseValueList(args, thisVal, result, ARGS_END);
    delete params;
}

bool SensorModule::SubscribeStepCounter(double* steps)
{
    *steps = 521;
    return true;
}

void SensorModule::ExecuteSubscribeBarometer(void* data)
{
    SensorParams* params = reinterpret_cast<SensorParams *>(data);
    if (params == nullptr) {
        return;
    }
    JSIValue args = params->args;
    JSIValue thisVal = params->thisVal;

    JSIValue result = JSI::CreateObject();

    // 模拟从底层获取（真实场景应调用硬件接口）
    double pressure = 0;
    bool success = SubscribeBarometer(&pressure); // 假设此函数存在

    if (success) {
        JSI::SetNumberProperty(result, "pressure", pressure);
        SuccessCallBack(thisVal, args, result);
    } else {
        FailCallBack(thisVal, args, -1);
    }

    JSI::ReleaseValueList(args, thisVal, result, ARGS_END);
    delete params;
}

bool SensorModule::SubscribeBarometer(double* pressure)
{
    // 执行订阅气压传感器数据变化

    *pressure = 101325;
    return true;
}

void SensorModule::ExecuteSubscribeHeartRate(void* data)
{
    SensorParams* params = reinterpret_cast<SensorParams *>(data);
    if (params == nullptr) {
        return;
    }
    JSIValue args = params->args;
    JSIValue thisVal = params->thisVal;

    JSIValue result = JSI::CreateObject();

    // 模拟从底层获取（真实场景应调用硬件接口）
    double heartRate = 0;
    bool success = SubscribeHeartRate(&heartRate); // 假设此函数存在

    if (success) {
        JSI::SetNumberProperty(result, "heartRate", heartRate);
        SuccessCallBack(thisVal, args, result);
    } else {
        FailCallBack(thisVal, args, -1);
    }

    JSI::ReleaseValueList(args, thisVal, result, ARGS_END);
    delete params;
}

bool SensorModule::SubscribeHeartRate(double* heartRate)
{
    // 执行订阅心率传感器数据变化

    *heartRate = 85;
    return true;
}

void SensorModule::ExecuteSubscribeOnBodyState(void* data)
{
    SensorParams* params = reinterpret_cast<SensorParams *>(data);
    if (params == nullptr) {
        return;
    }
    JSIValue args = params->args;
    JSIValue thisVal = params->thisVal;

    JSIValue result = JSI::CreateObject();

    // 模拟从底层获取（真实场景应调用硬件接口）
    bool value = true;
    bool success = SubscribeOnBodyState(&value); // 假设此函数存在

    if (success) {
        JSI::SetBooleanProperty(result, "value", value);
        SuccessCallBack(thisVal, args, result);
    } else {
        FailCallBack(thisVal, args, -1);
    }

    JSI::ReleaseValueList(args, thisVal, result, ARGS_END);
    delete params;
}
/**
 * @brief 模拟订阅穿戴状态（当前为打桩接口）
 * 
 * 注意：当前实现仅为模拟，实际行为是一次性读取状态。
 * 后续需替换为真正的异步订阅机制。
 */
bool SensorModule::SubscribeOnBodyState(bool* value)
{
    // ⚠️ 打桩：模拟订阅并返回固定值
    // TODO: 后续替换为真实传感器订阅逻辑
    *value = true;
    return true;
}

void SensorModule::ExecuteGetOnBodyState(void* data)
{
    SensorParams* params = reinterpret_cast<SensorParams *>(data);
    if (params == nullptr) {
        return;
    }
    JSIValue args = params->args;
    JSIValue thisVal = params->thisVal;

    JSIValue result = JSI::CreateObject();

    // 模拟从底层获取（真实场景应调用硬件接口）
    bool value = true;
    bool success = GetOnBodyState(&value); // 假设此函数存在

    if (success) {
        JSI::SetBooleanProperty(result, "value", value);
        SuccessCallBack(thisVal, args, result);
    } else {
        FailCallBack(thisVal, args, -1);
    }

    JSI::ReleaseValueList(args, thisVal, result, ARGS_END);
    delete params;
}

bool SensorModule::GetOnBodyState(bool* value)
{
    // ⚠️ 打桩：模拟并返回固定值
    // TODO: 后续替换为真实传感器的获取逻辑
    *value = true;
    return true;
}

void SensorModule::ExecuteSubscribeAccelerometer(void* data)
{
    SensorParams* params = reinterpret_cast<SensorParams *>(data);
    if (params == nullptr) {
        return;
    }
    JSIValue args = params->args;
    JSIValue thisVal = params->thisVal;

    JSIValue result = JSI::CreateObject();

    // 模拟从底层获取（真实场景应调用硬件接口）
    double x = 0;
    double y = 0;
    double z = 0;
    bool success = SubscribeAccelerometer(&x, &y, &z); // 假设此函数存在

    if (success) {
        JSI::SetNumberProperty(result, "x", x);
        JSI::SetNumberProperty(result, "y", y);
        JSI::SetNumberProperty(result, "z", z);
        SuccessCallBack(thisVal, args, result);
    } else {
        // 获取失败，调用 FailCallBack
        FailCallBack(thisVal, args, -1);  // 错误码 -1 表示获取失败
    }

    JSI::ReleaseValueList(args, thisVal, result, ARGS_END);
    delete params;
}

bool SensorModule::SubscribeAccelerometer(double* x, double* y, double* z)
{
    *x = 100;
    *y = 90;
    *z = 80;
    return true;
}

void SensorModule::ExecuteSubscribeGyroscope(void* data)
{
    SensorParams* params = reinterpret_cast<SensorParams *>(data);
    if (params == nullptr) {
        return;
    }
    JSIValue args = params->args;
    JSIValue thisVal = params->thisVal;

    JSIValue result = JSI::CreateObject();

    // 模拟从底层获取（真实场景应调用硬件接口）
    double x = 0;
    double y = 0;
    double z = 0;
    bool success = SubscribeGyroscope(&x, &y, &z); // 假设此函数存在

    if (success) {
        JSI::SetNumberProperty(result, "x", x);
        JSI::SetNumberProperty(result, "y", y);
        JSI::SetNumberProperty(result, "z", z);
        SuccessCallBack(thisVal, args, result);
    } else {
        FailCallBack(thisVal, args, -1);
    }
    JSI::ReleaseValueList(args, thisVal, result, ARGS_END);
    delete params;
}

bool SensorModule::SubscribeGyroscope(double* x, double* y, double* z)
{
    *x = 50;
    *y = 60;
    *z = 70;
    return true;
}

void SensorModule::SuccessCallBack(const JSIValue thisVal, const JSIValue args, JSIValue jsiValue)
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

void SensorModule::FailCallBack(const JSIValue thisVal, const JSIValue args, int ret)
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