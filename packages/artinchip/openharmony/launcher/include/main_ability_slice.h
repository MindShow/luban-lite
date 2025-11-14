#ifndef MAIN_ABILITY_H
#define OHOS_MAIN_ABILITY_H

#include <components/root_view.h>
#include <components/ui_image_view.h>
#include <components/ui_label.h>
#include <components/ui_label_button.h>
#include <components/ui_swipe_view.h>
#include <pthread.h>
#include "rtthread.h"
#include "gfx_utils/list.h"
#include "ui_config.h"
#include "bundle_info.h"

#include <vector>
#include <map>

namespace OHOS {

class MainAbilitySlice : public UIView :: OnClickListener {
public:
    static MainAbilitySlice *GetInstance();

    MainAbilitySlice() = default;
    ~MainAbilitySlice();

    // 提供给C代码调用的刷新接口
    void RefreshAppListFromExternal();
    
    void OnStart();
    void OnStop();
    void OnPause();    // 暂停UI
    void OnResume();   // 恢复UI

    void SetHead();
    void SetTail();
    void SetImageView();
    void SetSwipe();
    void AddFirstView();
    void AddSecondView();
    
    void ReleaseView();

    void NativeTestRun();
    void NativeTestStop();
private:
    UISwipeView* swipeView_ { nullptr };
    UIViewGroup* secondView { nullptr };
    UIViewGroup* mContainer = nullptr;
    UIImageView* uiImageView_ { nullptr };
    UILabel* lableHead_ { nullptr };
    UILabel* lableDate_ { nullptr };
    UILabel* lableTail_ { nullptr };
    RootView *rootview_ { nullptr };
    std::vector<UILabelButton*> mAppButtons;
    std::map<UIView*, std::string> mAppButtonMap; // 存储按钮到bundleName的映射

    rt_timer_t timeTimer_ = nullptr;
    static const int TIME_UPDATE_INTERVAL = 1000; // 1秒更新一次    
    // 更新时间显示的方法
    void UpdateTimeDisplay();
    static void TimeUpdateCallback(void* context);

    void DeleteChildren(UIView* view);
    void TearDown();
    bool OnClick(UIView &view, const ClickEvent &event) override;

    void RefreshAppList();
    void ClearAppButtons();
    void StartApp(const char* bundleName);

    void ResetTimeState();

    bool isInitialized_ = false;
    bool isVisible_ = false;

    int lastMinute_ = -1;
    int lastDay_ = -1;

    static pthread_mutex_t mutex_;
    static MainAbilitySlice *instance_;
};
} // namespace OHOS
#endif
