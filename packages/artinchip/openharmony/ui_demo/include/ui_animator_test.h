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

#include "ui_test.h"

#include "components/ui_image_animator.h"

using namespace OHOS;

#define FRAME_1_IMAGE_PATH   "/data/Frame1.png"
#define FRAME_2_IMAGE_PATH   "/data/Frame2.png"
#define FRAME_3_IMAGE_PATH   "/data/Frame3.png"
#define FRAME_4_IMAGE_PATH   "/data/Frame4.png"
#define FRAME_5_IMAGE_PATH   "/data/Frame5.png"
#define FRAME_6_IMAGE_PATH   "/data/Frame6.png" // change these to your resource load path

class UiAnimalDemo :  public UIImageAnimatorView::AnimatorStopListener
{
public:
    static UiAnimalDemo *GetInstance()
    {
        static UiAnimalDemo instance;
        return &instance;
    }
    void Start();

private:
    UiAnimalDemo()  : mTimeOfUpdate(2), 
       mContainer(nullptr),
       mDelayTimer(3000, UiAnimalDemo::UIOneSecondCB, nullptr, false) {}

    ~UiAnimalDemo()
    {
        if (mContainer != nullptr) {
            delete mContainer;
            mContainer = nullptr;
        }
    }

    static void UIOneSecondCB(void* arg);
    void StartAnim();
    void OnAnimatorStop(UIView& view);
    void TearDown();
    void DeleteChildren(UIView* view);
    uint16_t mTimeOfUpdate;
    GraphicTimer mDelayTimer;
    UIViewGroup* mContainer; //主容器
    UIImageAnimatorView* imageAnimator = nullptr;

    const static int16_t  ANIMATION_X = 80;  //序列帧X坐标
    const static int16_t  ANIMATION_Y = 80;  //序列帧Y坐标
    const static int16_t   ANIMATION_WIDTH = 100;   //序列帧宽度
    const static int16_t   ANIMATION_HEIGHT = 100;   //序列帧高度
    const static int16_t   FRAME_NUMBER = 6; //序列帧张数

    ImageAnimatorInfo mImageAnimatorInfo[FRAME_NUMBER] = {//24帧序列帧动画
        {FRAME_1_IMAGE_PATH,  {ANIMATION_X, ANIMATION_Y}, ANIMATION_WIDTH, ANIMATION_HEIGHT, IMG_SRC_FILE_PATH},
        {FRAME_2_IMAGE_PATH,  {ANIMATION_X, ANIMATION_Y}, ANIMATION_WIDTH, ANIMATION_HEIGHT, IMG_SRC_FILE_PATH},
        {FRAME_3_IMAGE_PATH,  {ANIMATION_X, ANIMATION_Y}, ANIMATION_WIDTH, ANIMATION_HEIGHT, IMG_SRC_FILE_PATH},
        {FRAME_4_IMAGE_PATH,  {ANIMATION_X, ANIMATION_Y}, ANIMATION_WIDTH, ANIMATION_HEIGHT, IMG_SRC_FILE_PATH},
        {FRAME_5_IMAGE_PATH,  {ANIMATION_X, ANIMATION_Y}, ANIMATION_WIDTH, ANIMATION_HEIGHT, IMG_SRC_FILE_PATH},
        {FRAME_6_IMAGE_PATH,  {ANIMATION_X, ANIMATION_Y}, ANIMATION_WIDTH, ANIMATION_HEIGHT, IMG_SRC_FILE_PATH},
    };
};
