/*
 * Copyright (c) 2013-2019 Huawei Technologies Co., Ltd. All rights reserved.
 * Copyright (c) 2020-2021 Huawei Device Co., Ltd. All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without modification,
 * are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice, this list of
 * conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright notice, this list
 * of conditions and the following disclaimer in the documentation and/or other materials
 * provided with the distribution.
 *
 * 3. Neither the name of the copyright holder nor the names of its contributors may be used
 * to endorse or promote products derived from this software without specific prior written
 * permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF
 * ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "os_test.h"

#include "It_los_task.h"
// #include "los_swtmr.h"
// #if (LITEOS_CMSIS_TEST == 1)
// #include "cmsis_os.h"
// #endif
// #if (LOS_POSIX_TEST == 1)
// #include "posix_test.h"
// #endif
// #if (LOS_XTS_TEST == 1)
// #include "xts_test.h"
// #endif

#ifdef __cplusplus
extern "C" {
#endif

UINT32 volatile g_testCount;
UINT32 g_testTskHandle;
UINT32 g_testTaskID01;
UINT32 g_testTaskID02;
UINT32 g_testTaskID03;
UINT32 g_testTaskID04;

UINT32 g_mutexTest;

UINT32 g_hwiNum1;
UINT32 g_hwiNum2;
UINT32 g_usSemID;
UINT32 g_usSemID2;
UINT32 g_cpupTestCount;
UINT32 g_cmsisRobinCount1;
UINT32 g_cmsisCount;

UINT16 g_usSwTmrID;

UINT32 g_testQueueID01;
UINT32 g_testQueueID02;
UINT32 g_testQueueID03;

UINT16 g_index;
UINT32 g_loopCycle = 0xFFFFF;

UINT32 g_passResult = 0;
UINT32 g_failResult = 0;
UINT32 g_testTskHandle;

UINT32 g_leavingTaskNum;
UINT32 g_testTaskIdArray[LOSCFG_BASE_CORE_TSK_LIMIT] = {0};
UINT32 g_uwGetTickConsume = 0;

UINT32 g_usSemID3[LOSCFG_BASE_IPC_SEM_CONFIG + 1];

#define TST_RAMADDRSTART 0x20000000
#define TST_RAMADDREND 0x20010000

#if (LOSCFG_BASE_IPC_QUEUE_STATIC == 1)
extern LosQueueCB *g_staticQueue;
#endif

void TestSleep(UINT32 count) {
    printf("TestSleep in\n");
    // k_timeout_t timeOut = {.ticks = count};
    // k_sleep(timeOut);
    LOS_Msleep(count);
    printf("TestSleep out\n");
}

static void test_kernel_api(void *args)
{
    /* 等环境的初始化完成 */
    TestSleep(1500);
    printf("%s:%d, fun:%s, LOS_KERNEL_IPC_MUX_TEST: %d\n", __FILE__, __LINE__, __func__, LOS_KERNEL_IPC_MUX_TEST);
#if (LOS_KERNEL_CORE_TASK_TEST == 1)
    ItSuiteLosTask();
#endif

#if (LOS_KERNEL_IPC_MUX_TEST == 1)
    ItSuiteLosMux();
#endif
#if (LOS_KERNEL_IPC_SEM_TEST == 1)
    ItSuiteLosSem();
#endif

#if (LOS_KERNEL_DYNLINK_TEST == 1)
    ItSuiteLosDynlink();
#endif

#if (LOS_KERNEL_LMS_TEST == 1)
    ItSuiteLosLms();
#endif

#if (LOS_KERNEL_PM_TEST == 1)
    ItSuiteLosPm();
#endif

#if (LOS_KERNEL_LMK_TEST == 1)
    ItSuiteLosLmk();
#endif

#if (LOS_KERNEL_SIGNAL_TEST == 1)
    ItSuiteLosSignal();
#endif
// #if (LOS_KERNEL_CORE_SWTMR_TEST == 1)
//     ItSuiteLosSwtmr();
// #endif
// #if (LOS_KERNEL_HWI_TEST == 1)
//     ItSuiteLosHwi();
// #endif
// #if (LOS_KERNEL_MEM_TEST == 1)
//     ItSuiteLosMem();
// #endif
// #if (LOS_KERNEL_ATOMIC_TEST == 1)
//     ItSuiteLosAtomic();
// #endif
// #if (LOS_KERNEL_IPC_EVENT_TEST == 1)
//     ItSuiteLosEvent();
// #endif
// #if (LOS_KERNEL_IPC_QUEUE_TEST == 1)
//     ItSuiteLosQueue();
// #endif
}

void TestKernel(void)
{
    rt_thread_t tid;
    tid = rt_thread_create("test_kernel", test_kernel_api, RT_NULL, TASK_STACK_TEST, TASK_PRIO_TEST, 10);
    if (tid == RT_NULL) {
        OH_KERNEL_ERR("create fail\n");
        return;
    }
    rt_thread_startup(tid);
}

#if (CMSIS_OS_VER == 2)
void TestCmsis2(void)
{
#if (LOS_CMSIS2_CORE_TASK_TEST == 1)
    ItSuite_Cmsis_Los_Task();
#endif

#if (LOS_CMSIS2_IPC_EVENT_TEST == 1)
    ItSuite_Cmsis_Los_Event();
#endif
#if (LOS_CMSIS2_CORE_SWTMR_TEST == 1)
    ItSuite_Cmsis_Los_Swtmr();
#endif
#if (LOS_CMSIS2_IPC_SEM_TEST == 1)
    ItSuite_Cmsis_Los_Sem();
#endif
#if (LOS_CMSIS2_IPC_MUX_TEST == 1)
    ItSuite_Cmsis_Los_Mux();
#endif
#if (LOS_CMSIS2_HWI_TEST == 1)
    ItSuite_Cmsis_Los_Hwi();
#endif
#if (LOS_CMSIS2_IPC_MSG_TEST == 1)
    ItSuite_Cmsis_Los_Msg();
#endif
}
#endif

#if (LOSCFG_BASE_IPC_SEM == 1)
UINT32 TestSemDelete(UINT32 semHandle)
{
    return LOS_SemDelete(semHandle);
}
UINT32 g_usSemID;
UINT32 g_usSemID2;
UINT32 g_usSemID3[LOSCFG_BASE_IPC_SEM_LIMIT + 1];
#endif

MSH_CMD_EXPORT_ALIAS(TestKernel, TestKernel, test kernel api);
#ifdef __cplusplus
}
#endif