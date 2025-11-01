#include "arkui_mem_cmd.h"
#include "mem_init.h"


void arkui_mem(void)
{
    rt_kprintf("total memory: %d ", arkui_get_memheap()->pool_size);
    rt_kprintf("used memory : %d ", arkui_get_memheap()->pool_size - arkui_get_memheap()->available_size);
    rt_kprintf("maximum allocated memory: %d\n", arkui_get_memheap()->max_used_size);
}
MSH_CMD_EXPORT(arkui_mem, list memory usage information)

/*
# arkui 使用内存
arkui_mem

*/
