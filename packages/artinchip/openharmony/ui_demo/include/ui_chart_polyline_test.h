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

#include "ui_test.h"
#include "components/ui_label.h"
#include "components/ui_chart.h"

using namespace OHOS;

class UiChartPolylineDemo : public UIView::OnClickListener
{
public:
    static UiChartPolylineDemo *GetInstance()
    {
        static UiChartPolylineDemo instance;
        
        return &instance;
    }
    void Start();

private:
    UiChartPolylineDemo()
    { 
        printf("UiChartPolylineDemo \n");
        srand(HALTick::GetInstance().GetTime()); 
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
    }
    ~UiChartPolylineDemo();
    
    void TearDown();
    void DeleteChildren(UIView* view);

    void SetLastPos(UIView* view);

    static constexpr uint8_t DATA_NUM = 3;

    UIChartPolyline* chart_ = nullptr;
    UIChartDataSerial *dataSerial_[DATA_NUM] = {0};
    uint8_t curDataIndex_ = 0;

    UIChartPolyline* ECGChart_ = nullptr;
    UIChartDataSerial* ECGDataSerial_ = nullptr;
    Animator* ECGAnimator_ = nullptr;

    UILabel *label = nullptr;
    
    UILabelButton* addDataSerialBtn_ = nullptr;
    UILabelButton* deleteDataSerialBtn_ = nullptr;
    UILabelButton* clearDataSerialBtn_ = nullptr;
    UILabelButton* reverseBtn_ = nullptr;
    UILabelButton* setAxisColorBtn_ = nullptr;
    UILabelButton* setAxisVisibleBtn_ = nullptr;

    int16_t lastX_ = 0;
    int16_t lastY_ = 0;

    bool OnClick(UIView &view, const ClickEvent &event) override;

    UILabelButton *btn2_ = nullptr;
    
    UIViewGroup* mContainer = nullptr;
};