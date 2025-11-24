#ifndef OHOS_UI_CONFIG_H
#define OHOS_UI_CONFIG_H

#include <cstdint>
#include <securec.h>

namespace OHOS {
static constexpr int16_t IMAGE_HEIGHT = 119;
static constexpr int16_t IMAGE_WIDTH = 180;
static constexpr int16_t LABLE_TITLE_HEIGHT = 120; // tail lable height
static constexpr int16_t LABLE_TAIL_HEIGHT = 60;
static constexpr int16_t APP_WIDTH_COUNT = 7;       // blank + app + blank + app + blank
static constexpr int16_t APP_HEIGHT_COUNT = 4;      // app + lable + app + lable
static constexpr int16_t MAX_VIEWGROUP = 3;         // swipe window count
static constexpr int16_t APP_ROW_COUNT = 2;         // a swipe view app count in row
static constexpr int16_t APP_COL_COUNT = 3;         // a sswipe view app count in col
static constexpr int16_t LAUNCHER_FOND_ID = 16;     // other view fond id
static constexpr int16_t APP_FOND_ID = 16;          // app name fond id
static constexpr int16_t BIGLAUNCHER_FOND_ID = 48;  // time big fond id
static constexpr int16_t TOTAL_OPACITY = 0;         // transparent
static constexpr int16_t HALF_OPACITY = 50;         // diaphanous
static constexpr int16_t UN_OPACITY = 255;          // opaque
static constexpr int16_t BUTTON_RADIUS = 20;        // app icon radius
static constexpr int16_t LABLE_RADIUS = 0;          // lable icon radius
static constexpr int16_t TITLE_LABLE_OPACITY = 255; // translucent
static constexpr int16_t GROUP_VIEW_RADIUS = 20;    // view radius

#ifndef TMP_BUF_SIZE
#define TMP_BUF_SIZE 128
#endif

#define TABLE_BACKGROUND "data/flower1.png"
#define FOND_PATH "HarmonyOS_Sans_Regular.ttf"
} // namespace OHOS
#endif
