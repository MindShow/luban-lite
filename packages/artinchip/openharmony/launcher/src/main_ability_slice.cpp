#include <common/screen.h>
#include <components/ui_label.h>
#include <components/ui_label_button.h>

#include "main_ability_slice.h"
#include "bundle_manager.h"
#include "ability_manager.h"

#include "hilog_lite_adaptor.h"
#include "test_ability.h"

namespace OHOS {

MainAbilitySlice* MainAbilitySlice::instance_ = nullptr;
pthread_mutex_t MainAbilitySlice::mutex_ = PTHREAD_MUTEX_INITIALIZER;

MainAbilitySlice* MainAbilitySlice::GetInstance()
{
    if (MainAbilitySlice::instance_ == nullptr) {
        pthread_mutex_lock(&MainAbilitySlice::mutex_);
        if (MainAbilitySlice::instance_ == nullptr) {
            MainAbilitySlice::instance_ = new MainAbilitySlice();
        }
        pthread_mutex_unlock(&MainAbilitySlice::mutex_);
    }
    // 返回单例实例
    return MainAbilitySlice::instance_;
}


MainAbilitySlice::~MainAbilitySlice()
{
    ReleaseView();
}

// 释放所有动态创建的UI元素
void MainAbilitySlice::ReleaseView() {
    // 停止并释放定时器
    if (timeTimer_ != nullptr) {
        rt_timer_stop(timeTimer_);
        rt_timer_delete(timeTimer_);
        timeTimer_ = nullptr;
    }
    // 清空应用按钮
    ClearAppButtons();
    mAppButtonMap.clear();

    if (swipeView_) { delete swipeView_; swipeView_ = nullptr; }
    if (uiImageView_) { delete uiImageView_; uiImageView_ = nullptr; }
    if (lableHead_) { delete lableHead_; lableHead_ = nullptr; }
    if (lableDate_) { delete lableDate_; lableDate_ = nullptr; }
    if (lableTail_) { delete lableTail_; lableTail_ = nullptr; }
    if (mContainer) { delete mContainer; mContainer = nullptr; }
}

void MainAbilitySlice::DeleteChildren(UIView* view)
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

//移除销毁页面并去除按键监听
void MainAbilitySlice::TearDown()
{
    RootView::GetInstance()->Remove(mContainer);
    DeleteChildren(mContainer);
}

void MainAbilitySlice::ClearAppButtons()
{
    mAppButtonMap.clear();
    for (auto button : mAppButtons) {
        if (secondView && button) {
            // 找到按钮的父容器（UIViewGroup）并删除
            UIView* parent = button->GetParent();
            if (parent && parent != secondView) {
                secondView->Remove(parent);
                delete parent;
            } else {
                secondView->Remove(button);
            }
        }
        delete button;
    }
    mAppButtons.clear();
}

void MainAbilitySlice::RefreshAppListFromExternal()
{
    RefreshAppList();
}

void MainAbilitySlice::RefreshAppList()
{
    // 清空现有按钮
    ClearAppButtons();
    
    // 获取新的应用列表
    const int flags = 0;
    BundleInfo *bundleInfos = nullptr;
    int32_t count = 0;
    int ret = GetBundleInfos(flags, &bundleInfos, &count);
    if (ret != 0 || count == 0) {
        if(bundleInfos != nullptr) {
            for (int i = 0; i < count; i++) {
                ClearBundleInfo(bundleInfos + i);
            }
            AdapterFree(bundleInfos);
        }
        secondView->Invalidate();
        return;
    }
    
    // 创建新的应用按钮（带图标）
    int startY = 10; // 在标题下方开始
    int buttonHeight = 60; // 增加高度以容纳图标
    int buttonSpacing = 5;
    int iconSize = 40; // 图标大小
    int textLeftMargin = 50; // 文本左边距
    
    int i = 0;
    for (; i < count; i++) {
        UIViewGroup* appItem = new UIViewGroup();
        appItem->SetPosition(50, startY + i * (buttonHeight + buttonSpacing), 
                           Screen::GetInstance().GetWidth() - 100, buttonHeight);
        
        // 1. 添加应用图标
        UIImageView* iconView = new UIImageView();
        int iconX = 5;
        int iconY = (buttonHeight - iconSize) / 2;
        const char* iconPath = bundleInfos[i].smallIconPath;
        
        if (iconPath != nullptr && strlen(iconPath) > 0) {
            rt_kprintf("Loading icon for %s: %s\n", bundleInfos[i].bundleName, iconPath);
            iconView->SetSrc(iconPath);
        } else {
            // 如果没有图标，使用默认图标
            rt_kprintf("No icon found for %s, using default\n", bundleInfos[i].bundleName);
            iconView->SetStyle(STYLE_BACKGROUND_COLOR, Color::Gray().full);
        }
        
        iconView->SetPosition(iconX, iconY, iconSize, iconSize);
        appItem->Add(iconView);
        
        // 2. 添加应用名称
        UILabel* nameLabel = new UILabel();
        int labelX = iconX + iconSize + 10;
        int labelWidth = Screen::GetInstance().GetWidth() - 100 - labelX - 5;
        
        // 使用 label（应用显示名称）如果存在，否则使用 bundleName
        const char* displayName = bundleInfos[i].label;
        rt_kprintf("displayName = %s \n", displayName);
        if (displayName == nullptr || strlen(displayName) == 0) {
            displayName = bundleInfos[i].bundleName;
        }
        
        nameLabel->SetPosition(labelX, 0, labelWidth, buttonHeight);
        nameLabel->SetText(displayName);
        nameLabel->SetAlign(TEXT_ALIGNMENT_LEFT, TEXT_ALIGNMENT_CENTER);
        nameLabel->SetFont(FOND_PATH, 20);
        nameLabel->SetStyle(STYLE_TEXT_COLOR, Color::White().full);
        appItem->Add(nameLabel);
        
        // 3. 创建透明的按钮覆盖整个区域用于点击
        UILabelButton *appButton = new UILabelButton();
        appButton->SetPosition(0, 0, Screen::GetInstance().GetWidth() - 100, buttonHeight);
        appButton->SetText(""); // 空文本
        appButton->SetOnClickListener(this);
        appButton->SetStyle(STYLE_BACKGROUND_OPA, 0); // 完全透明
        appButton->SetStyle(STYLE_BACKGROUND_COLOR, Color::Black().full);
        
        
        appItem->Add(appButton);
        secondView->Add(appItem);

        // 保存映射关系
        mAppButtonMap[appButton] = bundleInfos[i].bundleName;
        
        // 保存按钮引用
        mAppButtons.push_back(appButton);
        
        rt_kprintf("Added app item: %s (%s)\n", displayName, bundleInfos[i].bundleName);
    }

    UILabelButton *appButton = new UILabelButton();
    appButton->SetPosition(50, startY + i * (buttonHeight + buttonSpacing), Screen::GetInstance().GetWidth() - 100, buttonHeight);
    appButton->SetText("test native");
    appButton->SetOnClickListener(this);

    secondView->Add(appButton);
    mAppButtons.push_back(appButton);
    
    if(bundleInfos != nullptr) {
        for (int i = 0; i < count; i++) {
            ClearBundleInfo(bundleInfos + i);
        }
        AdapterFree(bundleInfos);
    }
    secondView->Invalidate();
    rt_kprintf("App list refreshed successfully\n");
}

void MainAbilitySlice::StartApp(const char* bundleName)
{
    Want want = {0};
    ElementName elementName = {0};
    elementName.abilityName = const_cast<char*>("default");
    elementName.bundleName = const_cast<char*>(bundleName);
    SetWantElement(&want, elementName);
    int ans = StartAbility(&want);
    ClearWant(&want);
}


void MainAbilitySlice::SetHead()
{
    time_t t = time(nullptr);
    struct tm* st = localtime(&t);

    int screenWidth = Screen::GetInstance().GetWidth();
    int halfHeight = LABLE_TITLE_HEIGHT / 2;

    // ===== 第一个 Label：显示时间（上半部分）=====
    UILabel* labelTime = new UILabel();

    labelTime->SetPosition(0, 0, screenWidth, halfHeight); // 上半区域
    labelTime->SetAlign(TEXT_ALIGNMENT_CENTER, TEXT_ALIGNMENT_CENTER);
    labelTime->SetFont(FOND_PATH, 60);
    labelTime->SetStyle(STYLE_TEXT_COLOR, Color::ColorTo32(Color::White()));
    labelTime->SetStyle(STYLE_BACKGROUND_OPA, TOTAL_OPACITY);

    // ===== 第二个 Label：显示日期（下半部分）=====
    UILabel* labelDate = new UILabel();
    labelDate->SetPosition(0, halfHeight, screenWidth, halfHeight); // 下半区域
    labelDate->SetAlign(TEXT_ALIGNMENT_CENTER, TEXT_ALIGNMENT_CENTER);
    labelDate->SetFont(FOND_PATH, 30);
    labelDate->SetStyle(STYLE_TEXT_COLOR, Color::ColorTo32(Color::White()));
    labelDate->SetStyle(STYLE_BACKGROUND_OPA, TOTAL_OPACITY);

    lableHead_ = labelTime;
    lableDate_ = labelDate;

    // 初始更新时间显示
    UpdateTimeDisplay();

    // 创建定时器定期更新时间
    timeTimer_ = rt_timer_create("time_update", 
                                TimeUpdateCallback,
                                this,
                                TIME_UPDATE_INTERVAL,
                                RT_TIMER_FLAG_PERIODIC | RT_TIMER_FLAG_SOFT_TIMER);
    if (timeTimer_ != nullptr) {
        rt_timer_start(timeTimer_);
        rt_kprintf("Time update timer started\n");
    } else {
        rt_kprintf("Failed to create time update timer\n");
    }
}

void MainAbilitySlice::UpdateTimeDisplay()
{
    if (lableHead_ == nullptr || lableDate_ == nullptr) {
        rt_kprintf("Time display labels not initialized\n");
        return;
    }

    time_t t = time(nullptr);
    struct tm* st = localtime(&t);

    // 只有当分钟数发生变化时才更新时间显示
    if (st->tm_min != lastMinute_) {
        lastMinute_ = st->tm_min;
        // 更新时间显示
        char timeStr[16] = {0};
        sprintf_s(timeStr, sizeof(timeStr), "%02d:%02d", st->tm_hour, st->tm_min);
        lableHead_->SetText(timeStr);
        lableHead_->Invalidate();
    }

    // 只有当日期发生变化时才更新日期显示
    if (st->tm_mday != lastDay_) {
        lastDay_ = st->tm_mday;
        
        char dateStr[64] = {0};
        const char* weekdays[] = { "星期日", "星期一", "星期二", "星期三", "星期四", "星期五", "星期六" };
        sprintf_s(dateStr, sizeof(dateStr),
                  "%d年%d月%d日 %s",
                  st->tm_year + 1900,
                  st->tm_mon + 1,
                  st->tm_mday,
                  weekdays[st->tm_wday]);
        lableDate_->SetText(dateStr);
        lableDate_->Invalidate();
    }
}

void MainAbilitySlice::TimeUpdateCallback(void* parameter)
{
    MainAbilitySlice* slice = static_cast<MainAbilitySlice*>(parameter);
    if (slice != nullptr) {
        slice->UpdateTimeDisplay();
    }
}

void MainAbilitySlice::ResetTimeState()
{
    lastMinute_ = -1;
    lastDay_ = -1;
}

void MainAbilitySlice::SetTail()
{
    UILabel* label = new UILabel();
    // mContainer->Add(label);
    label->SetPosition(0, Screen::GetInstance().GetHeight() - LABLE_TAIL_HEIGHT,
                       Screen::GetInstance().GetWidth(), LABLE_TAIL_HEIGHT/2);
    char buf[TMP_BUF_SIZE] = { 0 };
    sprintf_s(buf, sizeof(buf), "%d 步", 10000);
    label->SetText(buf);
    label->SetAlign(TEXT_ALIGNMENT_CENTER, TEXT_ALIGNMENT_CENTER);
    label->SetFont(FOND_PATH, 30);
    label->SetStyle(STYLE_TEXT_COLOR, Color::ColorTo32(Color::White()));
    label->SetStyle(STYLE_BACKGROUND_OPA, TOTAL_OPACITY);

    lableTail_ = label;
}

void MainAbilitySlice::SetImageView()
{
    uiImageView_ = new UIImageView();

    // ===== 计算中间可用区域 =====
    int topMargin = LABLE_TITLE_HEIGHT;        // 顶部已用：120
    int bottomMargin = LABLE_TAIL_HEIGHT;      // 底部已用：60
    int availableHeight = Screen::GetInstance().GetHeight() - topMargin - bottomMargin;


    int x = (Screen::GetInstance().GetWidth() - IMAGE_WIDTH) / 2;
    int y = topMargin + (availableHeight - IMAGE_HEIGHT) / 2;
    uiImageView_->SetPosition(x, y, IMAGE_WIDTH, IMAGE_HEIGHT);
    uiImageView_->SetStyle(STYLE_BACKGROUND_COLOR, Color::ColorTo32(Color::Black()));
    uiImageView_->SetSrc(TABLE_BACKGROUND);
    uiImageView_->SetStyle(STYLE_BACKGROUND_OPA, UN_OPACITY);
}

void MainAbilitySlice::OnStart()
{
    if (isInitialized_) {
        rt_kprintf("MainAbilitySlice already initialized, skipping\n");
        return;
    }
    int width = Screen::GetInstance().GetWidth();
    int height = Screen::GetInstance().GetHeight();

    RootView* rootView = RootView::GetInstance();

    // 清理可能的残留
    if (mContainer) {
        ReleaseView();
    }
    ResetTimeState();
    rootView->SetPosition(0, 0);
    rootView->Resize(width, height);
    rootView->SetStyle(STYLE_BACKGROUND_OPA, UN_OPACITY);
    rootView->SetStyle(STYLE_BACKGROUND_COLOR, Color::ColorTo32(Color::GetColorFromRGB(0x30, 0x30, 0x30)));

    mContainer = new UIViewGroup(); // 页面容器
    if(nullptr == mContainer) return;
    mContainer->SetPosition(0, 0);
    mContainer->Resize(width, height);
    mContainer->SetStyle(STYLE_BACKGROUND_COLOR, Color::Black().full);
    RootView::GetInstance()->Add(mContainer);

    UISwipeView* swipe = new UISwipeView(UISwipeView::HORIZONTAL);
    swipe->SetIntercept(true);
    swipe->SetPosition(0, 30, width, height);
    swipe->SetLoopState(true);
    swipe->SetAnimatorTime(100); // 100: mean animator drag time(ms)
    swipeView_ = swipe;
    mContainer->Add(swipe);

    AddFirstView();           // 添加首页
    AddSecondView();          // 添加第二页

    isInitialized_ = true;
    isVisible_ = true;        // 同步标记 UI 可见
    rootView->Invalidate();
}

void MainAbilitySlice::AddFirstView()
{
    UIViewGroup* firstView = new UIViewGroup();
    firstView->SetPosition(0, 0, Screen::GetInstance().GetWidth(), Screen::GetInstance().GetHeight());
    firstView->SetStyle(STYLE_BACKGROUND_OPA, TOTAL_OPACITY);
    SetHead();
    SetImageView();
    SetTail();
    firstView->Add(lableHead_);
    firstView->Add(lableDate_);
    firstView->Add(uiImageView_);
    firstView->Add(lableTail_);
    firstView->SetStyle(STYLE_BACKGROUND_COLOR, Color::Purple().full);
    swipeView_->Add(firstView);
}

void MainAbilitySlice::AddSecondView()
{
    secondView = new UIViewGroup();
    secondView->SetPosition(0, 0, Screen::GetInstance().GetWidth(), Screen::GetInstance().GetHeight());
    secondView->SetStyle(STYLE_BACKGROUND_OPA, TOTAL_OPACITY);
    secondView->SetStyle(STYLE_BACKGROUND_COLOR, Color::Red().full);
    // 获取应用列表并显示
    RefreshAppList();
    swipeView_->Add(secondView);
}

bool MainAbilitySlice::OnClick(UIView& view, const ClickEvent& event)
{
    for (auto& appButton : mAppButtons) {
        if (&view == appButton) {
            const char* text = appButton->GetText();
            if (strcmp(text, "test native") == 0) {
                NativeTestRun();
                return true;
            }
            auto it = mAppButtonMap.find(appButton);
            if (it != mAppButtonMap.end()) {
                rt_kprintf("Starting app: %s\n", it->second.c_str());
                StartApp(it->second.c_str());
            } else {
                rt_kprintf("Error: bundleName not found in map\n");
            }
            return true;
        }
    }
    return true;
}

void MainAbilitySlice::OnStop()
{
    if (!isInitialized_) {
        return;
    }
    
    // 完全清理UI
    TearDown();
    isInitialized_ = false;
    isVisible_ = false;
}

void MainAbilitySlice::OnPause()
{
    if (!isInitialized_ || !isVisible_) {
        return;
    }
    // 隐藏UI但不销毁
    if (mContainer) {
        mContainer->SetVisible(false);
    }
    
    isVisible_ = false;

    // 停止定时器以节省资源
    if (timeTimer_ != nullptr) {
        rt_timer_stop(timeTimer_);
        rt_kprintf("Time timer stopped on pause\n");
    }
}

void MainAbilitySlice::OnResume()
{
    if (!isInitialized_) {
        OnStart();
        return;
    }

    if (isVisible_) {
        return;
    }
    ResetTimeState();
    // 显示UI并刷新
    if (mContainer) {
        mContainer->SetVisible(true);
        // 立即更新时间显示（确保显示最新时间）
        UpdateTimeDisplay();
        
        // 重启定时器（如果定时器存在）
        if (timeTimer_ != nullptr) {
            rt_timer_start(timeTimer_);
            rt_kprintf("Time timer restarted on resume\n");
        }
        // 刷新应用列表（可能有新安装的应用）
        RefreshAppList();
    }
    
    RootView::GetInstance()->Invalidate();
    isVisible_ = true;
}

void MainAbilitySlice::NativeTestRun()
{
    RunNativeTest();
}

void MainAbilitySlice::NativeTestStop()
{
    StopNativeTest();
}


} // namespace OHOS
