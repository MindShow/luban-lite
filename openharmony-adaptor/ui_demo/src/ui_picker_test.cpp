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


#include "ui_picker_test.h"


using namespace OHOS;

static int font_size = 20;

static pthread_mutex_t UiPickerDemo::mutex_ = PTHREAD_MUTEX_INITIALIZER;
static UiPickerDemo *UiPickerDemo::instance_ = nullptr;

static UiPickerDemo *UiPickerDemo::GetInstance()
{
    if (UiPickerDemo::instance_ == nullptr) {
        pthread_mutex_lock(&UiPickerDemo::mutex_);
        UiPickerDemo::instance_ = new UiPickerDemo();
        pthread_mutex_unlock(&UiPickerDemo::mutex_);
    }
    return UiPickerDemo::instance_;

}

UiPickerDemo::~UiPickerDemo()
{
   
    if (picker3_ != nullptr) {
        delete picker3_;
        picker3_ = nullptr;
    }
    if (picker2_ != nullptr) {
        delete picker2_;
        picker2_ = nullptr;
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
void UiPickerDemo::TearDown()
{
    mContainer->Remove(picker2_);
    mContainer->Remove(picker3_);
    mContainer->Remove(btn2_);
    //销毁子部件
    DeleteChildren(mContainer);
    //移除页面
    RootView::GetInstance()->Remove(mContainer);

    if (picker3_ != nullptr) {
        delete picker3_;
        picker3_ = nullptr;
    }
    if (picker2_ != nullptr) {
        delete picker2_;
        picker2_ = nullptr;
    }
    if (btn2_ != nullptr) {
        delete btn2_;
        btn2_ = nullptr;
    }
    
    mContainer = nullptr;
}


void UiPickerDemo::DeleteChildren(UIView* view)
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

void UiPickerDemo::Start()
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

    if (picker3_ == nullptr) {
        picker3_ = new UIPicker();
    }
    picker3_->SetPosition(width/4, 30, width/2, hight/3); // 390: x-coordinate
    picker3_->SetFontId(16, 18);                           // 16:back font id 18:high light font id
    picker3_->SetItemHeight(50);                           // 50: height
    picker3_->SetTextColor(Color::Gray(), Color::Red());
    picker3_->SetValues(-5, 20); // -5: start 20:end
    picker3_->SetTextFormatter(new TextFormatter());

    mContainer->Add(picker3_);
    
    if (picker2_ == nullptr) {
        picker2_ = new UITimePicker();
    }
    picker2_->EnableSecond(true);
    picker2_->SetPosition(width/4, hight/2 - 20, width/2, hight / 3); // 652: x-coordinate, 40: offset
    picker2_->SetItemHeight(50);                                           // 50 height

    picker2_->SetSelected("12:20:30");
    mContainer->Add(picker2_);
    
    btn2_ = new UILabelButton();
    btn2_->SetPosition(width * 0.5 - 75 , hight - 90, 150, 60);
    btn2_->SetText("下一个用例");
    btn2_->SetOnClickListener(this);
    btn2_->SetStyle(STYLE_BACKGROUND_COLOR, Color::Orange().full);
    mContainer->Add(btn2_);

    RootView::GetInstance()->Invalidate();
}

void UiPickerDemoStart(void)
{
    UiPickerDemo::GetInstance()->Start();
}

bool UiPickerDemo::OnClick(UIView &view, const ClickEvent &event)
{
    printf("***!!! UiPickerDemo::OnClick !!!***\n");
    if (&view == btn2_) {
        UiPickerDemo::GetInstance()->TearDown();
        UiSliderDemoStart();
    }
    RootView::GetInstance()->Invalidate();
    return true;
}
