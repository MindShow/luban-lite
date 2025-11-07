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

#include "ui_chart_polyline_test.h"

using namespace OHOS;

static int font_size = 10;

static pthread_mutex_t UiChartPolylineDemo::mutex_ = PTHREAD_MUTEX_INITIALIZER;
static UiChartPolylineDemo *UiChartPolylineDemo::instance_ = nullptr;

static UiChartPolylineDemo *UiChartPolylineDemo::GetInstance()
{
    if (UiChartPolylineDemo::instance_ == nullptr) {
        pthread_mutex_lock(&UiChartPolylineDemo::mutex_);
        UiChartPolylineDemo::instance_ = new UiChartPolylineDemo();
        pthread_mutex_unlock(&UiChartPolylineDemo::mutex_);
    }
    return UiChartPolylineDemo::instance_;

}

UiChartPolylineDemo::~UiChartPolylineDemo()
{
    if (label != nullptr) {
        delete label;
        label = nullptr;
    }
    if (chart_ != nullptr) {
        delete chart_;
        chart_ = nullptr;
    }

    if (addDataSerialBtn_ != nullptr) {
        delete addDataSerialBtn_;
        addDataSerialBtn_ = nullptr;
    }

    if (deleteDataSerialBtn_ != nullptr) {
        delete deleteDataSerialBtn_;
        deleteDataSerialBtn_ = nullptr;
    }

    if (clearDataSerialBtn_ != nullptr) {
        delete clearDataSerialBtn_;
        clearDataSerialBtn_ = nullptr;
    }

    if (reverseBtn_ != nullptr) {
        delete reverseBtn_;
        reverseBtn_ = nullptr;
    }

    if (setAxisColorBtn_ != nullptr) {
        delete setAxisColorBtn_;
        setAxisColorBtn_ = nullptr;
    }

    if (setAxisVisibleBtn_ != nullptr) {
        delete setAxisVisibleBtn_;
        setAxisVisibleBtn_ = nullptr;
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
void UiChartPolylineDemo::TearDown()
{
    //移除页面
    RootView::GetInstance()->Remove(mContainer);
    //销毁子部件
    DeleteChildren(mContainer);
    mContainer = nullptr;
    for (uint8_t i = 0; i < DATA_NUM; i++) {
        delete dataSerial_[i];
        dataSerial_[i] = nullptr;
    }

}


void UiChartPolylineDemo::DeleteChildren(UIView* view)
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

void UiChartPolylineDemo::Start()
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
    label->SetPosition(width / 2, 30);
    label->SetFont(HARMONYOS_SANS_REGULAR, 40);
    label->SetText("UIChartPillar效果"); 
    label->SetLineBreakMode(UILabel::LINE_BREAK_ADAPT); 
    mContainer->Add(label);
    
    chart_ = new UIChartPolyline();
    chart_->SetPosition(50, 50);
    chart_->SetWidth(width * 0.9);  // 454: width
    chart_->SetHeight(250); // 250: height

    UIXAxis& xAxis = chart_->GetXAxis();
    UIYAxis& yAxis = chart_->GetYAxis();
    xAxis.SetMarkNum(5);         // 5: number of scales
    xAxis.SetDataRange(0, 5);    // 0: minimum value, 5: maximum value
    yAxis.SetDataRange(0, 5000); // 0: minimum value, 5000: maximum value

    chart_->SetGradientOpacity(25, 127); // 25: min opacity, 127: max opacity
    chart_->AddDataSerial(dataSerial_[0]);
    curDataIndex_++;
    mContainer->Add(chart_);
    SetLastPos(chart_);

    btn2_ = new UILabelButton();
    btn2_->SetPosition(width * 0.5 - 75 , hight - 90, 150, 60);
    btn2_->SetText("下一个用例");
    btn2_->SetOnClickListener(this);
    btn2_->SetStyle(STYLE_BACKGROUND_COLOR, Color::Orange().full);
    mContainer->Add(btn2_);

    RootView::GetInstance()->Invalidate();
}

void UiChartPolylineDemo::SetLastPos(UIView* view)
{
    if (view == nullptr) {
        return;
    }
    lastX_ = view->GetX();
    lastY_ = view->GetY() + view->GetHeight();
}

void UiChartPolylineDemoStart(void)
{
    UiChartPolylineDemo::GetInstance()->Start();
}

bool UiChartPolylineDemo::OnClick(UIView &view, const ClickEvent &event)
{
    printf("***!!! UiChartPolylineDemo::OnClick !!!***\n");
    if (&view == btn2_) {
        UiChartPolylineDemo::GetInstance()->TearDown();
        UiChartPolylineDemoStart();
    }
    RootView::GetInstance()->Invalidate();
    return true;
}