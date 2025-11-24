#include "bms_msg_mgr.h"
#include "bundle_install_msg.h"

// 当前暂时只支持一个消息订阅，有多路通知可自行修改
static AppInstallMsg g_appinstallmsg = NULL;

void RegisterAppInstallMsg(AppInstallMsg callback){
    g_appinstallmsg = callback;
}

void UnregisterAppInstallMsg(void) {
    g_appinstallmsg = NULL;
}

void notifyInstallMsg(void) {
    rt_kprintf("notifyInstallMsg 0\n");
    if (g_appinstallmsg != NULL) {
        rt_kprintf("notifyInstallMsg 1\n");
        g_appinstallmsg();
    }
}