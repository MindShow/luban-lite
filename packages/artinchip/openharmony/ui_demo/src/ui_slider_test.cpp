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


#include "ui_slider_test.h"

using namespace OHOS;

static int font_size = 20;

static pthread_mutex_t UiSliderDemo::mutex_ = PTHREAD_MUTEX_INITIALIZER;
static UiSliderDemo *UiSliderDemo::instance_ = nullptr;

static UiSliderDemo *UiSliderDemo::GetInstance()
{
    if (UiSliderDemo::instance_ == nullptr) {
        pthread_mutex_lock(&UiSliderDemo::mutex_);
        UiSliderDemo::instance_ = new UiSliderDemo();
        pthread_mutex_unlock(&UiSliderDemo::mutex_);
    }
    return UiSliderDemo::instance_;

}

UiSliderDemo::~UiSliderDemo()
{
   
    if (slider_ != nullptr) {
        delete slider_;
        slider_ = nullptr;
    }
    if (btn2_ != nullptr) {
        delete btn2_;
        btn2_ = nullptr;
    }
    
    if(mContainer != nullptr) { 
        delete mContainer;
        mContainer = nullptr; 
    }
}

//移除销毁页面并去除按键监听
void UiSliderDemo::TearDown()
{
    mContainer->Remove(btn2_);
    mContainer->Remove(slider_);
    //销毁子部件
    DeleteChildren(mContainer);
    //移除页面
    RootView::GetInstance()->Remove(mContainer);
    mContainer = nullptr;

    if (slider_ != nullptr) {
        delete slider_;
        slider_ = nullptr;
    }
    if (btn2_ != nullptr) {
        delete btn2_;
        btn2_ = nullptr;
    }
}


void UiSliderDemo::DeleteChildren(UIView* view)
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

void UiSliderDemo::Start()
{
    int width = Screen::GetInstance().GetWidth();
    int hight = Screen::GetInstance().GetHeight();
    RootView* rootView = RootView::GetInstance();
    if(nullptr == rootView) return;
    rootView->SetPosition(0, 0);
    rootView->Resize(width, hight);
    rootView->SetStyle(STYLE_BACKGROUND_COLOR, Color::Black().full);

    mContainer = new UIViewGroup(); // 页面容器
    if(nullptr == mContainer) return;
    mContainer->SetPosition(0, 0);
    mContainer->Resize(width, hight);
    mContainer->SetStyle(STYLE_BACKGROUND_COLOR, Color::Red().full);
    RootView::GetInstance()->Add(mContainer);

    slider_ = new UISlider();
    slider_->SetPosition(10, 10, 50, 280); // 10:position x; 10: position y; 50: width; 300: height
    slider_->SetValidHeight(250);          // 250: valid height;
    slider_->SetValue(20);                 // 20:  progress bar current value
    slider_->SetDirection(UISlider::Direction::DIR_BOTTOM_TO_TOP);
    slider_->SetBackgroundStyle(STYLE_BACKGROUND_COLOR, Color::Gray().full);

    mContainer->Add(slider_);
    slider_->LayoutCenterOfParent();
    
    btn2_ = new UILabelButton();
    btn2_->SetPosition(width * 0.5 - 75 , hight - 90, 150, 60);
    btn2_->SetText("下一个用例");
    btn2_->SetOnClickListener(this);
    btn2_->SetStyle(STYLE_BACKGROUND_COLOR, Color::Orange().full);
    mContainer->Add(btn2_);

    RootView::GetInstance()->Invalidate();
}

void UiSliderDemoStart(void)
{
    UiSliderDemo::GetInstance()->Start();
}

bool UiSliderDemo::OnClick(UIView &view, const ClickEvent &event)
{
    printf("***!!! UiSliderDemo::OnClick !!!***\n");
    if (&view == btn2_) {
        UiSliderDemo::GetInstance()->TearDown();
        UiSwiperDemoStart();
    }
    RootView::GetInstance()->Invalidate();
    return true;
}
