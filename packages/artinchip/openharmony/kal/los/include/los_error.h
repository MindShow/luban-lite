#ifndef _LOS_ERRNO_H
#define _LOS_ERRNO_H

#include "los_compiler.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif /* __cplusplus */
#endif /* __cplusplus */

#define LOS_ERRNO_OS_ID                                     ((UINT32)0x00 << 16)
#define LOS_ERRTYPE_ERROR                                   ((UINT32)0x02 << 24)
#define LOS_ERRTYPE_FATAL                                   ((UINT32)0x03 << 24)

#define LOS_ERRNO_OS_FATAL(moduleID, errno)   \
            (LOS_ERRTYPE_FATAL | LOS_ERRNO_OS_ID | ((UINT32)(moduleID) << 8) |  (errno))

#define LOS_ERRNO_OS_ERROR(moduleID, errno)  \
            (LOS_ERRTYPE_ERROR | LOS_ERRNO_OS_ID | ((UINT32)(moduleID) << 8) | (errno))


enum LOS_MODULE_ID {
    LOS_MOD_TSK              = 0x2,
    LOS_MOD_QUE              = 0x6,
    LOS_MOD_SEM              = 0x7,
    LOS_MOD_MUX              = 0X1d
};

#define OS_ERR_MAGIC_WORD           0xa1b2c3f8

#define OS_RETURN_ERROR(errNo) \
    do { \
        (VOID)LOS_ErrHandle("os_unspecific_file", OS_ERR_MAGIC_WORD, errNo, 0, NULL); \
        return (errNo); \
    } while (0)


#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */

#endif /* _LOS_ERRNO_H */
