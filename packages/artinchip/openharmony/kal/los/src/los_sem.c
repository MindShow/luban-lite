#include "los_sem.h"
#include <stdbool.h>

#define MAX_SEMAPHORE_HANDLES 16

/* 信号量映射表结构 */
typedef struct {
    rt_sem_t rt_sem;
    UINT32 liteos_handle;
    bool used;
} semaphore_mapping_t;

static semaphore_mapping_t sem_map[MAX_SEMAPHORE_HANDLES];
static UINT32 next_sem_handle_id = 0x2000;

static void init_semaphore_map(void)
{
    for (int i = 0; i < MAX_SEMAPHORE_HANDLES; i++) {
        sem_map[i].rt_sem = RT_NULL;
        sem_map[i].liteos_handle = 0;
        sem_map[i].used = false;
    }
}

static rt_sem_t find_rt_sem_by_handle(unsigned int semHandle)
{
    for (int i = 0; i < MAX_SEMAPHORE_HANDLES; i++) {
        if (sem_map[i].used && sem_map[i].liteos_handle == semHandle) {
            return sem_map[i].rt_sem;
        }
    }
    return RT_NULL;
}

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

UINT32 LOS_SemCreate(UINT16 count, UINT32 *semHandle)
{
    return LOS_RT_SemCreate(count, OS_SEM_COUNTING_MAX_COUNT, semHandle);
}

UINT32 LOS_BinarySemCreate(UINT16 count, UINT32 *semHandle)
{
    return LOS_RT_SemCreate(count, OS_SEM_COUNTING_MAX_COUNT, semHandle);
}

UINT32 LOS_RT_SemCreate(UINT16 count, UINT16 maxCount, UINT32 *semHandle)
{
    int i;
    int free_slot = -1;

    /* 静态初始化检查 */
    static bool sem_initialized = false;
    if (!sem_initialized) {
        init_semaphore_map();
        sem_initialized = true;
    }

    if (semHandle == RT_NULL) {
        return LOS_ERRNO_SEM_PTR_NULL;
    }

     /* 查找空闲槽位 */
    for (i = 0; i < MAX_SEMAPHORE_HANDLES; i++) {
        if (!sem_map[i].used) {
            free_slot = i;
            break;
        }
    }
    
    if (free_slot == -1) {
        return LOS_ERRNO_SEM_NO_MEMORY;
    }

    if (count > maxCount) {
        return LOS_ERRNO_SEM_OVERFLOW;
    }

    // 动态生成name
    static rt_uint16_t sem_counter = 0;   
    char name[RT_NAME_MAX];
    rt_snprintf(name, sizeof(name), "los_sem%u", sem_counter++);  // 格式化生成名称

    rt_sem_t sem = rt_sem_create(name, count, RT_IPC_FLAG_FIFO);
    if (sem == RT_NULL) {
        return LOS_ERRNO_SEM_PTR_NULL;
    }

    /* 设置映射关系 */
    sem_map[free_slot].rt_sem = sem;
    sem_map[free_slot].liteos_handle = next_sem_handle_id;
    sem_map[free_slot].used = true;
    
    /* 更新下一个句柄ID */
    if (next_sem_handle_id == 0xFFFFFFFF) {
        next_sem_handle_id = 0x2000;
    } else {
        next_sem_handle_id++;
    }
    
    *semHandle = sem_map[free_slot].liteos_handle;
    return LOS_OK;
}

UINT32 LOS_SemDelete(UINT32 semHandle)
{
    int i;
    int found_slot = -1;

    if (semHandle == RT_NULL) {
        return LOS_ERRNO_SEM_PTR_NULL;
    }

    /* 查找对应的映射项 */
    for (i = 0; i < MAX_SEMAPHORE_HANDLES; i++) {
        if (sem_map[i].used && sem_map[i].liteos_handle == semHandle) {
            found_slot = i;
            break;
        }
    }

    if (found_slot == -1) {
        return LOS_ERRNO_SEM_INVALID;
    }

    rt_err_t ret = rt_sem_delete(sem_map[found_slot].rt_sem);
    if (ret != RT_EOK) {
        return LOS_ERRNO_SEM_INVALID;
    }

    /* 清空映射项 */
    sem_map[found_slot].rt_sem = RT_NULL;
    sem_map[found_slot].liteos_handle = 0;
    sem_map[found_slot].used = false;
    
    return LOS_OK;
}

UINT32 LOS_SemPost(UINT32 semHandle)
{
    if (semHandle == RT_NULL) {
        return LOS_ERRNO_SEM_PTR_NULL;
    }

    /* 查找对应的 RT-Thread 信号量 */
    rt_sem_t sem = find_rt_sem_by_handle(semHandle);

    if (sem == RT_NULL) {
        return LOS_ERRNO_SEM_PTR_NULL;
    }

    rt_err_t ret = rt_sem_release(sem);

    return ret == RT_EOK ? LOS_OK : LOS_ERRNO_SEM_INVALID;
}

UINT32 LOS_SemPend(UINT32 semHandle, UINT32 timeout)
{
    rt_sem_t sem;
    rt_int32_t tick;

    if (semHandle == RT_NULL) {
        return LOS_ERRNO_SEM_PTR_NULL;
    }

    /* 查找对应的 RT-Thread 信号量 */
    sem = find_rt_sem_by_handle(semHandle);
    if (sem == RT_NULL) {
        return LOS_ERRNO_SEM_PTR_NULL;
    }

    /* 转换超时时间 */
    tick = convert_timeout(timeout);

    rt_err_t ret = rt_sem_take(sem, tick);
    return ret == RT_EOK ? LOS_OK : LOS_ERRNO_SEM_INVALID;
}
