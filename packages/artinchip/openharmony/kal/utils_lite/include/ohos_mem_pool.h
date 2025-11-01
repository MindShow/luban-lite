#ifndef OHOS_MEM_POOL_H
#define OHOS_MEM_POOL_H

#include "ohos_types.h"
#include <stdint.h>

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

// ohos_mem需要
// #ifndef uint32
// typedef uint32_t   uint32;
// #endif


typedef enum {
    MEM_TYPE_BEGIN = 100,
    MEM_TYPE_UIKIT = MEM_TYPE_BEGIN, /* UIKIT memory pool */
    MEM_TYPE_UIKIT_LSRAM,  /* UIKIT low speed memory pool */
    MEM_TYPE_APPFMK,       /* appexecfmk memory pool */
    MEM_TYPE_APPFMK_LSRAM, /* appexecfmk low speed memory pool */
    MEM_TYPE_ACE,          /* ACE memory pool */
    MEM_TYPE_ACE_LSRAM,    /* ACE low speed memory pool */
    MEM_TYPE_JERRY,        /* jerry script memory pool */
    MEM_TYPE_JERRY_LSRAM,  /* jerry script low speed memory pool */
    MEM_TYPE_JERRY_HEAP,  /* jerry independent heap memory pool */
    MEM_TYPE_HICHAIN,      /* security memory pool */
    MEM_TYPE_SOFTBUS_LSRAM,  /* softbus low speed memory pool */
    MEM_TYPE_I18N_LSRAM = 111, /* global i18n low speed memory pool */
    MEM_TYPE_CJSON_LSRAM = 114,
    MEM_TYPE_APP_VERIFY_LSRAM = 116,

    MEM_TYPE_MAX           /* maximum definition of memory, add a new memory pool before it */
} MemType;


void *OhosMalloc(MemType type, uint32 size);

void OhosFree(void *ptr);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif /* End of #ifndef OHOS_MEM_POOL_H */