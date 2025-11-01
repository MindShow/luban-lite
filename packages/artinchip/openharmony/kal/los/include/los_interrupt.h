#ifndef _LOS_INTERRUPT_H
#define _LOS_INTERRUPT_H

#include "rtthread.h"
#include "rtdef.h"
#include "los_config.h"
#include "los_compiler.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif /* __cplusplus */
#endif /* __cplusplus */

extern UINT32 ArchIsIntActive(VOID);
extern UINT32 ArchIntLock(VOID);
extern UINT32 ArchIntUnLock(VOID);
extern VOID ArchIntRestore(UINT32 intSave);

#define OS_INT_ACTIVE           (ArchIsIntActive())
#define LOS_IntLock             ArchIntLock
#define LOS_IntUnLock           ArchIntUnLock
#define LOS_IntRestore          ArchIntRestore


#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */

#endif /* _LOS_INTERRUPT_H */
