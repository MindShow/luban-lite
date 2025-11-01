
#include "mem_init.h"
#include "rtthread.h"
#include "rtdevice.h"

// 定义ARKUI使用的堆内存大小为1MB
#define ARKUI_HEAP_SIZE (1024 * 1024)

#define ARKUI_ALIGN_SIZE      RT_ALIGN_SIZE                 // 通常是4或8字节对齐

// 定义私有结构体，封装 heap 和元信息
struct arkui_heap {
    rt_uint32_t magic;           // 标记是否初始化成功
    struct rt_memheap memheap;   // 内存堆对象
};

// 静态全局变量：避免外部随意访问
static struct arkui_heap *g_arkui_heap = NULL;

// 堆内存池（1MB）
static rt_uint8_t arkui_heap_pool[ARKUI_HEAP_SIZE] __attribute__((aligned(ARKUI_ALIGN_SIZE)));

// ARKUI 堆初始化函数
int arkui_heap_init(void)
{
    struct arkui_heap *heap;
    rt_uint8_t *data_ptr;
    rt_size_t size;
    rt_err_t result;

    rt_kprintf("Initializing ARKUI memory heap...\n");

    // 1. 获取可用内存大小并向下对齐
    size = RT_ALIGN_DOWN(ARKUI_HEAP_SIZE, ARKUI_ALIGN_SIZE);

    // 2. 将内存池起始位置作为 arkui_heap 结构体
    heap = (struct arkui_heap *)arkui_heap_pool;

    // 3. 计算剩余可用内存（用于动态分配）
    data_ptr = (rt_uint8_t *)(heap + 1);  // 跳过结构体头
    size = size - sizeof(struct arkui_heap);
    size = RT_ALIGN_DOWN(size, ARKUI_ALIGN_SIZE);

    if (size == 0) {
        rt_kprintf("Error: Not enough memory for heap data area.\n");
        return -RT_ENOMEM;
    }

    // 4. 初始化内存堆
    result = rt_memheap_init(&heap->memheap, "arkui_memheap", data_ptr, size);
    if (result != RT_EOK) {
        rt_kprintf("Error: Failed to initialize memheap (code: %d)\n", result);
        return -RT_ERROR;
    }

    // 5. （可选）从系统对象列表中分离（如果不想被 rt_object_find 找到）
    // rt_object_detach((rt_object_t)&heap->memheap);

    // 6. 设置 magic 和其他元信息
    heap->magic = 0x12345678;  // 自定义 magic number，用于校验

    // 7. 保存全局指针
    g_arkui_heap = heap;

    rt_kprintf("ARKUI heap initialized successfully. Size: %d bytes\n", size);
    return RT_EOK;
}

// 可选：提供一个获取内存堆指针的接口
struct rt_memheap *arkui_get_memheap(void)
{
    if (g_arkui_heap && g_arkui_heap->magic == 0x12345678) {
        return &g_arkui_heap->memheap;
    }
    return NULL;
}

// 可选：释放或去初始化（一般不需要）
void arkui_heap_deinit(void)
{
    if (g_arkui_heap) {
        rt_memheap_detach(&g_arkui_heap->memheap);
        g_arkui_heap->magic = 0;
        g_arkui_heap = NULL;
    }
}

INIT_BOARD_EXPORT(arkui_heap_init);