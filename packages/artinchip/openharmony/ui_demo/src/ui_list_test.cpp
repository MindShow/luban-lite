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


#include "ui_list_test.h"

using namespace OHOS;

static int font_size = 20;

static pthread_mutex_t UiListDemo::mutex_ = PTHREAD_MUTEX_INITIALIZER;
static UiListDemo *UiListDemo::instance_ = nullptr;

static UiListDemo *UiListDemo::GetInstance()
{
    if (UiListDemo::instance_ == nullptr) {
        pthread_mutex_lock(&UiListDemo::mutex_);
        UiListDemo::instance_ = new UiListDemo();
        pthread_mutex_unlock(&UiListDemo::mutex_);
    }
    return UiListDemo::instance_;

}

UiListDemo::~UiListDemo()
{
   
    if (adapter1_ != nullptr) {
        delete adapter1_;
        adapter1_ = nullptr;
    }
    if (adapterData2_ != nullptr) {
        delete adapterData2_;
        adapterData2_ = nullptr;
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
void UiListDemo::TearDown()
{
    mContainer->Remove(btn2_);
    //销毁子部件
    DeleteChildren(mContainer);
    //移除页面
    RootView::GetInstance()->Remove(mContainer);
    
    mContainer = nullptr;
    if (adapter1_ != nullptr) {
        delete adapter1_;
        adapter1_ = nullptr;
    }
    if (adapterData2_ != nullptr) {
        delete adapterData2_;
        adapterData2_ = nullptr;
    }
    if (btn2_ != nullptr) {
        delete btn2_;
        btn2_ = nullptr;
    }
}


void UiListDemo::DeleteChildren(UIView* view)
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

void UiListDemo::Start()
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

    if (adapter1_ == nullptr) {
        adapter1_ = new TextAdapter();
        adapter1_->SetWidth(200);
        adapter1_->SetHeight(30);
        adapter1_->SetFont(HARMONYOS_SANS_REGULAR, 24);
        adapter1_->SetLineBreakMode(UILabel::LINE_BREAK_ELLIPSIS);
    }
    adapter1_->SetData(adapterData2_);

    UIList* list = new UIList(UIList::VERTICAL);
    list->SetIntercept(true);
    list->SetStyle(STYLE_BACKGROUND_COLOR, Color::Gray().full);
    list->SetPosition(width / 2 - 100, 80, 200, 250); 
    list->SetAdapter(adapter1_);
    list->SetYScrollBarVisible(true);
    list->RefreshList();
    mContainer->Add(list);

    
    btn2_ = new UILabelButton();
    btn2_->SetPosition(width * 0.5 - 75 , hight - 90, 150, 60);
    btn2_->SetText("下一个用例");
    btn2_->SetOnClickListener(this);
    btn2_->SetStyle(STYLE_BACKGROUND_COLOR, Color::Orange().full);
    mContainer->Add(btn2_);

    RootView::GetInstance()->Invalidate();
}

void UiListDemoStart(void)
{
    UiListDemo::GetInstance()->Start();
}

bool UiListDemo::OnClick(UIView &view, const ClickEvent &event)
{
    printf("***!!! UiListDemo::OnClick !!!***\n");
    if (&view == btn2_) {
        UiListDemo::GetInstance()->TearDown();
        AnimatorDemoStart();
    }
    RootView::GetInstance()->Invalidate();
    return true;
}
