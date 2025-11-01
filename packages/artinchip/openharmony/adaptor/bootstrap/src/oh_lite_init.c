#include <rtdef.h>
#include <rtthread.h>

#define DBG_TAG "oh_lite_init"
#define DBG_LEVEL DBG_INFO

#include <ulog.h>
#include "hilog_lite_adaptor.h"

// // init_ref.c
// // 强制引用各 .o 文件中的全局符号，确保 zinitcall 被提取
// __attribute__((used)) static volatile const void *g_refs[] = {
//     // 1. ability_mgr_service_slite.o
//     &_ZN4OHOS12AbilitySlite14g_amsSliteImplE,
// };

extern void OHOS_SystemInit(void);

int openharmony_lite_component_init() {
    LOG_I("[oh_bootstrap] enter openharmony_lite_component_init");

    BindHilog2RtLog();
    LOG_I("[oh_bootstrap] finish BindHilog2RtLog");

    OHOS_SystemInit();
    LOG_I("[oh_bootstrap] finish OHOS_SystemInit");
    return 0;
}

// 直接以宏注入看下情况
INIT_ENV_EXPORT(openharmony_lite_component_init); 