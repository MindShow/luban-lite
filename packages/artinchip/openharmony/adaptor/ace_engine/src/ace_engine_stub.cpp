#include<product_adapter.h>
#include<ability_manager.h>
#include<cstdint>
#include<ohos_init.h>


void TerminateWrapper(uint32_t token, bool forceStop)
{
    TerminateAbility(token);
}

extern "C" {
    __attribute__((used))
    void initAceTerminatingHandler(void)
    {
        // 注册终止处理函数到 ProductAdapter
        OHOS::ACELite::ProductAdapter::RegTerminatingHandler(TerminateWrapper);
    }
}

APP_FEATURE_INIT(initAceTerminatingHandler);