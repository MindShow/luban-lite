#include "los_task.h"
#include "los_config.h"
#include <stdbool.h>

#define MAX_THREAD_HANDLES 16


/* 任务表映射表*/
typedef struct {
    rt_thread_t thread;
    UINT32 taskID;
    bool used;
} thread_mapping_t;

static thread_mapping_t thread_map[MAX_THREAD_HANDLES];
static UINT32 next_thread_handle_id = 0x3000;

static void init_thread_map(void)
{
    for (int i = 0; i < MAX_THREAD_HANDLES; i++) {
        thread_map[i].thread = RT_NULL;
        thread_map[i].taskID = 0;
        thread_map[i].used = false;
    }
}

static rt_thread_t find_rt_thread_by_handle(UINT32 taskID)
{
    for (int i = 0; i < MAX_THREAD_HANDLES; i++) {
        if (thread_map[i].used && thread_map[i].taskID == taskID) {
            return thread_map[i].thread;
        }
    }
    return RT_NULL;
}

UINT32 LOS_CurTaskIDGet(VOID)
{   
    return (UINT32)rt_thread_self();
}

static UINT32 OsTaskInitParamCheck(TSK_INIT_PARAM_S *taskInitParam)
{
    if (taskInitParam == NULL) {
        return LOS_ERRNO_TSK_PTR_NULL;
    }

    if (taskInitParam->pcName == NULL) {
        return LOS_ERRNO_TSK_NAME_EMPTY;
    }

    if (taskInitParam->pfnTaskEntry == NULL) {
        return LOS_ERRNO_TSK_ENTRY_NULL;
    }

    if ((taskInitParam->usTaskPrio) > OS_TASK_PRIORITY_LOWEST) {
        return LOS_ERRNO_TSK_PRIOR_ERROR;
    }

    // if (((taskInitParam->usTaskPrio) == OS_TASK_PRIORITY_LOWEST)
    //     && (taskInitParam->pfnTaskEntry != OS_IDLE_TASK_ENTRY)) {
    //     return LOS_ERRNO_TSK_PRIOR_ERROR;
    // }

    if (taskInitParam->uwStackSize > LOSCFG_SYS_HEAP_SIZE) {
        return LOS_ERRNO_TSK_STKSZ_TOO_LARGE;
    }

    if (taskInitParam->uwStackSize == 0) {
        taskInitParam->uwStackSize = LOSCFG_BASE_CORE_TSK_DEFAULT_STACK_SIZE;
    }

    if (taskInitParam->uwStackSize < LOSCFG_BASE_CORE_TSK_MIN_STACK_SIZE) {
        return LOS_ERRNO_TSK_STKSZ_TOO_SMALL;
    }
    return LOS_OK;
}

UINT32 LOS_TaskCreate(UINT32 *taskID, TSK_INIT_PARAM_S *taskInitParam)
{
    int i;
    int free_slot = -1;
    UINT32 ret;
    rt_thread_t thread;
    rt_uint8_t priority;

    /* 静态初始化检查 */
    static bool thread_initialized = false;
    if (!thread_initialized) {
        init_thread_map();
        thread_initialized = true;
    }

    if (!taskID || !taskInitParam) {
        return LOS_ERRNO_TSK_ID_INVALID;
    }
    ret = OsTaskInitParamCheck(taskInitParam);
    if (ret != LOS_OK) {
        return ret;
    }
    /* 查找空闲槽位 */
    for (i = 0; i < MAX_THREAD_HANDLES; i++) {
        if (!thread_map[i].used) {
            free_slot = i;
            break;
        }
    }

    if (free_slot == -1) {
        return LOS_ERRNO_TSK_NO_MEMORY;
    }

    thread = rt_thread_create(taskInitParam->pcName,
                            (los_thread_func_t)(taskInitParam->pfnTaskEntry),
                            (void *)(uintptr_t)(taskInitParam->uwArg),
                            taskInitParam->uwStackSize,
                            priority,
                            10);  // RT_THREAD_TICK_DEFAULT 没有定义
    if (thread == RT_NULL) {
        return LOS_NOK;
    }
    rt_thread_startup(thread);

    /* 设置映射关系 */
    thread_map[free_slot].thread = thread;
    thread_map[free_slot].taskID = next_thread_handle_id;
    thread_map[free_slot].used = true;

    /* 更新下一个句柄ID，处理溢出 */
    if (next_thread_handle_id == 0xFFFFFFFF) {
        next_thread_handle_id = 0x3000;
    } else {
        next_thread_handle_id++;
    }

    *taskID = thread_map[free_slot].taskID;
    return LOS_OK;
}

UINT32 LOS_TaskDelete(UINT32 taskID)
{
    int i;
    int found_slot = -1;
    /* 查找对应的映射项 */
    for (i = 0; i < MAX_THREAD_HANDLES; i++) {
        if (thread_map[i].used && thread_map[i].taskID == taskID) {
            found_slot = i;
            break;
        }
    }
    if (found_slot == -1) {
        return LOS_ERRNO_TSK_ID_INVALID;
    }

    rt_thread_t thread = thread_map[found_slot].thread;
    if (thread->stat != RT_THREAD_CLOSE) {
        rt_err_t result = rt_thread_delete(thread);
        if (result != RT_EOK) {
            return LOS_ERRNO_TSK_ID_INVALID;
        }
    }
    /* 清空映射项 */
    thread_map[found_slot].thread = RT_NULL;
    thread_map[found_slot].taskID = 0;
    thread_map[found_slot].used = false;
    return LOS_OK;
}

VOID LOS_TaskLock(VOID)
{
    rt_enter_critical();
}

VOID LOS_TaskUnlock(VOID)
{
    rt_exit_critical();
}

VOID LOS_Msleep(UINT32 millisec)
{
    /* 调用RT-Thread的毫秒延时接口 */
    rt_thread_mdelay((rt_int32_t)millisec);
}

UINT32 LOS_TaskDelay(UINT32 tick)
{
    /* 将LiteOS的tick转换为RT-Thread的tick */
    rt_thread_delay(tick * (RT_TICK_PER_SECOND / LOSCFG_BASE_CORE_TICK_PER_SECOND));
    return LOS_OK;
}
