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


#include "ui_progress_test.h"


using namespace OHOS;

static int font_size = 20;

static pthread_mutex_t UiProgressDemo::mutex_ = PTHREAD_MUTEX_INITIALIZER;
static UiProgressDemo *UiProgressDemo::instance_ = nullptr;

static UiProgressDemo *UiProgressDemo::GetInstance()
{
    if (UiProgressDemo::instance_ == nullptr) {
        pthread_mutex_lock(&UiProgressDemo::mutex_);
        UiProgressDemo::instance_ = new UiProgressDemo();
        pthread_mutex_unlock(&UiProgressDemo::mutex_);
    }
    return UiProgressDemo::instance_;

}

UiProgressDemo::~UiProgressDemo()
{
   
    if (boxProgress_ != nullptr) {
        delete boxProgress_;
        boxProgress_ = nullptr;
    }
    if (circleProgress_ != nullptr) {
        delete circleProgress_;
        circleProgress_ = nullptr;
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
void UiProgressDemo::TearDown()
{
    //移除页面
    RootView::GetInstance()->Remove(mContainer);
    //销毁子部件
    DeleteChildren(mContainer);
    mContainer = nullptr;
}


void UiProgressDemo::DeleteChildren(UIView* view)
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
    }
}

void UiProgressDemo::Start()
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
    mContainer->SetStyle(STYLE_BACKGROUND_COLOR, Color::Black().full);
    RootView::GetInstance()->Add(mContainer);

    boxProgress_ = new UIBoxProgress();
    boxProgress_->SetPosition(width * 0.2, 100, width* 0.6, 20); // 10: x 10: y 100: width 10: height
    boxProgress_->SetValue(value_);                 // 20: value
    boxProgress_->SetOnClickListener(this);
    boxProgress_->SetBackgroundStyle(STYLE_BACKGROUND_COLOR, Color::Red().full);
    boxProgress_->SetForegroundStyle(STYLE_BACKGROUND_COLOR, Color::Green().full);
    boxProgress_->SetStyle(STYLE_BORDER_COLOR, Color::Yellow().full);
    mContainer->Add(boxProgress_);
    // boxProgress_->LayoutCenterOfParent();

    circleProgress_ = new UICircleProgress();
    circleProgress_->SetPosition(10, 10, 150, 150);    // 10: x 10:y 150:width 150: height
    circleProgress_->SetCenterPosition(75, 75);        // 75: position x 75: position y
    circleProgress_->SetRadius(50);                    // 50: radius
    circleProgress_->SetValue(value2_);                     // 20: value
    circleProgress_->SetStyle(STYLE_PADDING_LEFT, 10); // 10: value
    circleProgress_->SetStyle(STYLE_PADDING_TOP, 5);   // 5: value
    boxProgress_->SetOnClickListener(this);
    mContainer->Add(circleProgress_);
    circleProgress_->LayoutCenterOfParent();

    btn2_ = new UILabelButton();
    btn2_->SetPosition(width * 0.5 - 75 , hight - 90, 150, 60);
    btn2_->SetText("下一个用例");
    btn2_->SetOnClickListener(this);
    btn2_->SetStyle(STYLE_BACKGROUND_COLOR, Color::Orange().full);
    mContainer->Add(btn2_);

    RootView::GetInstance()->Invalidate();
}

void UiProgressDemoStart(void)
{
    UiProgressDemo::GetInstance()->Start();
}

bool UiProgressDemo::OnClick(UIView &view, const ClickEvent &event)
{
    printf("***!!! UiProgressDemo::OnClick !!!***\n");
    if (&view == boxProgress_) {
        value_ += 5;
        if(value_ > 100)
        {
            value_ = 0;
        }
    } else if (&view == circleProgress_) {
        value2_ += 5;
        if(value2_ > 100)
        {
            value2_ = 0;
        }
    }
    

    if (&view == btn2_) {
        UiProgressDemo::GetInstance()->TearDown();
        UiPickerDemoStart();
    }

    RootView::GetInstance()->Invalidate();
    return true;
}