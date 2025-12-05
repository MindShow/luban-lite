//  OHOS定制接口适配，非posix、cmsis、los、musl标准接口部分

#include "ohos_feature_adaptor.h"
#include "rtthread.h"
#include "ohos_types.h"
#include "ohos_errno.h"

// foundation/ability/ability_lite/services/abilitymgr_lite/include/slite/ability_thread.h 使用，todo 暂不确认具体实现，在OH没有找到
void LP_TaskBegin(void)
{
}

void LP_TaskEnd(void)
{
}

// todo implement for js kvstorekit/filekit 需要关注业务实现
// const char *GetDataPath(void)
// {
//     return "/data";
// }

void RefreshAllServiceTimeStamp(void)
{

}

void *mbedtls_calloc(size_t nmemb, size_t size) {
    return calloc(nmemb, size);
}

void mbedtls_free(void *ptr) {
    free(ptr);
}