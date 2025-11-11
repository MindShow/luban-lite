#ifndef HOS_LITE_HILOG_ADAPTOR_H
#define HOS_LITE_HILOG_ADAPTOR_H

// hilog_lite
#include "pthread.h"
#include "hiview_log.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */

void BindHilog2RtLog();
void UnBindHilog2RtLog();

#define OH_ADT_DEBUG(fmt, ...)   rt_kprintf("[%s][%s][%d] " fmt "\n", rt_thread_self()->name, __FUNCTION__, __LINE__, ##__VA_ARGS__);
#define OH_ADT_ERR(fmt, ...)   rt_kprintf("[%s][%s][%d][err] " fmt "\n", rt_thread_self()->name, __FUNCTION__, __LINE__, ##__VA_ARGS__);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif /* End of #ifndef HOS_LITE_HIVIEW_LOG_H */
/** @} */
