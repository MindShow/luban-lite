#include "bundle_manager.h"
#include "bundle_install_msg.h"

#include <ohos_init.h>
#include <stdio.h>
#include "bms_msg_mgr.h"

#ifndef SYSTEM_JS_APP_PATH
#define SYSTEM_JS_APP_PATH  "/data/system/ace/vendor/"
#endif

static const char * const app_lists[] = {
    "cals.bin"
};

void InstallerCallbackFunction(const uint8_t resultCode, const void *resultMessage) {
    // 这里可以处理安装结果，比如打印日志或者更新UI
    printf("Installation result code: %d, message: %s\n", resultCode, (char*)resultMessage);
    notifyInstallMsg();
}

extern "C" {
    __attribute__((used))
    void PreInstallApp() {
        printf("enter PreInstallApps \n");
        PreAppList* preAppList = InitPreAppInfo();
        for (size_t i = 0; i < sizeof(app_lists) / sizeof(app_lists[0]); i++) {
            char hapFilePath[256];
            snprintf(hapFilePath, sizeof(hapFilePath), "%s%s", SYSTEM_JS_APP_PATH, app_lists[i]);
            printf("enter PreInstallApps hapFilePath = %s\n", hapFilePath);
            InsertPreAppInfo(hapFilePath, preAppList);
        }
        SetPreAppInfo(preAppList);
        // 链表由OHOS分配并管理内存不做释放
        
        // 触发preinstallbundle，此处保证AMS启动触发/user/ace/etc/bundles目录创建，预置安装环境
        RegisterInstallerCallback(InstallerCallbackFunction);
    }
}
// 在app.feature注入，bms service相关feature已完成注册
APP_FEATURE_INIT(PreInstallApp);