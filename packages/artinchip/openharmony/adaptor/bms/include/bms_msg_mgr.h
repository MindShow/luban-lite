#ifndef __BMS_MSG_MGR_H
#define __BMS_MSG_MGR_H

// 应用安装及刷新后，消息通知，用于刷新安装包信息通知，用于中转通知
#ifdef __cplusplus
extern "C" {
#endif

// 回调函数类型
typedef void (*AppInstallMsg)(void);

void RegisterAppInstallMsg(AppInstallMsg callback);

void UnregisterAppInstallMsg(void);

// 给安装方进行调用通知
void notifyInstallMsg(void);

#ifdef __cplusplus
}
#endif
#endif  // __BMS_MSG_MGR_H