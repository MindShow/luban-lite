#include <new>
#include <cstring>
#include "jsi_types.h"
#include "jsi.h"
#include "brightness_module.h"

namespace OHOS {
namespace ACELite {

uint8_t BrightnessModule::brightness_value = 0;
uint8_t BrightnessModule::brightness_mode = 0;

JSIValue BrightnessModule::SetValue(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum)
{
    return ExecuteAsyncWork(thisVal, args, argsNum, ExecuteSetBrightness);
}

JSIValue BrightnessModule::GetValue(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum)
{
    return ExecuteAsyncWork(thisVal, args, argsNum, ExecuteGetBrightness);
}

JSIValue BrightnessModule::SetMode(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum)
{
    return ExecuteAsyncWork(thisVal, args, argsNum, ExecuteSetMode);
}

JSIValue BrightnessModule::GetMode(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum)
{
    return ExecuteAsyncWork(thisVal, args, argsNum, ExecuteGetMode);
}

JSIValue BrightnessModule::SetKeepScreenOn(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum)
{
    return ExecuteAsyncWork(thisVal, args, argsNum, ExecuteSetKeepScreenOn);
}

JSIValue BrightnessModule::ExecuteAsyncWork(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum, AsyncWorkHandler ExecuteFunc)
{
    JSIValue undefValue = JSI::CreateUndefined();
    if ((args == nullptr) || (argsNum == 0) || (JSI::ValueIsUndefined(args[0]))) {
        return undefValue;
    }

    BrightnessParams *params = new(std::nothrow) BrightnessParams();
    if (params == nullptr) {
        return undefValue;
    }

    params->thisVal = JSI::AcquireValue(thisVal);
    params->args = JSI::AcquireValue(args[0]);

    JsAsyncWork::DispatchAsyncWork(ExecuteFunc, reinterpret_cast<void *>(params));
    return undefValue;
}

void BrightnessModule::ExecuteSetBrightness(void* data)
{
    BrightnessParams* params = reinterpret_cast<BrightnessParams *>(data);
    if (params == nullptr) {
        return;
    }
    JSIValue args = params->args;
    JSIValue thisVal = params->thisVal;
    uint8_t brightness = static_cast<uint8_t>(JSI::GetNumberProperty(args, "value"));
    bool success = SetScreenBrightness(brightness);
    JSIValue result = JSI::CreateObject();
    if (success) {
        JSI::SetNumberProperty(result, "value", static_cast<double>(brightness));
        SuccessCallBack(thisVal, args, result);
    } else {
        FailCallBack(thisVal, args, -1);
    }

    JSI::ReleaseValueList(args, thisVal, result, ARGS_END);
    delete params;
}

void BrightnessModule::ExecuteGetBrightness(void* data)
{
    BrightnessParams* params = reinterpret_cast<BrightnessParams *>(data);
    if (params == nullptr) {
        return;
    }
    JSIValue args = params->args;
    JSIValue thisVal = params->thisVal;
    uint8_t brightness = 0;
    bool success = GetScreenBrightness(&brightness);
    JSIValue result = JSI::CreateObject();
    if (success) {
        JSI::SetNumberProperty(result, "value", static_cast<double>(brightness));
        SuccessCallBack(thisVal, args, result);
    } else {
        FailCallBack(thisVal, args, -1);
    }

    JSI::ReleaseValueList(args, thisVal, result, ARGS_END);
    delete params;
}

void BrightnessModule::ExecuteSetMode(void* data)
{
    BrightnessParams* params = reinterpret_cast<BrightnessParams *>(data);
    if (params == nullptr) {
        return;
    }
    JSIValue args = params->args;
    JSIValue thisVal = params->thisVal;

    uint8_t mode = static_cast<uint8_t>(JSI::GetNumberProperty(args, "mode"));
    bool success = SetBrightnessMode(mode);
    JSIValue result = JSI::CreateObject();
    if (success) {
        JSI::SetNumberProperty(result, "mode", static_cast<double>(mode));
        SuccessCallBack(thisVal, args, result);
    } else {
        FailCallBack(thisVal, args, -1);
    }

    JSI::ReleaseValueList(args, thisVal, result, ARGS_END);
    delete params;
}

void BrightnessModule::ExecuteGetMode(void* data)
{
    BrightnessParams* params = reinterpret_cast<BrightnessParams *>(data);
    if (params == nullptr) {
        return;
    }
    JSIValue args = params->args;
    JSIValue thisVal = params->thisVal;

    uint8_t mode = 0;
    bool success = GetBrightnessMode(&mode);
    JSIValue result = JSI::CreateObject();
    if (success) {
        JSI::SetNumberProperty(result, "mode", static_cast<double>(mode));
        SuccessCallBack(thisVal, args, result);
    } else {
        FailCallBack(thisVal, args, -1);
    }

    JSI::ReleaseValueList(args, thisVal, result, ARGS_END);
    delete params;
}

void BrightnessModule::ExecuteSetKeepScreenOn(void* data)
{
    BrightnessParams* params = reinterpret_cast<BrightnessParams *>(data);
    if (params == nullptr) {
        return;
    }
    JSIValue args = params->args;
    JSIValue thisVal = params->thisVal;
    bool keepScreenOn = static_cast<uint8_t>(JSI::GetBooleanProperty(args, "keepScreenOn"));
    bool success = SetKeepScreenOn(keepScreenOn);
    JSIValue result = JSI::CreateObject();
    if (success) {
        JSI::SetBooleanProperty(result, "keepScreenOn", keepScreenOn);
        SuccessCallBack(thisVal, args, result);
    } else {
        FailCallBack(thisVal, args, -1);
    }

    JSI::ReleaseValueList(args, thisVal, result, ARGS_END);
    delete params;
}

bool BrightnessModule::SetScreenBrightness(uint8_t brightness)
{
    brightness_value = brightness;
    return true;
}

bool BrightnessModule::GetScreenBrightness(uint8_t* brightness)
{
    *brightness = brightness_value;
    return true;
}

bool BrightnessModule::SetBrightnessMode(uint8_t mode)
{
    brightness_mode = mode;
    return true;
}

bool BrightnessModule::GetBrightnessMode(uint8_t* mode)
{
    *mode = brightness_mode;
    return true;
}

bool BrightnessModule::SetKeepScreenOn(bool keepScreenOn)
{
    // 根据keepScreenOn设置屏幕是否常亮
    return true;
}

void BrightnessModule::SuccessCallBack(const JSIValue thisVal, const JSIValue args, JSIValue jsiValue)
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

void BrightnessModule::FailCallBack(const JSIValue thisVal, const JSIValue args, int ret)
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