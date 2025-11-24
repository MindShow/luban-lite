#ifndef __BUNDLE_INSTALL_UNINSTALL_H
#define __BUNDLE_INSTALL_UNINSTALL_H

#ifdef __cplusplus
extern "C" {
#endif
// 声明外部刷新函数
void RefreshLauncherAppList();
int install_bundle(int argc, char *argv[]);
int uninstall_bundle(int argc, char *argv[]);

#ifdef __cplusplus
}
#endif


#endif