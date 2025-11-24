
#include "native_ability.h"
#include "ohos_init.h"
#include "main_ability_slice.h"
#include "bms_msg_mgr.h"

static void InstallAbilityV1() {
    OHOS::NATIVELite::NativeAbility::GetInstance().InstallAbility();
}
#ifndef OHOS_UIMAIN_TEST
SYSEX_SERVICE_INIT_PRI(InstallAbilityV1, 0);
#endif

extern "C" {
    int InstallNativeAbility(const AbilityInfo *abilityInfo, const OHOS::AbilitySlite::SliteAbility *ability);
}

// 接收bms安装应用通知，用于刷新Launcher
static void AppInstallNotify() {
    // 主页面刷新
    OHOS::MainAbilitySlice::GetInstance()->RefreshAppListFromExternal();
}

namespace OHOS {
namespace NATIVELite {

pthread_mutex_t NativeAbility::mutex_ = PTHREAD_MUTEX_INITIALIZER;
NativeAbility *NativeAbility::instance_ = nullptr;

NativeAbility &NativeAbility::GetInstance(void)
{
    if (NativeAbility::instance_ == nullptr) {
        pthread_mutex_lock(&NativeAbility::mutex_);
        if (NativeAbility::instance_ == nullptr) {
            NativeAbility::instance_ = new NativeAbility("launcher");
        }
        pthread_mutex_unlock(&NativeAbility::mutex_);
    }   
    return *NativeAbility::instance_;
}

NativeAbility::NativeAbility(const char *bundleName) : SliteAbility(bundleName)
{
    isInitialized_ = false;
}

void NativeAbility::InstallAbility(void)
{
    InstallNativeAbility(nullptr, this);
    return;
}

void NativeAbility::OnCreate(const Want &want)
{
    SliteAbility::OnCreate(want);
}

void NativeAbility::OnForeground(const Want &want)
{
    if (!isInitialized_) {
        // 首次进入前进入通知注册，解决onCreate未调用的问题、
        RegisterAppInstallMsg(AppInstallNotify);
        // 首次进入前台，完全初始化
        OHOS::MainAbilitySlice::GetInstance()->OnStart();
        isInitialized_ = true;
    } else {
        // 非首次进入前台，只恢复显示
        OHOS::MainAbilitySlice::GetInstance()->OnResume();
    }

    SliteAbility::OnForeground(want);
}

void NativeAbility::OnBackground()
{
    // 进入后台时暂停UI，但不销毁
    if (isInitialized_) {
        OHOS::MainAbilitySlice::GetInstance()->OnPause();
    }

    SliteAbility::OnBackground();
}

void NativeAbility::OnDestroy()
{
    // 只有销毁时才完全清理
    if (isInitialized_) {
        OHOS::MainAbilitySlice::GetInstance()->OnStop();
        isInitialized_ = false;
    }
    // 清理消息注册
    UnregisterAppInstallMsg();
    SliteAbility::OnDestroy();
}

void NativeAbility::HandleExtraMessage(const AbilitySlite::SliteAbilityInnerMsg &innerMsg)
{
    switch (innerMsg.msgId) {
        case AbilitySlite::SliteAbilityMsgId::BACKPRESSED:
            break;
        case AbilitySlite::SliteAbilityMsgId::ASYNCWORK: {
            break;
        }
        case AbilitySlite::SliteAbilityMsgId::TE_EVENT:
            break;
        default:
            break;
    }
}

} // namespace NATIVELite
} // namespace OHOS