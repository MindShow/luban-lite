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
    static UiChartPolylineDemo *GetInstance();
    void Start();

private:
    UiChartPolylineDemo()
    { 
        printf("UiChartPolylineDemo \n");
        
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
    
    int16_t lastX_ = 0;
    int16_t lastY_ = 0;

    bool OnClick(UIView &view, const ClickEvent &event) override;

    UILabelButton *btn2_ = nullptr;
    
    UIViewGroup* mContainer = nullptr;

    static pthread_mutex_t mutex_;
    static UiChartPolylineDemo *instance_;
};