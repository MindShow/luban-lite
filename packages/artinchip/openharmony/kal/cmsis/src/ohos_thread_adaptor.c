// 提供非los 相关thread接口  foundation/systemabilitymgr/samgr_lite/samgr/adapter/cmsis/thread_adapter.c

#include "ohos_cmsis_adpt.h"
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <limits.h>
#include <sys/stat.h>
#include <securec.h>
#include "rtthread.h"
#include "los_task.h"
#include "los_mux.h"
#include "los_queue.h"
#include "los_interrupt.h"

extern BOOL g_taskScheduled;
#define KERNEL_UNLOCKED 0
#define KERNEL_LOCKED   1
void *osThreadGetArgument(void)
{
    
    rt_thread_t thread = rt_thread_self();
    if (thread == NULL) {
        return NULL;
    }
    return (void *)(thread->parameter);
}

osStatus_t osDelay(uint32_t ticks)
{
    UINT32 ret;
    if (OS_INT_ACTIVE) {
        return osErrorISR;
    }
    if (ticks == 0) {
        return osErrorParameter;
    }
    // TODO: 暂时不考虑
    // if (osKernelGetState() != osKernelRunning) {
    //     HalDelay(ticks);
    //     return osOK;
    // }

    ret = LOS_TaskDelay(ticks);
    if (ret == LOS_OK) {
        return osOK;
    } else {
        return osError;
    }
}

osStatus_t osMutexDelete(osMutexId_t mutex_id)
{
    UINT32 ret;

    if (OS_INT_ACTIVE) {
        return osErrorISR;
    }

    if (mutex_id == NULL) {
        return osErrorParameter;
    }

    ret = LOS_MuxDelete(((LosMuxCB *)mutex_id)->muxID);
    if (ret == LOS_OK) {
        return osOK;
    } else if (ret == LOS_ERRNO_MUX_INVALID) {
        return osErrorParameter;
    } else {
        return osErrorResource;
    }
}

osStatus_t osMutexRelease(osMutexId_t mutex_id)
{
    LosMuxCB *muxCB = (LosMuxCB *)mutex_id;
    UINT32 ret;

    if (muxCB == NULL) {
        return osErrorParameter;
    }
    if (OS_INT_ACTIVE) {
        return osErrorISR;
    }

    ret = LOS_MuxPost(muxCB->muxID);
    if (ret == LOS_OK) {
        return osOK;
    } else if (ret == LOS_ERRNO_MUX_INVALID) {
        return osErrorParameter;
    } else {
        return osErrorResource;
    }
}

osStatus_t osMutexAcquire(osMutexId_t mutex_id, uint32_t timeout)
{
    LosMuxCB *muxCB = (LosMuxCB *)mutex_id;
    UINT32 ret;

    if (muxCB == NULL) {
        return osErrorParameter;
    }
    if (OS_INT_ACTIVE) {
        return osErrorISR;
    }

    ret = LOS_MuxPend(muxCB->muxID, timeout);
    if (ret == LOS_OK) {
        return osOK;
    } else if (ret == LOS_ERRNO_MUX_INVALID) {
        return osErrorParameter;
    } else if (ret == LOS_ERRNO_MUX_TIMEOUT) {
        return osErrorTimeout;
    } else {
        return osErrorResource;
    }
}

osStatus_t osMessageQueueDelete(osMessageQueueId_t mq_id)
{
    LosQueueCB *pstQueue = (LosQueueCB *)mq_id;
    UINT32 ret;

    if (pstQueue == NULL) {
        return osErrorParameter;
    }

    if (OS_INT_ACTIVE) {
        return osErrorISR;
    }
    // TODO: 没看到实现
    ret = 1;
    // ret = LOS_QueueDelete((UINT32)pstQueue->queueID);
    if (ret == LOS_OK) {
        return osOK;
    } else if (ret == LOS_ERRNO_QUEUE_NOT_FOUND || ret == LOS_ERRNO_QUEUE_NOT_CREATE) {
        return osErrorParameter;
    } else {
        return osErrorResource;
    }
}


osStatus_t osMessageQueueGet(osMessageQueueId_t mq_id, void *msg_ptr, uint8_t *msg_prio, uint32_t timeout)
{
    msg_prio = msg_prio;
    // TODO: 下面接口并未实现
    // return osMessageQueueOp(mq_id, (VOID *)msg_ptr, (UINT32)timeout, OS_QUEUE_READ);
    return osOK;
}



osStatus_t osMessageQueuePut (osMessageQueueId_t mq_id, const void *msg_ptr, uint8_t msg_prio, uint32_t timeout)
{
    // TODO: 下面接口并未实现
    return osOK;
}

osMutexId_t osMutexNew (const osMutexAttr_t *attr)
{
    // TODO: 下面接口并未实现
    return osOK;
}

osMessageQueueId_t osMessageQueueNew (uint32_t msg_count, uint32_t msg_size, const osMessageQueueAttr_t *attr)
 {
    // TODO: 下面接口并未实现
    return osOK;
}


static unsigned int vfs_strnlen(const char *str, size_t maxlen)
{
    const char *p = NULL;

    for (p = str; ((maxlen-- != 0) && (*p != '\0')); ++p) {}

    return p - str;
}

char *realpath(const char *__restrict path, char *__restrict resolved_path)
{
    int namelen;
    int res;
    struct stat st;

    if (!*path) {
        errno = ENOENT;
        return NULL;
    }

    namelen = vfs_strnlen(path, PATH_MAX);
    if (!namelen) {
        errno = EINVAL;
        return NULL;
    } else if (namelen >= PATH_MAX) {
        errno = ENAMETOOLONG;
        return NULL;
    }

    // LiteOS-M file system uses abs path, so we just stat path and strcpy it.
    if (stat(path, &st) < 0) {
        errno = ENOENT;
        return NULL;
    }

    res = strcpy_s(resolved_path, PATH_MAX, path);
    if (res != 0) {
        errno = EINVAL;
        return NULL;
    } else {
        return resolved_path;
    }
}

typedef enum {
    ATTR_CAPACITY = 0,
    ATTR_MSGSIZE = 1,
    ATTR_COUNT = 2,
    ATTR_SPACE = 3
} QueueAttribute;
STATIC UINT16 osMessageQueueGetAttr(osMessageQueueId_t mq_id, QueueAttribute attr)
{
    LosQueueCB *queueCB = (LosQueueCB *)mq_id;
    UINT16 attrVal = 0;

    if (queueCB == NULL) {
        return 0;
    }

    if (queueCB->queueState == OS_QUEUE_UNUSED) {
        return 0;
    }

    switch (attr) {
        case ATTR_CAPACITY:
            attrVal = queueCB->queueLen;
            break;
        case ATTR_MSGSIZE:
            attrVal = queueCB->queueSize - sizeof(UINT32);
            break;
        case ATTR_COUNT:
            attrVal = queueCB->readWriteableCnt[OS_QUEUE_READ];
            break;
        case ATTR_SPACE:
            attrVal = queueCB->readWriteableCnt[OS_QUEUE_WRITE];
            break;
        default:
            break;
    }

    return attrVal;
}
uint32_t osMessageQueueGetCount(osMessageQueueId_t mq_id)
{
    return (uint32_t)osMessageQueueGetAttr(mq_id, ATTR_COUNT);
}

int32_t osKernelLock(void)
{
    int32_t lock = 0; // TODO: 没有实现

    // if (OS_INT_ACTIVE) {
    //     return (int32_t)osErrorISR;
    // }

    // if (!g_taskScheduled) {
    //     return (int32_t)osError;
    // }

    // if (g_losTaskLock > 0) {
    //     lock = KERNEL_LOCKED;
    // } else {
    //     // LOS_TaskLock(); 
    //     lock = KERNEL_UNLOCKED;
    // }

    return lock;
}

uint32_t osKernelGetTickCount(void)
{
    // uint64_t ticks = LOS_TickCountGet(); // TODO: 没有实现
    // return (uint32_t)ticks;
    return 0;
}


int32_t osKernelUnlock(void)
{
    int32_t lock = 0; // TODO: 没有实现

    // if (OS_INT_ACTIVE) {
    //     return (int32_t)osErrorISR;
    // }

    // if (!g_taskScheduled) {
    //     return (int32_t)osError;
    // }

    // if (g_losTaskLock > 0) {
    //     LOS_TaskUnlock();
    //     if (g_losTaskLock != 0) {
    //         return (int32_t)osError;
    //     }
    //     lock = KERNEL_LOCKED;
    // } else {
    //     lock = KERNEL_UNLOCKED;
    // }

    return lock;
}


osThreadId_t osThreadNew(osThreadFunc_t func, void *argument, const osThreadAttr_t *attr)
{
    // UINT32 tid;
    // UINT32 ret;
    // osThreadAttr_t attrTemp = {0};
    // TSK_INIT_PARAM_S stTskInitParam = {0};
    // UINT16 priority;

    // if (OS_INT_ACTIVE || (func == NULL)) {
    //     return (osThreadId_t)NULL;
    // }

    // if (attr == NULL) {
    //     attrTemp.priority = osPriorityNormal,
    //     attr = &attrTemp;
    // }

    // priority = LOS_PRIORITY(attr->priority);
    // if (!ISVALID_LOS_PRIORITY(priority)) {
    //     /* unsupported priority */
    //     return (osThreadId_t)NULL;
    // }
    // stTskInitParam.pfnTaskEntry = (TSK_ENTRY_FUNC)func;
    // stTskInitParam.uwArg = (UINT32)argument;
    // if ((attr->stack_mem != NULL) && (attr->stack_size != 0)) {
    //     stTskInitParam.stackAddr = (UINTPTR)attr->stack_mem;
    //     stTskInitParam.uwStackSize = attr->stack_size;
    // } else if (attr->stack_size != 0) {
    //     stTskInitParam.uwStackSize = attr->stack_size;
    // } else {
    //     stTskInitParam.uwStackSize = LOSCFG_BASE_CORE_TSK_DEFAULT_STACK_SIZE;
    // }
    // if (attr->name != NULL) {
    //     stTskInitParam.pcName = (char *)attr->name;
    // } else {
    //     stTskInitParam.pcName = "CmsisTask";
    // }
    // if (attr->attr_bits == osThreadJoinable) {
    //     stTskInitParam.uwResved = LOS_TASK_ATTR_JOINABLE;
    // }
    // stTskInitParam.usTaskPrio = priority;
    // ret = LOS_TaskCreate(&tid, &stTskInitParam);
    // if (ret != LOS_OK) {
    //     return (osThreadId_t)NULL;
    // }

    // return (osThreadId_t)OS_TCB_FROM_TID(tid);
    return 0; // TODO: 没有实现
}

uint32_t osThreadGetCount(void)
{
    // uint32_t count = 0;

    // if (OS_INT_ACTIVE) {
    //     return 0U;
    // }

    // for (uint32_t index = 0; index <= LOSCFG_BASE_CORE_TSK_LIMIT; index++) {
    //     if (!((g_taskCBArray + index)->taskStatus & OS_TASK_STATUS_UNUSED)) {
    //         count++;
    //     }
    // }

    // return count;

    return 0; // TODO: 没有实现
}


uint32_t osKernelGetTickFreq(void)
{
    // TODO: 没有实现
    // return (uint32_t)LOSCFG_BASE_CORE_TICK_PER_SECOND;
    return (uint32_t)100;
}

osThreadId_t osThreadGetId(void)
{
    return 0; // TODO: 没有实现
    // return (osThreadId_t)(g_losTask.runTask);
}

// 为了临时规避其使用，当前c++ 不能依赖该机制
void* __dso_handle = 0;
