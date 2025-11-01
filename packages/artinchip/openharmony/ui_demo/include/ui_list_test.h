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
#include "components/ui_list.h"
#include "components/text_adapter.h"

using namespace OHOS;

class UiListDemo : public UIView::OnClickListener
{
public:
    static UiListDemo *GetInstance()
    {
        static UiListDemo instance;
        
        return &instance;
    }
    void Start();

private:
    UiListDemo() 
    { 
        printf("UiListDemo \n");
        srand(HALTick::GetInstance().GetTime()); 
        if (adapterData2_ == nullptr) {
            adapterData2_ = new List<const char*>();
            adapterData2_->PushBack("000");
            adapterData2_->PushBack("111");
            adapterData2_->PushBack("222");
            adapterData2_->PushBack("333");
            adapterData2_->PushBack("444");
            adapterData2_->PushBack("555");
            adapterData2_->PushBack("666");
            adapterData2_->PushBack("777");
            adapterData2_->PushBack("888");
            adapterData2_->PushBack("999");
        }
    }
    ~UiListDemo();
    
    void TearDown();
    void DeleteChildren(UIView* view);
    
    bool OnClick(UIView &view, const ClickEvent &event) override;

    TextAdapter* adapter1_ = nullptr;
    List<const char*>* adapterData2_ = nullptr;

    UILabelButton *btn2_ = nullptr;

    UIViewGroup* mContainer = nullptr;
};