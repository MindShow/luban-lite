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

#include "ui_button_test.h"
#include "ui_label_test.h"
#include "common/task_manager.h"
#include "display_device.h"

static pthread_mutex_t UiButtonDemo::mutex_ = PTHREAD_MUTEX_INITIALIZER;
static UiButtonDemo *UiButtonDemo::instance_ = nullptr;

static UiButtonDemo *UiButtonDemo::GetInstance()
{
    if (UiButtonDemo::instance_ == nullptr) {
        pthread_mutex_lock(&UiButtonDemo::mutex_);
        UiButtonDemo::instance_ = new UiButtonDemo();
        pthread_mutex_unlock(&UiButtonDemo::mutex_);
    }
    return UiButtonDemo::instance_;

}

UiButtonDemo::~UiButtonDemo()
{
    OH_ADT_DEBUG("UiButtonDemo::~UiButtonDemo");
    if (btn_ != nullptr) {
        delete btn_;
        btn_ = nullptr;
    }
    if (btn2_ != nullptr) {
        delete btn2_;
        btn2_ = nullptr;
    }
    if (mContainer != nullptr) {
        delete mContainer;
        mContainer = nullptr;
    }
    if (tipLabel != nullptr) {
        delete tipLabel;
        tipLabel = nullptr;
    }
}

void UiButtonDemo::DeleteChildren(UIView* view)
{
    if (view == nullptr) {
        return;
    }
    OH_ADT_DEBUG("UiButtonDemo::DeleteChildren");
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
void UiButtonDemo::TearDown()
{
    OH_ADT_DEBUG("UiButtonDemo::TearDown");
    mContainer->Remove(btn2_);
    mContainer->Remove(btn_);
    //销毁子部件
    DeleteChildren(mContainer);

    //移除页面
    RootView::GetInstance()->Remove(mContainer);
    
    mContainer = nullptr;
    if (btn_ != nullptr) {
        delete btn_;
        btn_ = nullptr;
    }
    if (btn2_ != nullptr) {
        delete btn2_;
        btn2_ = nullptr;
    }
}

void UiButtonDemo::Start()
{
    printf("!!! UiButtonDemo::Start begin\n");
    int width = Screen::GetInstance().GetWidth();
    int height = Screen::GetInstance().GetHeight();
    RootView* rootView = RootView::GetInstance();
    printf("!!! UiButtonDemo::Start width: %d, height:%d \n", width, height);
    if(nullptr == rootView) return;
    rootView->SetPosition(0, 0);
    rootView->Resize(width, height);
    rootView->SetStyle(STYLE_BACKGROUND_COLOR, Color::Black().full);
    printf("!!! UiButtonDemo::Start 1\n");
    mContainer = new UIViewGroup(); // 页面容器
    if(nullptr == mContainer) return;
    mContainer->SetPosition(0, 0);
    mContainer->Resize(width, height);
    mContainer->SetStyle(STYLE_BACKGROUND_COLOR, Color::Purple().full);
    rootView->Add(mContainer);
    printf("!!! UiButtonDemo::Start 2\n");

    btn_ = new UILabelButton();
    btn_->SetPosition(10, 50, 200, 120);
    btn_->SetText("点不到我！");
    btn_->SetFont(HARMONYOS_SANS_REGULAR, 30);
    btn_->SetOnClickListener(this);
    btn_->SetStyle(STYLE_BACKGROUND_COLOR, Color::Red().full);
    mContainer->Add(btn_);

    btn2_ = new UILabelButton();
    btn2_->SetPosition(width * 0.5 - 75 , height - 90, 150, 60);
    btn2_->SetText("下一个用例");
    btn2_->SetOnClickListener(this);
    btn2_->SetStyle(STYLE_BACKGROUND_COLOR, Color::Orange().full);
    mContainer->Add(btn2_);

    mContainer->Add(tipLabel);

    RootView::GetInstance()->Invalidate();

    printf("!!! UiButtonDemo::Start end\n");
}

void UiButtonDemoStart(void)
{
    printf("!!! UiButtonDemo UiButtonDemoStart\n");
    UiButtonDemo::GetInstance()->Start();
}

bool UiButtonDemo::OnClick(UIView &view, const ClickEvent &event)
{
    if(&view == btn_) {
        printf("***!!! UiButtonDemo::OnClick !!!***\n");
        Point pos = event.GetCurrentPos();
        int16_t x = random(view.GetWidth(), Screen::GetInstance().GetWidth() - view.GetWidth());
        int16_t y = random(view.GetHeight(), Screen::GetInstance().GetHeight() - view.GetHeight());
        printf("***!!! UiButtonDemo::OnClick x: %d, y: %d !!!***\n", x, y);
        view.SetPosition(x, y);
        RootView::GetInstance()->Invalidate();
    } else if (&view == btn2_) {
        UiButtonDemo::GetInstance()->TearDown();
        UiLabelDemo::GetInstance()->Start();
    }
    
    return true;
}
