#ifndef OHOS_NATIVE_ABILITY_H
#define OHOS_NATIVE_ABILITY_H

#include <pthread.h>
#include "slite_ability.h"

namespace OHOS {
namespace NATIVELite {
class NativeAbility final : public SliteAbility {
public:
    static NativeAbility &GetInstance(void);
    void InstallAbility(void);
    explicit NativeAbility(const char *bundleName);
    virtual ~NativeAbility() = default;
    void OnCreate(const Want &want) override;
    void OnForeground(const Want &want) override;
    void OnBackground() override;
    void OnDestroy() override;
    void HandleExtraMessage(const AbilitySlite::SliteAbilityInnerMsg &innerMsg) override;

private:
    bool isInitialized_ = false;
    static pthread_mutex_t mutex_;
    static NativeAbility *instance_;
};
} // namespace ACELite
} // namespace OHOS
#endif // OHOS_NATIVE_ABILITY_H