/*
 * @Author: chenkun25184 chenkun25184@talkweb.com.cn
 * @Date: 2023-08-25 23:39:32
 * @LastEditors: chenkun25184 chenkun25184@talkweb.com.cn
 * @LastEditTime: 2023-08-25 23:39:39
 * @FilePath: /L0/foundation/graphic/ui/test/demo/src/ui_animator_test.cpp
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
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

#include "ui_animator_test.h"
#include "ui_button_test.h"
#include "gfx_utils/graphic_log.h"

using namespace OHOS;

static pthread_mutex_t UiAnimalDemo::mutex_ = PTHREAD_MUTEX_INITIALIZER;
static UiAnimalDemo *UiAnimalDemo::instance_ = nullptr;

static UiAnimalDemo *UiAnimalDemo::GetInstance()
{
    if (UiAnimalDemo::instance_ == nullptr) {
        pthread_mutex_lock(&UiAnimalDemo::mutex_);
        UiAnimalDemo::instance_ = new UiAnimalDemo();
        pthread_mutex_unlock(&UiAnimalDemo::mutex_);
    }
    return UiAnimalDemo::instance_;

}

// 定时器回调函数
void UiAnimalDemo::UIOneSecondCB(void* arg)
{
    UiAnimalDemo::GetInstance()->TearDown();
    UiButtonDemoStart(); // 组件循环测试
}

void UiAnimalDemo::DeleteChildren(UIView* view)
{
    if (view == nullptr) {
        return;
    }
    while (view != nullptr) {
        UIView* tempView = view;
        view = view->GetNextSibling();
        if (tempView->IsViewGroup() && (tempView->GetViewType() != UI_DIGITAL_CLOCK)) {
            DeleteChildren(static_cast<UIViewGroup*>(tempView)->GetChildrenHead());
        }
        if (tempView->GetParent()) {
            static_cast<UIViewGroup*>(tempView->GetParent())->Remove(tempView);
        }
        delete tempView;
        tempView = nullptr;
    }
}

//移除销毁页面并去除按键监听
void UiAnimalDemo::TearDown()
{
    mContainer->Remove(imageAnimator);
    //销毁子部件
    DeleteChildren(mContainer);
    //移除页面
    RootView::GetInstance()->Remove(mContainer);
    mContainer = nullptr;
    if (imageAnimator != nullptr) {
        delete imageAnimator;
        imageAnimator = nullptr;
    }
    
}

void UiAnimalDemo::Start()
{
    RootView* rootView = RootView::GetInstance();
    if(nullptr == rootView) return;
    rootView->SetPosition(0, 0);
    rootView->Resize(Screen::GetInstance().GetWidth(), Screen::GetInstance().GetHeight());
    rootView->SetStyle(STYLE_BACKGROUND_COLOR, Color::Black().full);

    mContainer = new UIViewGroup(); // 页面容器
    if(nullptr == mContainer) return;
    mContainer->SetPosition(0, 0);
    mContainer->Resize(240, 284);
    mContainer->SetStyle(STYLE_BACKGROUND_COLOR, Color::Black().full);
    RootView::GetInstance()->Add(mContainer);

    StartAnim();
    RootView::GetInstance()->Invalidate();
    mDelayTimer.Start();
}

//播放完成事件
void UiAnimalDemo::OnAnimatorStop(UIView& view) 
{
    // mDelayTimer.Start();
}

//开机动画序列帧代码
void  UiAnimalDemo::StartAnim()
{
    imageAnimator = new UIImageAnimatorView();
    if(nullptr == imageAnimator) return;
    imageAnimator->SetImageAnimatorSrc(mImageAnimatorInfo, FRAME_NUMBER, mTimeOfUpdate); // 24张图，间隔100ms播放完共2.4s
    imageAnimator->SetRepeat(true); // fasle:单次播放,true:循环播放
    imageAnimator->Start();
    mContainer->Add(imageAnimator);
    imageAnimator->SetAnimatorStopListener(this);//监听播放完成事件
}

void AnimatorDemoStart(void)
{
    UiAnimalDemo::GetInstance()->Start();
}
