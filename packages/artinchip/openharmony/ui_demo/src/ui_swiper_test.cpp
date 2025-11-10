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


#include "ui_swiper_test.h"
#include "components/ui_label.h"

using namespace OHOS;

static int font_size = 20;

static pthread_mutex_t UiSwiperDemo::mutex_ = PTHREAD_MUTEX_INITIALIZER;
static UiSwiperDemo *UiSwiperDemo::instance_ = nullptr;

static UiSwiperDemo *UiSwiperDemo::GetInstance()
{
    if (UiSwiperDemo::instance_ == nullptr) {
        pthread_mutex_lock(&UiSwiperDemo::mutex_);
        UiSwiperDemo::instance_ = new UiSwiperDemo();
        pthread_mutex_unlock(&UiSwiperDemo::mutex_);
    }
    return UiSwiperDemo::instance_;

}

UiSwiperDemo::~UiSwiperDemo()
{
   
    if (currentSwipe_ != nullptr) {
        delete currentSwipe_;
        currentSwipe_ = nullptr;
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
void UiSwiperDemo::TearDown()
{
    mContainer->Remove(btn2_);
    mContainer->Remove(currentSwipe_);
    //销毁子部件
    DeleteChildren(mContainer);
    //移除页面
    RootView::GetInstance()->Remove(mContainer);

    mContainer = nullptr;
    if (currentSwipe_ != nullptr) {
        delete currentSwipe_;
        currentSwipe_ = nullptr;
    }
    if (btn2_ != nullptr) {
        delete btn2_;
        btn2_ = nullptr;
    }
}


void UiSwiperDemo::DeleteChildren(UIView* view)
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

void UiSwiperDemo::Start()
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

    UISwipeView* swipe = new UISwipeView(UISwipeView::HORIZONTAL);
    swipe->SetIntercept(true);
    swipe->SetStyle(STYLE_BACKGROUND_COLOR, Color::Red().full);
    swipe->SetPosition(0, 0, width, hight);
    swipe->SetLoopState(true);
    swipe->SetAnimatorTime(100); // 100: mean animator drag time(ms)
    currentSwipe_ = swipe;
    mContainer->Add(swipe);

    UIView* view1 = new UIView();
    view1->SetStyle(STYLE_BACKGROUND_COLOR, Color::Red().full);
    view1->Resize(width, hight);
    swipe->Add(view1);
    UIView* view2 = new UIView();
    view2->SetStyle(STYLE_BACKGROUND_COLOR, Color::White().full);
    view2->Resize(width, hight);
    swipe->Add(view2);
    UIView* view3 = new UIView();
    view3->SetStyle(STYLE_BACKGROUND_COLOR, Color::Blue().full);
    view3->Resize(width, hight);
    swipe->Add(view3);
    UIView* view4 = new UIView();
    view4->SetStyle(STYLE_BACKGROUND_COLOR, Color::Yellow().full);
    view4->Resize(width, hight);
    swipe->Add(view4);

    UILabel* label = new UILabel();
    label->SetPosition(width*0.5-120, hight-200);
    label->Resize(240, 80);
    label->SetFont(HARMONYOS_SANS_REGULAR, 24);
    label->SetText("左右滑动测试");
    label->SetAlign(TEXT_ALIGNMENT_CENTER);
    label->SetTextColor(Color::Black());
    label->SetLineBreakMode(UILabel::LINE_BREAK_CLIP); 
    mContainer->Add(label);
    
    btn2_ = new UILabelButton();
    btn2_->SetPosition(width * 0.5 - 75 , hight - 90, 150, 60);
    btn2_->SetText("下一个用例");
    btn2_->SetOnClickListener(this);
    btn2_->SetStyle(STYLE_BACKGROUND_COLOR, Color::Orange().full);
    mContainer->Add(btn2_);

    RootView::GetInstance()->Invalidate();
}

void UiSwiperDemoStart(void)
{
    UiSwiperDemo::GetInstance()->Start();
}

bool UiSwiperDemo::OnClick(UIView &view, const ClickEvent &event)
{
    printf("***!!! UiSwiperDemo::OnClick !!!***\n");
    if (&view == btn2_) {
        UiSwiperDemo::GetInstance()->TearDown();
        UiListDemoStart();
    }
    RootView::GetInstance()->Invalidate();
    return true;
}
