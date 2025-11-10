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
#include "components/ui_box_progress.h"
#include "components/ui_circle_progress.h"

using namespace OHOS;

class UiProgressDemo : public UIView::OnClickListener
{
public:
    static UiProgressDemo *GetInstance();
    void Start();

private:
    UiProgressDemo()
    { 
        printf("UiProgressDemo \n");
        srand(HALTick::GetInstance().GetTime()); 
    }
    ~UiProgressDemo();
    
    void TearDown();
    void DeleteChildren(UIView* view);
    
    bool OnClick(UIView &view, const ClickEvent &event) override;

    UILabelButton *btn1_ = nullptr;
    UILabelButton *btn2_ = nullptr;

    UIBoxProgress* boxProgress_ = nullptr;
    UICircleProgress* circleProgress_ = nullptr;
    int value_ = 10;
    int value2_ = 20;

    UIViewGroup* mContainer = nullptr;

    static pthread_mutex_t mutex_;
    static UiProgressDemo *instance_;
};