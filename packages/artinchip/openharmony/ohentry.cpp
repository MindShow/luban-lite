#include <rtthread.h>


#define DBG_TAG "ohentry"
#define DBG_LEVEL DBG_INFO

#include "rtdbg.h"
#include "ohos_init.h"
#include "ui_main.h"
#include "ui_test.h"
#include "hilog_lite_adaptor.h"

void RunApp()
{
    OH_ADT_DEBUG("###### RunApp\n");
#ifdef OHOS_UIMAIN_TEST
    // UiButtonDemoStart();
    // UiLabelDemoStart();
    // AnimatorDemoStart();
    // UiQrcodeDemoStart();
    UiImageDemoStart();
    // UiProgressDemoStart();
    // UiPickerDemoStart();
    // UiListDemoStart();
#endif
}

void AppEntry(void)
{
    OH_ADT_DEBUG("###### AppEntry\n");
#ifdef AIC_STARTUP_UI_SHOW
    rt_thread_mdelay(100);
#endif
#ifdef OHOS_UIMAIN_TEST
    OH_ADT_DEBUG("###### AppEntry UiMain");
    UiMain();
#endif
    RunApp();
}

APP_FEATURE_INIT(AppEntry);

// INIT_LATE_APP_EXPORT(AppEntry);