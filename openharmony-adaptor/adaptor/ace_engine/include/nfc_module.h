#ifndef NFC_MODULE_H
#define NFC_MODULE_H

#include <vector>
#include <string>
#include "jsi_types.h"
#include "jsi.h"
#include "js_async_work.h"
#include "non_copyable.h"

namespace OHOS {
namespace ACELite {

// HCE实例结构体
struct HceInstance {
    std::vector<std::string> aidList;
    bool isRunning = false;
    JSIValue onCallback = JSI::CreateUndefined();
};
    

class NfcModule final : public MemoryHeap {
public:
    ACE_DISALLOW_COPY_AND_MOVE(NfcModule);
    NfcModule() = default;
    ~NfcModule() = default;
    static JSIValue CreateHceService(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum);
    static JSIValue StartHCE(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum);
    static JSIValue StopHCE(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum);
    static JSIValue On(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum);
    static JSIValue SendResponse(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum);
private:
    static void SimulateHceCommand(int instanceId);

};

// 全局实例存储
extern std::vector<HceInstance> g_instances;
extern int g_nextInstanceId;

void InitNfcModule(JSIValue exports)
{
    JSIValue hceService = JSI::CreateObject();
    JSIValue constructor = JSI::CreateFunction(NfcModule::CreateHceService);
    JSIValue start = JSI::CreateFunction(NfcModule::StartHCE);
    JSIValue stop = JSI::CreateFunction(NfcModule::StopHCE);
    JSIValue on = JSI::CreateFunction(NfcModule::On);
    JSIValue sendResponse = JSI::CreateFunction(NfcModule::SendResponse);

    JSI::SetNamedProperty(hceService, "startHCE", start);
    JSI::SetNamedProperty(hceService, "stopHCE", stop);
    JSI::SetNamedProperty(hceService, "on", on);
    JSI::SetNamedProperty(hceService, "sendResponse", sendResponse);

    JSI::SetNamedProperty(constructor, "prototype", hceService);
    JSI::SetNamedProperty(exports, "HceService", constructor);

    //  // 释放临时变量
    // JSI::ReleaseValueList(hceService, constructor, start, stop, on, sendResponse, ARGS_END);
}

} //namespace ACELite
} //namespace OHOS
#endif // NFC_MODULE_H
