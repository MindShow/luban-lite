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

#include "ui_label_test.h"

using namespace OHOS;

static int font_size = 20;

static pthread_mutex_t UiLabelDemo::mutex_ = PTHREAD_MUTEX_INITIALIZER;
static UiLabelDemo *UiLabelDemo::instance_ = nullptr;

static UiLabelDemo *UiLabelDemo::GetInstance()
{
    if (UiLabelDemo::instance_ == nullptr) {
        pthread_mutex_lock(&UiLabelDemo::mutex_);
        UiLabelDemo::instance_ = new UiLabelDemo();
        pthread_mutex_unlock(&UiLabelDemo::mutex_);
    }
    return UiLabelDemo::instance_;

}

UiLabelDemo::~UiLabelDemo()
{
    if (label != nullptr) {
        delete label;
        label = nullptr;
    }
    if (label1 != nullptr) {
        delete label1;
        label1 = nullptr;
    }
    if (label2 != nullptr) {
        delete label2;
        label2 = nullptr;
    }
    if (label3 != nullptr) {
        delete label3;
        label3 = nullptr;
    }
    if (label4 != nullptr) {
        delete label4;
        label4 = nullptr;
    }
    if (label5 != nullptr) {
        delete label5;
        label5 = nullptr;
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
void UiLabelDemo::TearDown()
{
    mContainer->Remove(btn2_);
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
    if (label2 != nullptr) {
        delete label2;
        label2 = nullptr;
    }
    if (label3 != nullptr) {
        delete label3;
        label3 = nullptr;
    }
    if (label4 != nullptr) {
        delete label4;
        label4 = nullptr;
    }
    if (label5 != nullptr) {
        delete label5;
        label5 = nullptr;
    }
    if (btn2_ != nullptr) {
        delete btn2_;
        btn2_ = nullptr;
    }
}


void UiLabelDemo::DeleteChildren(UIView* view)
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

void UiLabelDemo::Start()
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

    label = new UILabel();
    label->SetPosition(30, 64);
    label->Resize(300, 40);
    label->SetFont(HARMONYOS_SANS_REGULAR, font_size);
    label->SetText("0label高、宽自适应文字"); 
    label->SetLineBreakMode(UILabel::LINE_BREAK_ADAPT); 
    mContainer->Add(label);

    label1 = new UILabel();
    label1->SetPosition(30, 104);
    label1->Resize(0, hight / 6);
    label1->SetFont(HARMONYOS_SANS_REGULAR, 20);
    label1->SetText("1label宽度自适应测试12345678910");
    label1->SetLineBreakMode(UILabel::LINE_BREAK_STRETCH);
    mContainer->Add(label1);

    label2 = new UILabel();
    label2->SetPosition(30, 144);
    label2->Resize(2*width / 3, hight / 6);
    label2->SetFont(HARMONYOS_SANS_REGULAR, 20);
    label2->SetText("2文字自动换行，label宽度不变");
    label2->SetLineBreakMode(UILabel::LINE_BREAK_WRAP);
    mContainer->Add(label2);

    label3 = new UILabel();
    label3->SetPosition(30, 204);
    label3->Resize(width / 3, 20);
    label3->SetFont(HARMONYOS_SANS_REGULAR, 20);
    label3->SetText("3末尾省略号测试");
    label3->SetLineBreakMode(UILabel::LINE_BREAK_ELLIPSIS);
    mContainer->Add(label3);

    label4 = new UILabel();
    label4->SetPosition(30, 244);
    label4->Resize(width / 2, hight / 6);
    label4->SetFont(HARMONYOS_SANS_REGULAR, 20);
    label4->SetText("4长文字将滚动显示， label高宽不变");
    label4->SetLineBreakMode(UILabel::LINE_BREAK_MARQUEE);
    mContainer->Add(label4);

    label5 = new UILabel();
    label5->SetPosition(30, 284);
    label5->Resize(width / 2, hight / 6);
    label5->SetFont(HARMONYOS_SANS_REGULAR, 20);
    label5->SetText("5裁剪长文字内容显示，label高宽不变");
    label5->SetLineBreakMode(UILabel::LINE_BREAK_CLIP); 
    mContainer->Add(label5);

    btn2_ = new UILabelButton();
    btn2_->SetPosition(width * 0.5 - 75 , hight - 90, 150, 60);
    btn2_->SetText("下一个用例");
    btn2_->SetOnClickListener(this);
    btn2_->SetStyle(STYLE_BACKGROUND_COLOR, Color::Orange().full);
    mContainer->Add(btn2_);

    RootView::GetInstance()->Invalidate();
}

void UiLabelDemoStart(void)
{
    UiLabelDemo::GetInstance()->Start();
}

bool UiLabelDemo::OnClick(UIView &view, const ClickEvent &event)
{
    if (&view == btn2_) {
        UiLabelDemo::GetInstance()->TearDown();
        font_size +=5;
        if(font_size > 30)
        {
            font_size = 10;
        }
        UiArcLabelDemoStart();
    }
    
    return true;
}