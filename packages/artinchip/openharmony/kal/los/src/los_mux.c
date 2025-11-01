#include "los_mux.h"
#include <stdbool.h>

#define MAX_MUTEX_HANDLES 16
/* 映射表结构 */
typedef struct {
    rt_mutex_t rt_mutex;      /* RT-Thread 互斥锁指针 */
    UINT32 liteos_handle;     /* LiteOS 风格的句柄 */
    bool used;                /* 是否已使用 */
} mutex_mapping_t;

static mutex_mapping_t mutex_map[MAX_MUTEX_HANDLES];
static UINT32 next_mutex_handle_id = 0x1000;  /* LiteOS 句柄起始值 */

/* 内部函数：初始化映射表 */
static void init_mutex_map(void)
{
    for (int i = 0; i < MAX_MUTEX_HANDLES; i++) {
        mutex_map[i].rt_mutex = RT_NULL;
        mutex_map[i].liteos_handle = 0;
        mutex_map[i].used = false;
    }
}

/* 内部函数：通过句柄查找 RT-Thread mutex */
static rt_mutex_t find_rt_mutex_by_handle(UINT32 muxHandle)
{    
    for (int i = 0; i < MAX_MUTEX_HANDLES; i++) {
        if (mutex_map[i].used && mutex_map[i].liteos_handle == muxHandle) {
            return mutex_map[i].rt_mutex;
        }
    }
    
    return RT_NULL;
}

/* 内部函数：转换超时时间 */
static rt_int32_t convert_timeout(UINT32 timeout)
{
    if (timeout == LOS_WAIT_FOREVER) {
        return RT_WAITING_FOREVER;
    } else if (timeout == 0) {
        return 0;
    } else {
        rt_int32_t tick = rt_tick_from_millisecond(timeout);
        return (tick <= 0) ? 1 : tick;
    }
}

UINT32 LOS_MuxCreate(UINT32 *muxHandle)
{
    int i;
    int free_slot = -1;
    rt_mutex_t rt_mutex;

    /* 静态初始化检查 */
    static bool mutex_initialized = false;
    if (!mutex_initialized) {
        init_mutex_map();
        mutex_initialized = true;
    }

    if (muxHandle == RT_NULL) {
        return LOS_ERRNO_MUX_PTR_NULL;
    }

    /* 查找空闲槽位 */
    for (i = 0; i < MAX_MUTEX_HANDLES; i++) {
        if (!mutex_map[i].used) {
            free_slot = i;
            break;
        }
    }

     if (free_slot == -1) {
        return LOS_ERRNO_MUX_NO_MEMORY;
    }

    // 动态生成name
    static rt_uint16_t mux_counter = 0;   
    char name[RT_NAME_MAX];
    rt_snprintf(name, sizeof(name), "los_mux%u", mux_counter++);  // 格式化生成名称

    rt_mutex = rt_mutex_create(name, RT_IPC_FLAG_PRIO); 
    if (rt_mutex == RT_NULL) {
        return LOS_ERRNO_MUX_PTR_NULL;
    }

    /* 设置映射关系 */
    mutex_map[free_slot].rt_mutex = rt_mutex;
    mutex_map[free_slot].liteos_handle = next_mutex_handle_id;
    mutex_map[free_slot].used = true;

    /* 更新下一个句柄ID，处理溢出 */
    if (next_mutex_handle_id == 0xFFFFFFFF) {
        next_mutex_handle_id = 0x1000;
    } else {
        next_mutex_handle_id++;
    }

    *muxHandle = mutex_map[free_slot].liteos_handle;

    return LOS_OK;
}

UINT32 LOS_MuxPend(UINT32 muxHandle, UINT32 timeout)
{
    rt_mutex_t mutex;
    rt_int32_t tick;

    if (muxHandle == RT_NULL) {
        return LOS_ERRNO_MUX_PTR_NULL;
    }

    /* 查找对应的 RT-Thread mutex */
    mutex = find_rt_mutex_by_handle(muxHandle);
    if (mutex == RT_NULL) {
        return LOS_ERRNO_MUX_INVALID;
    }

    /* 转换超时时间 */
    tick = convert_timeout(timeout);

    rt_err_t ret = rt_mutex_take(mutex, tick);

    return ret == RT_EOK ? LOS_OK : LOS_ERRNO_MUX_INVALID;
}

UINT32 LOS_MuxPost(UINT32 muxHandle)
{
    rt_mutex_t mutex;

    if (muxHandle == RT_NULL) {
        return LOS_ERRNO_MUX_PTR_NULL;
    }

    /* 查找对应的 RT-Thread mutex */
    mutex = find_rt_mutex_by_handle(muxHandle);
    if (mutex == RT_NULL) {
        return LOS_ERRNO_MUX_PTR_NULL;
    }

    rt_err_t ret = rt_mutex_release(mutex); // 释放

    return ret == RT_EOK ? LOS_OK : LOS_ERRNO_MUX_INVALID;
}

UINT32 LOS_MuxDelete(UINT32 muxHandle)
{
    int i;
    int found_slot = -1;

    if (muxHandle == RT_NULL) {
        return LOS_ERRNO_MUX_PTR_NULL;
    }

    /* 查找对应的映射项 */
    for (i = 0; i < MAX_MUTEX_HANDLES; i++) {
        if (mutex_map[i].used && mutex_map[i].liteos_handle == muxHandle) {
            found_slot = i;
            break;
        }
    }

    if (found_slot == -1) {
        return LOS_ERRNO_MUX_INVALID;
    }

    rt_err_t ret = rt_mutex_delete(mutex_map[found_slot].rt_mutex);
    if (ret != RT_EOK) {
        return LOS_ERRNO_MUX_INVALID;
    }

    /* 清空映射项 */
    mutex_map[found_slot].rt_mutex = RT_NULL;
    mutex_map[found_slot].liteos_handle = 0;
    mutex_map[found_slot].used = false;
    return LOS_OK;
}
