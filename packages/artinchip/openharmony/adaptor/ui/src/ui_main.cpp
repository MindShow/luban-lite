
#include "ui_main.h"
#include "display_device.h"
#include "touch_input.h"
#include "common/graphic_startup.h"
#include "common/image_decode_ability.h"
#include "common/input_device_manager.h"
#include "common/task_manager.h"
#include "global.h"
#include "ohos_init.h"

#ifdef __cplusplus
extern "C" {
#endif

#define DBG_TAG "ARKUI"
#define DBG_LEVEL DBG_INFO

#define FB_WIDTH  HORIZONTAL_RESOLUTION
#define FB_HEIGHT VERTICAL_RESOLUTION

static constexpr uint32_t UI_MAIN_TASK_DELAY = 5000;
static constexpr uint32_t ONE_SECOND = 1000;

#define FONT_MEM_LEN (912400)

static uint8_t g_fontMemBaseAddr[FONT_MEM_LEN];

#ifndef UI_THREAD_STACK_SIZE
#define UI_THREAD_STACK_SIZE (1024 * 64)
#endif /* UI_THREAD_STACK_SIZE */

// L2_NON_RET_BSS_SECT_BEGIN(fontMemBaseAddr)
// L2_NON_RET_BSS_SECT(fontMemBaseAddr, ALIGN(4) static uint8_t g_fontMemBaseAddr[FONT_MEM_LEN]); 
// L2_NON_RET_BSS_SECT_END

using namespace OHOS;

static void InitFontEngine()
{
    GRAPHIC_LOGD("InitFontEngine fontMemSize: 0x%x", FONT_MEM_LEN);
    GraphicStartUp::InitFontEngine(reinterpret_cast<uintptr_t>(g_fontMemBaseAddr),
                                   FONT_MEM_LEN, VECTOR_FONT_DIR, DEFAULT_VECTOR_FONT_FILENAME);
    // GLOBAL_ConfigLanguage("zh-CN");

#if ENABLE_ICU
    GraphicStartUp::InitLineBreakEngine(reinterpret_cast<uintptr_t>(g_icuMemBaseAddr), SHAPING_WORD_DICT_LENGTH,
                                        VECTOR_FONT_DIR, DEFAULT_LINE_BREAK_RULE_FILENAME);
#endif
}

static void InitImageDecodeAbility()
{
    uint32_t imageType = IMG_SUPPORT_BITMAP | OHOS::IMG_SUPPORT_JPEG | OHOS::IMG_SUPPORT_PNG;
    ImageDecodeAbility::GetInstance().SetImageDecodeAbility(imageType);
}

static void InitHal()
{
    rt_kprintf("###### InitHal begin \n");
    DisplayDevice *display = DisplayDevice::GetInstance();
    rt_kprintf("###### InitHal display \n");
    BaseGfxEngine::InitGfxEngine(display);
    rt_kprintf("###### InitHal InitGfxEngine \n");
    // TouchInput *touch = TouchInput::GetInstance();
    // rt_kprintf("###### InitHal touch \n");
    // InputDeviceManager::GetInstance()->Add(touch);
    // rt_kprintf("###### InitHal add \n");
}

void InitUiKit(void)
{
    rt_kprintf("###### InitUiKit begin \n");
    GraphicStartUp::Init();
    rt_kprintf("###### GraphicStartUp::Init end \n");
    // init display/input device
    InitHal();
    rt_kprintf("###### InitHal end \n");
    // init font engine
    InitFontEngine();
    rt_kprintf("###### InitFontEngine end \n");
    // init suppot image format
    InitImageDecodeAbility();
    rt_kprintf("###### InitImageDecodeAbility end \n");
}

void __attribute__((weak)) RunApp(void)
{
    rt_kprintf("RunApp default\n");
}

static void UiMainTask(void *arg)
{
    (void)arg;
    rt_kprintf("###### UiMainTask begin\n");
    // rt_thread_mdelay(UI_MAIN_TASK_DELAY);
    
#ifdef ENABLE_ACE
    const ACELite::TEHandlingHooks hooks = {RenderTEHandler, nullptr};
    ACELite::ProductAdapter::RegTEHandlers(hooks);
#endif
#if ENABLE_FPS_SUPPORT
    uint32_t start = HALTick::GetInstance().GetTime();
#endif
    while (1) {
#ifdef ENABLE_ACE
        // Here render all js app in the same task.
        ACELite::ProductAdapter::DispatchTEMessage();
#endif
        // rt_kprintf("###### UiMainTask\n");
        // DisplayDevice::GetInstance()->UpdateFBBuffer();
        // rt_kprintf("###### UiMainTask 1\n");
        uint32_t temp = HALTick::GetInstance().GetTime();
        // rt_kprintf("###### UiMainTask 2\n");
        TaskManager::GetInstance()->TaskHandler();
        // rt_kprintf("###### UiMainTask 3\n");
        uint32_t time = HALTick::GetInstance().GetElapseTime(temp);
        // rt_kprintf("###### UiMainTask 4\n");
        if (time < DEFAULT_TASK_PERIOD) {
            rt_thread_mdelay(DEFAULT_TASK_PERIOD - time);
        }
#if ENABLE_FPS_SUPPORT
        if (HALTick::GetInstance().GetElapseTime(start) >= ONE_SECOND) {
            rt_kprintf("%u fps", (uint32_t)RenderManager::GetInstance().GetFPS());
            start = HALTick::GetInstance().GetTime();
        }
#endif
    }
    
}


void UiMain(void)
{
    rt_kprintf("###### UiMain begin \n");
    InitUiKit();
    rt_kprintf("###### InitUiKit end \n");
    // rt_kprintf("###### RunApp begin \n");
    // RunApp();
    // rt_kprintf("###### RunApp end \n");

    rt_thread_t tid;
    tid = rt_thread_create("ui_main", UiMainTask, RT_NULL, UI_THREAD_STACK_SIZE, 1, 16);
    if (tid != RT_NULL) {
        rt_thread_startup(tid);
        rt_kprintf("success to create UiMainTask\n");
    } 
    rt_kprintf("[arkui] Welcome to the arkui lib.\n");
}

#ifndef OHOS_UIMAIN_TEST
SYSEX_SERVICE_INIT(UiMain);
#endif

#ifdef __cplusplus
}
#endif