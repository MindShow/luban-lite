
#ifndef __MEM_INIT_H__
#define __MEM_INIT_H__

#ifdef __cplusplus
extern "C" {
#endif

int arkui_heap_init(void);
struct rt_memheap *arkui_get_memheap(void);

#ifdef __cplusplus
}
#endif

#endif