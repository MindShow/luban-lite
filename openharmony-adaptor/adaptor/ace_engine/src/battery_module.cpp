#include <new>
#include <cstring>
#include "jsi_types.h"
#include "jsi.h"
#include "battery_module.h"

namespace OHOS {
namespace ACELite {

JSIValue BatteryModule::GetStatus(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum)
{
    return ExecuteAsyncWork(thisVal, args, argsNum, ExecuteGetStatus);
}

JSIValue BatteryModule::ExecuteAsyncWork(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum, AsyncWorkHandler ExecuteFunc)
{
    JSIValue undefValue = JSI::CreateUndefined();
    if ((args == nullptr) || (argsNum == 0) || (JSI::ValueIsUndefined(args[0]))) {
        return undefValue;
    }
    BatteryParams *params = new(std::nothrow) BatteryParams();
    if (params == nullptr) {
        return undefValue;
    }
    params->thisVal = JSI::AcquireValue(thisVal);
    params->args = JSI::AcquireValue(args[0]);
    JsAsyncWork::DispatchAsyncWork(ExecuteFunc, reinterpret_cast<void *>(params));
    return undefValue;
}

void BatteryModule::ExecuteGetStatus(void* data)
{
    BatteryParams* params = reinterpret_cast<BatteryParams *>(data);
    if (params == nullptr) {
        return;
    }
    JSIValue args = params->args;
    JSIValue thisVal = params->thisVal;

    JSIValue result = JSI::CreateObject();

    // 模拟从底层获取电池状态（真实场景应调用硬件接口）
    bool isCharging = false;
    double level = 0.0;
    bool success = GetBatteryInfoFromHardware(&isCharging, &level); // 假设此函数存在

    if (success) {
        JSI::SetBooleanProperty(result, "charging", isCharging);
        JSI::SetNumberProperty(result, "level", level);
        SuccessCallBack(thisVal, args, result);
    } else {
        // 获取失败，调用 FailCallBack
        FailCallBack(thisVal, args, -1);  // 错误码 -1 表示获取失败
    }

    JSI::ReleaseValueList(args, thisVal, result, ARGS_END);
    delete params;
}

bool BatteryModule::GetBatteryInfoFromHardware(bool* charging, double* level)
{
    *charging = false;
    *level = 0.25;
    return true;
}

void BatteryModule::SuccessCallBack(const JSIValue thisVal, const JSIValue args, JSIValue jsiValue)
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

void BatteryModule::FailCallBack(const JSIValue thisVal, const JSIValue args, int ret)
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

}// namespace ACELite
}// namespace OHOS