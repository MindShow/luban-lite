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
#include "components/ui_scroll_view.h"

using namespace OHOS;

class UiChartPillarDemo : public UIView::OnClickListener
{
public:
    static UiChartPillarDemo *GetInstance();
    void Start();

private:
    UiChartPillarDemo()
    { 
        printf("UiChartPillarDemo \n");
    }
    ~UiChartPillarDemo();
    
    void TearDown();
    void DeleteChildren(UIView* view);

    void SetLastPos(UIView* view);

    uint8_t curDataIndex_ = 0;
    static constexpr uint8_t DATA_NUM = 3;
    UIChartDataSerial *dataSerial_[DATA_NUM];

    UILabel *label = nullptr;
    UIChartPillar* chart_ = nullptr;

    bool OnClick(UIView &view, const ClickEvent &event) override;

    UILabelButton *btn2_ = nullptr;

    int16_t lastX_ = 0;
    int16_t lastY_ = 0;
    
    UIViewGroup* mContainer = nullptr;

    static pthread_mutex_t mutex_;
    static UiChartPillarDemo *instance_;
};