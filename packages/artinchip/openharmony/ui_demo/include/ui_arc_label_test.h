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

#include "components/ui_arc_label.h"


using namespace OHOS;

class UiArcLabelDemo : public UIView::OnClickListener
{
public:
    static UiArcLabelDemo* GetInstance()
    {
        static UiArcLabelDemo instance;
        return &instance;
    }
    void Start();
    void TearDown();
private:
    UiArcLabelDemo() {}
    ~UiArcLabelDemo();
    bool OnClick(UIView &view, const ClickEvent &event);
    static void UIOneSecondCB(void * arg);
    void DeleteChildren(UIView* view);

    UIArcLabel *label = nullptr;
    UIArcLabel *label1 = nullptr;
    UILabelButton *btn2_ = nullptr;

    UIViewGroup *mContainer = nullptr;
};