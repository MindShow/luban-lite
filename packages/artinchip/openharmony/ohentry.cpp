#include <rtthread.h>


#define DBG_TAG "ohentry"
#define DBG_LEVEL DBG_INFO

#include "rtdbg.h"
#include "ohos_init.h"
#include "ui_main.h"
#include "ui_test.h"


void RunApp()
{
    LOG_I("###### RunApp\n");
#ifdef OHOS_UIMAIN_TEST
    // UiButtonDemoStart();
    UiImageDemoStart();
    // AnimatorDemoStart();
    // UiQrcodeDemoStart();
#endif
}

void AppEntry(void)
{
    LOG_I("###### AppEntry\n");
#ifdef AIC_STARTUP_UI_SHOW
    rt_thread_mdelay(800);
#endif
#ifdef OHOS_UIMAIN_TEST
    LOG_I("###### AppEntry UiMain");
    UiMain();
#endif
    RunApp();
}

APP_FEATURE_INIT(AppEntry);

// INIT_LATE_APP_EXPORT(AppEntry);