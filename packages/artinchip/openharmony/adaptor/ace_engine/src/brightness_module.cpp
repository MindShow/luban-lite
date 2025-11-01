
#include <jsi_types.h>
#include <jsi.h>
// #include <sys/printk.h>


namespace OHOS {
namespace ACELite {

JSIValue setKeepScreenOn(const JSIValue thisVal, const JSIValue args[], uint8_t argsNum) {
    // todo 暂打桩待实际对接HAL适配保持屏幕常亮
    return thisVal;
}

void InitBrightnessModule(JSIValue exports) {

    JSI::SetModuleAPI(exports, "setKeepScreenOn", setKeepScreenOn);
}

} // namespace ACELite
} // namespace OHOS
