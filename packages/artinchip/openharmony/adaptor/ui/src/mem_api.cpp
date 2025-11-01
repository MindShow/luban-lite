
#include "gfx_utils/mem_api.h"
#include "gfx_utils/common_macros.h"
#include "rtthread.h"
#include "rtdevice.h"
#include "mem_init.h"

namespace OHOS {

void* ImageCacheMalloc(const ImageInfo& info)
{
    return rt_memheap_alloc(arkui_get_memheap(), info.dataSize);
}

void ImageCacheFree(ImageInfo& info)
{
    uint8_t* buf = const_cast<uint8_t*>(info.data);
    rt_memheap_free(buf);
    info.data = nullptr;
    return;
}

void* UIMalloc(uint32_t size)
{
    return rt_memheap_alloc(arkui_get_memheap(), size);
}

void UIFree(void* buffer)
{
    rt_memheap_free(buffer);
}

// UIRealloc 未使用, 不适配
//void* UIRealloc(void* buffer, uint32_t size)
} // namespace OHOS
