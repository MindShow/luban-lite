/*
 * Copyright (c) 2020-2023 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/**
 * @addtogroup BundleManager
 * @{
 *
 * @brief Provides structures and functions for managing application bundles and obtaining application information.
 *
 * You can use functions provided by this module to install, update, or uninstall an application, obtain
 * {@link AbilityInfo} and {@link BundleInfo} about an application, and obtain the bundle name of an application
 * based on the application's user ID (UID).
 *
 * @since 1.0
 * @version 1.0
 */

/**
 * @file bundle_manager.h
 *
 * @brief Declares functions used for managing application bundles and obtaining bundle information.
 *
 * You can use functions provided in this file to install, update, or uninstall an application, obtain
 * {@link AbilityInfo} and {@link BundleInfo} about an application, obtain the bundle name of an application based
 * on the application's user ID (UID), and obtain {@link BundleInfo} objects of all applications or keep-alive
 * applications in the system.
 *
 * @since 1.0
 * @version 1.0
 */
#ifndef OHOS_BUNDLEMANAGER_INTERFACE_H
#define OHOS_BUNDLEMANAGER_INTERFACE_H

#include "install_param.h"
#include "stdint.h"
#include "want.h"
#include "bundle_info.h"
#include <ohos_mem_pool.h>

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

typedef enum {
    BUNDLE_INSTALL_DOING = 0,
    BUNDLE_INSTALL_OK = 1,
    BUNDLE_INSTALL_FAIL = 2,
    BUNDLE_UNINSTALL_DOING = 3,
    BUNDLE_UNINSTALL_OK = 4,
    BUNDLE_UNINSTALL_FAIL = 5
} InstallState;

typedef struct {
    char *bundleName;
    char *label;
    char *smallIconPath;
    char *bigIconPath;
    InstallState installState;
    uint8_t installProcess;
    uint8_t actionService;
} BundleInstallMsg;

typedef struct {
    char bundleName[128];
    char label[255];
    char smallIconPath[255];
    char bigIconPath[255];
} BundleData;

// nullptr为c++11定义，此处为综合混杂代码直接使用NULL替换
#define AdapterFree(a) \
    do { \
        if (a != NULL) { \
            (void) OhosFree((void *)a); \
            a = NULL; \
        } \
    } while (0)

int32_t APPVERI_SetDebugMode(bool mode);

typedef void (*InstallerCallback)(const uint8_t resultCode, const void *resultMessage);

bool Install(const char *hapPath, const InstallParam *installParam, InstallerCallback installerCallback);

bool Uninstall(const char *bundleName, const InstallParam *installParam, InstallerCallback installerCallback);

uint8_t GetBundleInfo(const char *bundleName, int32_t flags, BundleInfo *bundleInfo);

uint8_t GetBundleInfos(const int flags, BundleInfo **bundleInfos, int32_t *len);

// 原有接口未对外暴露，对应实现在foundation/bundlemanager/bundle_framework_lite/frameworks/bundle_lite/src/slite/bundle_manager_inner.cpp，增加该接口
bool RegisterInstallerCallback(InstallerCallback installerCallback);


bool RegisterEvent(InstallerCallback installerCallback);

bool UnregisterEvent(InstallerCallback installerCallback);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */
#endif /* OHOS_BUNDLEMANAGER_INTERFACE_H */
/** @} */