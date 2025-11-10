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

#include "ui_chart_pillar_test.h"
#include "ui_image_test.h"

using namespace OHOS;

static int font_size = 10;

static pthread_mutex_t UiChartPillarDemo::mutex_ = PTHREAD_MUTEX_INITIALIZER;
static UiChartPillarDemo *UiChartPillarDemo::instance_ = nullptr;

static UiChartPillarDemo *UiChartPillarDemo::GetInstance()
{
    if (UiChartPillarDemo::instance_ == nullptr) {
        pthread_mutex_lock(&UiChartPillarDemo::mutex_);
        UiChartPillarDemo::instance_ = new UiChartPillarDemo();
        pthread_mutex_unlock(&UiChartPillarDemo::mutex_);
    }
    return UiChartPillarDemo::instance_;

}

UiChartPillarDemo::~UiChartPillarDemo()
{
    if (label != nullptr) {
        delete label;
        label = nullptr;
    }
    if (chart_ != nullptr) {
        delete chart_;
        chart_ = nullptr;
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
void UiChartPillarDemo::TearDown()
{
    printf("demo UiChartPillarDemo::TearDown\n");
    chart_->ClearDataSerial();
    for (uint8_t i = 0; i < DATA_NUM; i++) {
        delete dataSerial_[i];
        dataSerial_[i] = nullptr;
    }
    mContainer->Remove(btn2_);
    mContainer->Remove(chart_);
    mContainer->Remove(label);
    //销毁子部件
    DeleteChildren(mContainer);
    //移除页面
    RootView::GetInstance()->Remove(mContainer);
    
    mContainer = nullptr;
    if (label != nullptr) {
        delete label;
        label = nullptr;
    }
    if (chart_ != nullptr) {
        delete chart_;
        chart_ = nullptr;
    }

    if (btn2_ != nullptr) {
        delete btn2_;
        btn2_ = nullptr;
    }

    printf("demo UiChartPillarDemo::TearDown end\n");

}

void UiChartPillarDemo::DeleteChildren(UIView* view)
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
        if (tempView->GetViewType() == UI_AXIS) {
            return;
        }
        if (tempView->GetParent()) {
            static_cast<UIViewGroup*>(tempView->GetParent())->Remove(tempView);
        }
        delete tempView;
        tempView = nullptr;
    }
}

void UiChartPillarDemo::Start()
{
    dataSerial_[0] = new UIChartDataSerial();
    dataSerial_[0]->SetMaxDataCount(5); // 5: number of data points
    Point pointArray[5] = {{0, 2478}, {1, 2600}, {2, 3000}, {3, 3200}, {4, 3500}};
    dataSerial_[0]->AddPoints(pointArray, 5); // 5: number of data points
    dataSerial_[0]->SetFillColor(Color::Red());

    dataSerial_[1] = new UIChartDataSerial();
    dataSerial_[1]->SetMaxDataCount(5); // 5: number of data points
    Point pointArray1[5] = {{0, 2000}, {1, 0}, {2, 800}, {3, 700}, {4, 433}};
    dataSerial_[1]->AddPoints(pointArray1, 5); // 5: number of data points
    dataSerial_[1]->SetFillColor(Color::Green());

    dataSerial_[2] = new UIChartDataSerial(); // 2 array index
    dataSerial_[2]->SetMaxDataCount(5); // 2 array index, 5: number of data points
    Point pointArray2[5] = {{0, 100}, {1, 200}, {2, 300}, {3, 400}, {4, 500}};
    dataSerial_[2]->AddPoints(pointArray2, 5); // 2 array index, 5: number of data points
    dataSerial_[2]->SetFillColor(Color::Blue()); // 2 array index
    curDataIndex_ = 0;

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
    label->SetPosition(width / 2 - 150, 50);
    label->SetFont(HARMONYOS_SANS_REGULAR, 40);
    label->Resize(300, 60);
    label->SetText("UIChartPillar效果"); 
    label->SetAlign(TEXT_ALIGNMENT_CENTER);
    label->SetLineBreakMode(UILabel::LINE_BREAK_ADAPT); 
    mContainer->Add(label);
    
    chart_ = new UIChartPillar();
    chart_->SetPosition(20, 100);
    chart_->SetWidth(width *0.9); // 454: width
    chart_->SetHeight(250); // 250: height

    UIXAxis& xAxis = chart_->GetXAxis();
    UIYAxis& yAxis = chart_->GetYAxis();
    xAxis.SetMarkNum(5); // 5: number of scales
    yAxis.SetDataRange(0, 5000); // 0: minimum value, 5000: maximum value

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

void UiChartPillarDemo::SetLastPos(UIView* view)
{
    if (view == nullptr) {
        return;
    }
    lastX_ = view->GetX();
    lastY_ = view->GetY() + view->GetHeight();
}

void UiChartPillarDemoStart(void)
{
    UiChartPillarDemo::GetInstance()->Start();
}

bool UiChartPillarDemo::OnClick(UIView &view, const ClickEvent &event)
{
    printf("***!!! UiChartPillarDemo::OnClick !!!***\n");
    if (&view == btn2_) {
        UiChartPillarDemo::GetInstance()->TearDown();
        UiChartPolylineDemoStart();
    }
    RootView::GetInstance()->Invalidate();
    return true;
}