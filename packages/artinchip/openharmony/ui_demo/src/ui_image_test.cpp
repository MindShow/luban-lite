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
#include "hilog_lite_adaptor.h"
#include "ui_image_test.h"
#include "ui_qrcode_test.h"
#include "gfx_utils/graphic_log.h"
#define IMAGPATH  "/data/png_test.png"
#define JPEG_IMAGPATH  "/data/jpeg_test.jpeg"

using namespace OHOS;

static pthread_mutex_t UiImageDemo::mutex_ = PTHREAD_MUTEX_INITIALIZER;
static UiImageDemo *UiImageDemo::instance_ = nullptr;

static UiImageDemo *UiImageDemo::GetInstance()
{
    if (UiImageDemo::instance_ == nullptr) {
        pthread_mutex_lock(&UiImageDemo::mutex_);
        UiImageDemo::instance_ = new UiImageDemo();
        pthread_mutex_unlock(&UiImageDemo::mutex_);
    }
    return UiImageDemo::instance_;

}

UiImageDemo::~UiImageDemo()
{
    if (imageView != nullptr) {
        delete imageView;
        imageView = nullptr;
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

//移除销毁页面并去除按键监听
void UiImageDemo::TearDown()
{
    mContainer->Remove(btn2_);
    mContainer->Remove(tipLabel);
    //销毁子部件
    DeleteChildren(mContainer);
    //移除页面
    RootView::GetInstance()->Remove(mContainer);

    mContainer = nullptr;
    if (imageView != nullptr) {
        delete imageView;
        imageView = nullptr;
    }
    if (btn2_ != nullptr) {
        delete btn2_;
        btn2_ = nullptr;
    }
    if (tipLabel != nullptr) {
        delete tipLabel;
        tipLabel = nullptr;
    }
}

void UiImageDemo::DeleteChildren(UIView* view)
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

void UiImageDemo::Start()
{
    OH_ADT_DEBUG("enter");
    RootView* rootView = RootView::GetInstance();
    int width = Screen::GetInstance().GetWidth();
    int height = Screen::GetInstance().GetHeight();
    if(nullptr == rootView) return;
    rootView->SetPosition(0, 0);
    rootView->Resize(width, height);
    rootView->SetStyle(STYLE_BACKGROUND_COLOR, Color::Black().full);

    mContainer = new UIViewGroup(); // 页面容器
    if(nullptr == mContainer) return;
    mContainer->SetPosition(0, 0);
    mContainer->Resize(width, height);
    mContainer->SetStyle(STYLE_BACKGROUND_COLOR, Color::Red().full);
    RootView::GetInstance()->Add(mContainer);

    imageView = new UIImageView();
    imageView->SetSrc(IMAGPATH);
    imageView->SetPosition(50, 60);
    imageView->Resize(49, 49);
    mContainer->Add(imageView);

    jpeg_imageView = new UIImageView();
    jpeg_imageView->SetSrc(JPEG_IMAGPATH);
    jpeg_imageView->SetPosition(242, 100);
    jpeg_imageView->Resize(49, 49);
    mContainer->Add(jpeg_imageView);

    tipLabel = new UILabel();
    tipLabel->SetPosition(width / 2 - 80, height / 2 + 100);
    tipLabel->Resize(160, 23);
    tipLabel->SetStyle(STYLE_BACKGROUND_COLOR,  Color::White().full);
    tipLabel->SetFont(HARMONYOS_SANS_REGULAR, 18);
    tipLabel->SetAlign(TEXT_ALIGNMENT_CENTER);
    tipLabel->SetText("PNG(左)JPEG(右)");
    mContainer->Add(tipLabel);

    btn2_ = new UILabelButton();
    btn2_->SetPosition(width * 0.5 - 75 , height - 90, 150, 60);
    btn2_->SetText("下一个用例");
    btn2_->SetOnClickListener(this);
    btn2_->SetStyle(STYLE_BACKGROUND_COLOR, Color::Orange().full);
    mContainer->Add(btn2_);

    RootView::GetInstance()->Invalidate();
    OH_ADT_DEBUG("exit");
}

void UiImageDemoStart(void)
{
    UiImageDemo::GetInstance()->Start();
}

bool UiImageDemo::OnClick(UIView &view, const ClickEvent &event)
{
    printf("***!!! UiImageDemo::OnClick !!!***\n");
    if (&view == btn2_) {
        UiImageDemo::GetInstance()->TearDown();
        UiQrcodeDemoStart();
    }
    RootView::GetInstance()->Invalidate();
    return true;
}
