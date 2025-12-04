#include "rtthread.h"
#include <new>
#include <cstring>
#include "jsi_types.h"
#include "jsi.h"
#include "nfc_module.h"

namespace OHOS {
namespace ACELite {

// 全局变量定义
std::vector<HceInstance> g_instances;
int g_nextInstanceId = 0;

JSIValue NfcModule::CreateHceService(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum)
{
    // 创建新的实例ID
    int instanceId = g_nextInstanceId++;
    
    // 确保实例存储有足够空间
    if (g_instances.size() <= instanceId) {
        g_instances.resize(instanceId + 10);
    }
    
    // 初始化新实例
    g_instances[instanceId] = HceInstance();
    g_instances[instanceId].isRunning = false;
    g_instances[instanceId].onCallback = JSI::CreateUndefined();
    
    rt_kprintf("HceService instance created with ID: %d\n", instanceId);
    
    // 在 thisVal 上设置实例标识
    JSI::SetNumberProperty(thisVal, "__instanceId__", instanceId);
    
    // 返回 thisVal
    return JSI::AcquireValue(thisVal);
}

JSIValue NfcModule::StartHCE(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum)
{
    // 获取实例ID
    int instanceId = JSI::GetNumberProperty(thisVal, "__instanceId__");
    
    if (instanceId < 0 || instanceId >= g_instances.size()) {
        rt_kprintf("Error: Invalid instance ID: %d\n", instanceId);
        return JSI::CreateBoolean(false);
    }
    
    // 检查参数
    if (argsNum < 1 || !JSI::ValueIsArray(args[0])) {
        rt_kprintf("Error: Missing or invalid AID list parameter\n");
        return JSI::CreateBoolean(false);
    }

    std::vector<std::string> aidList;
    uint32_t  length  = JSI::GetArrayLength(args[0]);
    for (uint32_t i = 0; i < length; i++) {
        JSIValue item = JSI::GetPropertyByIndex(args[0], i);
        aidList.push_back(JSI::ValueToString(item));
        JSI::ReleaseValue(item);
    }

    // 更新实例状态
    HceInstance& instance = g_instances[instanceId];
    instance.aidList = aidList;
    instance.isRunning = true;
    
    // 输出调试信息
    rt_kprintf("HCE service started for instance %d\n", instanceId);
    rt_kprintf("Registered AIDs:\n");
    for (const auto& aid : aidList) {
        rt_kprintf("  %s\n", aid.c_str());
    }


    return JSI::CreateBoolean(true);
}

JSIValue NfcModule::On(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum)
{
    // 参数检查
    if (argsNum < 2) {
        rt_kprintf("Error: On method requires 2 arguments\n");
        return JSI::CreateUndefined();
    }

    const char* event = JSI::ValueToString(args[0]);
    if (strcmp(event, "hceCmd") != 0) {
        return JSI::CreateUndefined();
    }

    // 检查回调函数
    if (!JSI::ValueIsFunction(args[1])) {
        rt_kprintf("Error: Second argument must be a function\n");
        return JSI::CreateUndefined();
    }

     // 获取实例ID
    int instanceId = JSI::GetNumberProperty(thisVal, "__instanceId__");
    if (instanceId < 0 || instanceId >= g_instances.size()) {
        rt_kprintf("Error: Invalid instance ID: %d\n", instanceId);
        return JSI::CreateUndefined();
    }

     // 保存回调函数
    HceInstance& instance = g_instances[instanceId];
    if (JSI::ValueIsFunction(instance.onCallback)) {
        JSI::ReleaseValue(instance.onCallback);
    }
    instance.onCallback = JSI::AcquireValue(args[1]);
    
    rt_kprintf("HCE command callback registered for instance %d\n", instanceId);
    // 模拟接收APDU命令（用于测试）
    SimulateHceCommand(instanceId);
    return JSI::CreateUndefined(); // on() 无返回值
}

JSIValue NfcModule::SendResponse(const JSIValue thisVal, const JSIValue* args, uint8_t argsNum)
{
    if (args == nullptr || argsNum == 0 || !JSI::ValueIsArray(args[0])) {
        rt_kprintf("Error: SendResponse requires an array argument\n");
        return JSI::CreateBoolean(false);
    }

    // 获取实例ID
    int instanceId = JSI::GetNumberProperty(thisVal, "__instanceId__");
    if (instanceId < 0 || instanceId >= g_instances.size()) {
        rt_kprintf("Error: Invalid instance ID: %d\n", instanceId);
        return JSI::CreateBoolean(false);
    }

    // 检查服务是否运行
    if (!g_instances[instanceId].isRunning) {
        rt_kprintf("Error: HCE service not running for instance %d\n", instanceId);
        return JSI::CreateBoolean(false);
    }

    std::vector<uint32_t> response;
    uint32_t  length  = JSI::GetArrayLength(args[0]);
    for (uint32_t i = 0; i < length; i++) {
        JSIValue item = JSI::GetPropertyByIndex(args[0], i);
        response.push_back(JSI::ValueToNumber(item));
        JSI::ReleaseValue(item);
    }

    return JSI::CreateBoolean(true);
}

JSIValue NfcModule::StopHCE(const JSIValue thisVal, const JSIValue *args, uint8_t argsNum)
{
    // 获取实例ID
    int instanceId = JSI::GetNumberProperty(thisVal, "__instanceId__");
    
    if (instanceId < 0 || instanceId >= g_instances.size()) {
        return JSI::CreateBoolean(false);
    }
    
    // 停止服务
    HceInstance& instance = g_instances[instanceId];
    instance.isRunning = false;
    instance.aidList.clear();
    
    // 清理回调
    if (JSI::ValueIsFunction(instance.onCallback)) {
        JSI::ReleaseValue(instance.onCallback);
        instance.onCallback = JSI::CreateUndefined();
    }
    
    rt_kprintf("HCE service stopped for instance %d\n", instanceId);
    
    return JSI::CreateBoolean(true);
}

void NfcModule::SimulateHceCommand(int instanceId)
{
    if (instanceId < 0 || instanceId >= g_instances.size()) {
        return;
    }
    
    HceInstance& instance = g_instances[instanceId];
    if (!JSI::ValueIsFunction(instance.onCallback)) {
        return;
    }
    
    // 延迟模拟命令接收
    rt_thread_mdelay(100);
    
    // 模拟APDU选择命令
    std::vector<uint8_t> simulatedCommand = {
        0x00, 0xA4, 0x04, 0x00, 0x07, 0xF0, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06
    };
    
    // 创建JSI数组
    JSIValue jsCommand = JSI::CreateArray(simulatedCommand.size());
    for (size_t i = 0; i < simulatedCommand.size(); i++) {
        JSI::SetPropertyByIndex(jsCommand, i, JSI::CreateNumber(simulatedCommand[i]));
    }
    
    // 调用JavaScript回调
    JSIValue callbackArgs[1] = { jsCommand };
    JSI::CallFunction(instance.onCallback, JSI::CreateUndefined(), callbackArgs, 1);
    
    // 清理
    JSI::ReleaseValue(jsCommand); 
    
    rt_kprintf("Simulated HCE command sent to instance %d\n", instanceId);
}

} // namespace ACELite
} // namespace OHOS