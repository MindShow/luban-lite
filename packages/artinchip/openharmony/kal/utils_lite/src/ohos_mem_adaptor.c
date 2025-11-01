#include "ohos_mem_pool.h"
#include "rtthread.h"

// 有需要可根据不同的MemType走不同堆分配

void *OhosMalloc(MemType type, uint32 size)
{
    if (size == 0) {
        return NULL;
    }
    return malloc(size);
}

void OhosFree(void *ptr)
{
    free(ptr);
}