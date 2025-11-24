#ifndef _LOS_SEM_H
#define _LOS_SEM_H

#include "los_task.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif /* __cplusplus */
#endif /* __cplusplus */

#define LOS_ERRNO_SEM_NO_MEMORY    LOS_ERRNO_OS_ERROR(LOS_MOD_SEM, 0x00)
#define LOS_ERRNO_SEM_INVALID      LOS_ERRNO_OS_ERROR(LOS_MOD_SEM, 0x01)
#define LOS_ERRNO_SEM_PTR_NULL     LOS_ERRNO_OS_ERROR(LOS_MOD_SEM, 0x02)
#define LOS_ERRNO_SEM_ALL_BUSY     LOS_ERRNO_OS_ERROR(LOS_MOD_SEM, 0x03)
#define LOS_ERRNO_SEM_PEND_INTERR  LOS_ERRNO_OS_ERROR(LOS_MOD_SEM, 0x05)
#define LOS_ERRNO_SEM_TIMEOUT      LOS_ERRNO_OS_ERROR(LOS_MOD_SEM, 0x07)
#define LOS_ERRNO_SEM_OVERFLOW     LOS_ERRNO_OS_ERROR(LOS_MOD_SEM, 0x08)

extern UINT32 LOS_BinarySemCreate(UINT16 count, UINT32 *semHandle);
extern UINT32 LOS_SemCreate(UINT16 count, UINT32 *semHandle);
UINT32 LOS_RT_SemCreate(UINT16 count, UINT16 maxCount, UINT32 *semHandle);
extern UINT32 LOS_SemDelete(UINT32 semHandle);
extern UINT32 LOS_SemPost(UINT32 semHandle);
extern UINT32 LOS_SemPend(UINT32 semHandle, UINT32 timeout);

#define OS_SEM_BINARY_MAX_COUNT     1


#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */

#endif /* _LOS_SEM_H */
