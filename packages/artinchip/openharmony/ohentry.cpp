#include <rtthread.h>


#define DBG_TAG "ohentry"
#define DBG_LEVEL DBG_INFO

#include "rtdbg.h"
#include "ohos_init.h"
#include "ui_main.h"
#include "ui_test.h"


void RunApp()
{
    LOG_I("###### RunApp");

    UiButtonDemoStart();

}

void AppEntry(void)
{
    LOG_I("###### AppEntry");
    // RunApp();
    UiMain();
}

// APP_FEATURE_INIT(AppEntry);

// extern int lvgl_thread_init(void);
INIT_LATE_APP_EXPORT(AppEntry);