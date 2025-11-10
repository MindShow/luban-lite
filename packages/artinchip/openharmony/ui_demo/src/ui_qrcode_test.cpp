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

#include "ui_qrcode_test.h"

using namespace OHOS;

static pthread_mutex_t UiQrcodeDemo::mutex_ = PTHREAD_MUTEX_INITIALIZER;
static UiQrcodeDemo *UiQrcodeDemo::instance_ = nullptr;

static UiQrcodeDemo *UiQrcodeDemo::GetInstance()
{
    if (UiQrcodeDemo::instance_ == nullptr) {
        printf("***!!! UiQrcodeDemo::GetInstance !!!***\n");
        pthread_mutex_lock(&UiQrcodeDemo::mutex_);
        UiQrcodeDemo::instance_ = new UiQrcodeDemo();
        pthread_mutex_unlock(&UiQrcodeDemo::mutex_);
    }
    return UiQrcodeDemo::instance_;

}

UiQrcodeDemo::~UiQrcodeDemo()
{
    if (mContainer != nullptr)
    {
        delete mContainer;
        mContainer = nullptr;
    }
    if (mTipLabel != nullptr)
    {
        delete mTipLabel;
        mTipLabel = nullptr;
    }
    if (btn2_ != nullptr) {
        delete btn2_;
        btn2_ = nullptr;
    }
}

void UiQrcodeDemo::DeleteChildren(UIView* view)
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

// 移除销毁页面并去除按键监听
void UiQrcodeDemo::TearDown()
{
    printf("***!!! UiQrcodeDemo::TearDown !!!***\n");
    mContainer->Remove(btn2_);
    mContainer->Remove(mTipLabel);
    // 销毁子部件
    DeleteChildren(mContainer);
    // 移除页面
    RootView::GetInstance()->Remove(mContainer);

    mContainer = nullptr;
    if (mTipLabel != nullptr)
    {
        delete mTipLabel;
        mTipLabel = nullptr;
    }
    if (btn2_ != nullptr) {
        delete btn2_;
        btn2_ = nullptr;
    }
    
    printf("***!!! UiQrcodeDemo::TearDown end !!!***\n");
}

// 页面绘制
void UiQrcodeDemo::Start()
{
    int width = Screen::GetInstance().GetWidth();
    int hight = Screen::GetInstance().GetHeight();
    RootView *rootView = RootView::GetInstance();
    if (nullptr == rootView)
        return;
    rootView->SetPosition(0, 0);
    rootView->Resize(width, hight);

    mContainer = new UIViewGroup(); // 页面容器
    if (nullptr == mContainer)
        return;
    mContainer->SetPosition(0, 0);
    mContainer->Resize(width, hight);
    mContainer->SetStyle(STYLE_BACKGROUND_COLOR, Color::Green().full);
    RootView::GetInstance()->Add(mContainer);

    const char *imei = "OpenHarmony L0UI";
    UIQrcode *qrcode = new UIQrcode();
    if (nullptr == qrcode)
        return;
    qrcode->SetPosition(width/2 - 60, hight/3, 120, 120); //  x  y  width  height
    qrcode->SetQrcodeInfo(imei);
    mContainer->Add(qrcode);

    mTipLabel = new UILabel();
    mTipLabel->SetPosition(width/2 - 60, hight / 2 + 80);
    mTipLabel->Resize(160, 40);
    mTipLabel->SetFont(HARMONYOS_SANS_REGULAR, 20);
    mTipLabel->SetStyle(STYLE_BACKGROUND_COLOR, Color::White().full);
    mTipLabel->SetText("Qrcode测试");
    mTipLabel->SetAlign(TEXT_ALIGNMENT_CENTER);
    mContainer->Add(mTipLabel);

    btn2_ = new UILabelButton();
    btn2_->SetPosition(width * 0.5 - 75 , hight - 90, 150, 60);
    btn2_->SetText("下一个用例");
    btn2_->SetOnClickListener(this);
    btn2_->SetStyle(STYLE_BACKGROUND_COLOR, Color::Orange().full);
    mContainer->Add(btn2_);

    RootView::GetInstance()->Invalidate();
}

void UiQrcodeDemoStart(void)
{
    printf("***!!! UiQrcodeDemoStart !!!***\n");
    UiQrcodeDemo::GetInstance()->Start();
}

bool UiQrcodeDemo::OnClick(UIView &view, const ClickEvent &event)
{
    printf("***!!! UiQrcodeDemo::OnClick !!!***\n");
    if (&view == btn2_) {
        UiQrcodeDemo::GetInstance()->TearDown();
        UiProgressDemoStart();
    }
    RootView::GetInstance()->Invalidate();
    return true;
}