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

#include "ui_arc_label_test.h"
#include "ui_image_test.h"

using namespace OHOS;

static int font_size = 10;

static pthread_mutex_t UiArcLabelDemo::mutex_ = PTHREAD_MUTEX_INITIALIZER;
static UiArcLabelDemo *UiArcLabelDemo::instance_ = nullptr;

static UiArcLabelDemo *UiArcLabelDemo::GetInstance()
{
    if (UiArcLabelDemo::instance_ == nullptr) {
        pthread_mutex_lock(&UiArcLabelDemo::mutex_);
        UiArcLabelDemo::instance_ = new UiArcLabelDemo();
        pthread_mutex_unlock(&UiArcLabelDemo::mutex_);
    }
    return UiArcLabelDemo::instance_;

}

UiArcLabelDemo::~UiArcLabelDemo()
{
    if (label != nullptr) {
        delete label;
        label = nullptr;
    }
    if (label1 != nullptr) {
        delete label1;
        label1 = nullptr;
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
void UiArcLabelDemo::TearDown()
{
    mContainer->Remove(btn2_);
    mContainer->Remove(label);
    mContainer->Remove(label1);
    //销毁子部件
    DeleteChildren(mContainer);
    //移除页面
    RootView::GetInstance()->Remove(mContainer);
    
    mContainer = nullptr;
    if (label != nullptr) {
        delete label;
        label = nullptr;
    }
    if (label1 != nullptr) {
        delete label1;
        label1 = nullptr;
    }
    if (btn2_ != nullptr) {
        delete btn2_;
        btn2_ = nullptr;
    }
}


void UiArcLabelDemo::DeleteChildren(UIView* view)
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

void UiArcLabelDemo::Start()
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

    label = new UIArcLabel();
    label->SetArcTextCenter(width/2, hight / 4 + 30); // 4: 4 times GAP
    label->SetArcTextRadius(hight/4);
    label->SetArcTextAngle(-90, 90);
    label->SetArcTextOrientation(TextOrientation::OUTSIDE);
    label->SetFont(HARMONYOS_SANS_REGULAR, 30); // 30: font size
    label->SetText("0label弧形文本文字");
    label->SetStyle(STYLE_LETTER_SPACE, 10); // 10: space
    mContainer->Add(label);

    label1 = new UIArcLabel();
    label1->SetArcTextCenter(width/2, hight / 4 * 3 - 60); // 4: 4 times GAP
    label1->SetArcTextRadius(hight/4);
    label1->SetArcTextAngle(-135, 135);
    label1->SetArcTextOrientation(TextOrientation::INSIDE);
    label1->SetFont(HARMONYOS_SANS_REGULAR, 30); // 30: font size
    label1->SetText("1label弧形文本文字,一个圆圈");
    label1->SetStyle(STYLE_LETTER_SPACE, 15); // 15: space
    mContainer->Add(label1);

    btn2_ = new UILabelButton();
    btn2_->SetPosition(width * 0.5 - 75 , hight - 90, 150, 60);
    btn2_->SetText("下一个用例");
    btn2_->SetOnClickListener(this);
    btn2_->SetStyle(STYLE_BACKGROUND_COLOR, Color::Orange().full);
    mContainer->Add(btn2_);

    RootView::GetInstance()->Invalidate();
}

void UiArcLabelDemoStart(void)
{
    UiArcLabelDemo::GetInstance()->Start();
}

bool UiArcLabelDemo::OnClick(UIView &view, const ClickEvent &event)
{
    printf("***!!! UiArcLabelDemo::OnClick !!!***\n");
    if (&view == btn2_) {
        UiArcLabelDemo::GetInstance()->TearDown();
        UiChartPillarDemoStart();
    }
    RootView::GetInstance()->Invalidate();
    return true;
}