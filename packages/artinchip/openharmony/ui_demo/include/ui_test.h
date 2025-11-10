/*
* Copyright (c) 2023 Hunan OpenValley Digital Industry Development Co., Ltd.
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

#ifndef __UI_TEST_H__
#define __UI_TEST_H__

#include "components/root_view.h"
#include "components/ui_view_group.h"
#include "components/ui_label_button.h"
#include "common/screen.h"
#include "graphic_config.h"
#include "hal_tick.h"
#include "graphic_timer.h"
#include "hilog_lite_adaptor.h"
#include <stdlib.h>
#include <pthread.h>


#define HARMONYOS_SANS_REGULAR "HarmonyOS_Sans_Regular.ttf"
// #define HARMONYOS_SANS_REGULAR "HarmonyOS_Sans_Bold.ttf"

extern void UiButtonDemoStart(void);
extern void UiImageDemoStart(void);
extern void UiLabelDemoStart(void);
extern void UiArcLabelDemoStart(void);
extern void AnimatorDemoStart(void);
extern void UiQrcodeDemoStart(void);
extern void UiChartPillarDemoStart(void);
extern void UiProgressDemoStart(void);
extern void UiPickerDemoStart(void);
extern void UiSliderDemoStart(void);
extern void UiSwiperDemoStart(void);
extern void UiListDemoStart(void);
extern void UiChartPolylineDemoStart(void);

#endif // __UI_TEST_H__
