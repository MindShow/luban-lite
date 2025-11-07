#include <rtthread.h>
#include "securec.h"
#include "stdio.h"
#include "string.h"
#include <ulog.h>

// bms
#include "bundle_install_uninstall.h"
#include "install_param.h"
#include "bundle_manager.h"

#include "main_ability_slice.h"

extern "C" {
// 实现RefreshLauncherAppList函数
void RefreshLauncherAppList()
{
    OHOS::MainAbilitySlice::GetInstance()->RefreshAppListFromExternal();
}

static void ReceiveCallback(const uint8_t resultCode, const void*resultMessage)
{
  BundleInstallMsg *installMsg = (BundleInstallMsg *)resultMessage;
  if (resultCode == 0) {
    BundleData bundleData;
    memset_s(&bundleData, sizeof(BundleData), 0, sizeof(BundleData));
    strncpy_s(bundleData.bundleName, 128, installMsg->bundleName, 128);
    LOG_I("resultCode = 0x%x", resultCode);
    LOG_I("bundleData.bundleName = %s", bundleData.bundleName);

    RefreshLauncherAppList();
  } else {
    LOG_I("resultCode = 0x%x\n", resultCode);
  }
  AdapterFree(installMsg);
}

int install_bundle(int argc, char *argv[])
{
    if (argc != 2) {
        LOG_I("Usage: install_bundle <file_path>");
        LOG_I("Example: install_bundle /calc_hisi_signed.bin");
        return -1;
    }

    const char *filePath = argv[1];
    InstallParam installParam;
    installParam.installLocation = 1;
    installParam.keepData = false;

    LOG_I("InstallThirdPartyBundle: %s", filePath);
    bool result = Install(filePath, &installParam, ReceiveCallback);
    if (result) {
        LOG_I("Install request sent successfully.");
    } else {
        LOG_I("Install request failed.");
    }

    return 0;
}

int uninstall_bundle(int argc, char *argv[])
{
    if (argc != 2) {
        LOG_I("Usage: uninstall_bundle <bundle_name>");
        LOG_I("Example: uninstall_bundle com.openharmony.calculator");
        return -1;
    }

    const char *bundleName = argv[1];
    InstallParam installParam;
    installParam.installLocation = 1;
    installParam.keepData = false;

    LOG_I("UninstallThirdPartyBundle: %s", bundleName);
    bool result = Uninstall(bundleName, &installParam, ReceiveCallback);
    if (result) {
        LOG_I("Uninstall request sent successfully.");
    } else {
        LOG_I("Uninstall request failed.");
    }

    return 0;
}

MSH_CMD_EXPORT_ALIAS(install_bundle, install, Install third-party bundle);
MSH_CMD_EXPORT_ALIAS(uninstall_bundle, uninstall, Uninstall third-party bundle);

}


/*
# 安装应用
install_bundle rodata/cals.bin
install rodata/cals.bin

# 卸载应用
uninstall_bundle com.openharmony.calculator
uninstall com.openharmony.calculator
uninstall com.openharmony.calc

# 设置当前时间
set_date_time_cmd 2025 10 15 16 00 00
*/

