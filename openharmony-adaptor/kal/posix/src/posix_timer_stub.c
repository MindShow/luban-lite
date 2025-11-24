// posix_timer_stub.c
// 针对 RT-Thread / LiteOS-M 裁剪版 sigevent 的适配方案
// todo 待实际验证或更新
#include <time.h>
#include <errno.h>
#include <rtthread.h>
#include <string.h>
#include <signal.h>

// 从 kal.h 引入（保持一致）
typedef void (*KalTimerProc)(union sigval);
typedef void *KalTimerId;

typedef enum {
    KAL_TIMER_ONCE = 0,
    KAL_TIMER_PERIODIC = 1
} KalTimerType;

// -------------------------------
// 模拟 KAL 层内部的 KalTimer 结构（你实际项目中应从内部头文件引入）
// -------------------------------
typedef struct {
    timer_t timerPtr;
    KalTimerType type;
    unsigned int millisec;
    KalTimerProc func;      // 用户回调
    union sigval arg;       // 用户参数
    int isRunning;
} KalTimerInternal;

// -------------------------------
// POSIX timer 控制块
// -------------------------------
typedef struct {
    rt_timer_t rt_timer;
    KalTimerInternal *kal_timer;  // 指向 KAL 层的定时器结构
    int is_running;
} posix_timer_t;

#define MAX_POSIX_TIMERS 8
static posix_timer_t g_posix_timers[MAX_POSIX_TIMERS];

// -------------------------------
// 工具函数
// -------------------------------

static posix_timer_t* alloc_posix_timer(void)
{
    for (int i = 0; i < MAX_POSIX_TIMERS; i++) {
        if (g_posix_timers[i].rt_timer == RT_NULL) {
            return &g_posix_timers[i];
        }
    }
    return RT_NULL;
}

static posix_timer_t* find_posix_timer(timer_t timerid)
{
    for (int i = 0; i < MAX_POSIX_TIMERS; i++) {
        if ((timer_t)&g_posix_timers[i] == timerid) {
            return &g_posix_timers[i];
        }
    }
    return RT_NULL;
}

static rt_uint32_t itimerspec_to_msec(const struct itimerspec *ts)
{
    if (ts == RT_NULL) return 0;
    return ts->it_value.tv_sec * 1000 + ts->it_value.tv_nsec / 1000000;
}

static int is_itimerspec_periodic(const struct itimerspec *ts)
{
    return (ts->it_interval.tv_sec > 0 || ts->it_interval.tv_nsec > 0);
}

// RT-Thread 定时器回调
static void rt_timer_callback(void *parameter)
{
    posix_timer_t *pt = (posix_timer_t *)parameter;
    KalTimerInternal *kal_timer = pt->kal_timer;

    if (kal_timer && kal_timer->func) {
        kal_timer->func(kal_timer->arg);  // 直接调用用户回调
    }
}

// -------------------------------
// POSIX timer_create
// -------------------------------
int timer_create(clockid_t clockid, struct sigevent *evp, timer_t *timerid)
{
    if (evp == NULL || 
        evp->sigev_notify != SIGEV_THREAD || 
        evp->sigev_value.sival_ptr == NULL || 
        timerid == NULL) {
        errno = EINVAL;
        return -1;
    }

    posix_timer_t *pt = alloc_posix_timer();
    if (pt == RT_NULL) {
        errno = ENOMEM;
        return -1;
    }

    pt->rt_timer = rt_timer_create(
        "kal_timer",
        rt_timer_callback,
        pt,
        1,
        RT_TIMER_FLAG_DEACTIVATED | RT_TIMER_FLAG_SOFT_TIMER
    );

    if (pt->rt_timer == RT_NULL) {
        errno = ENOMEM;
        return -1;
    }

    // ✅ 关键：从 sival_ptr 拿到 KalTimerInternal 指针
    pt->kal_timer = (KalTimerInternal *)evp->sigev_value.sival_ptr;
    pt->is_running = 0;

    *timerid = (timer_t)pt;
    return 0;
}

// -------------------------------
// POSIX timer_settime
// -------------------------------
int timer_settime(timer_t timerid, int flags, const struct itimerspec *new_value, struct itimerspec *old_value)
{
    posix_timer_t *pt = find_posix_timer(timerid);
    if (pt == RT_NULL || new_value == NULL) {
        errno = EINVAL;
        return -1;
    }

    if (pt->is_running) {
        rt_timer_stop(pt->rt_timer);
        pt->is_running = 0;
    }

    rt_uint32_t timeout_ms = itimerspec_to_msec(new_value);
    if (timeout_ms == 0) {
        return 0;
    }

    rt_uint32_t timeout_ticks = rt_tick_from_millisecond(timeout_ms);
    rt_timer_control(pt->rt_timer, RT_TIMER_CTRL_SET_TIME, &timeout_ticks);

    int cmd = is_itimerspec_periodic(new_value) ?
              RT_TIMER_CTRL_SET_PERIODIC : RT_TIMER_CTRL_SET_ONESHOT;
    rt_timer_control(pt->rt_timer, cmd, RT_NULL);

    if (rt_timer_start(pt->rt_timer) != RT_EOK) {
        errno = EFAULT;
        return -1;
    }

    pt->is_running = 1;
    if (pt->kal_timer) {
        pt->kal_timer->isRunning = 1;
    }

    return 0;
}

// -------------------------------
// POSIX timer_delete
// -------------------------------
int timer_delete(timer_t timerid)
{
    posix_timer_t *pt = find_posix_timer(timerid);
    if (pt == RT_NULL || pt->rt_timer == RT_NULL) {
        errno = EINVAL;
        return -1;
    }

    rt_timer_stop(pt->rt_timer);
    rt_timer_delete(pt->rt_timer);

    if (pt->kal_timer) {
        pt->kal_timer->isRunning = 0;
        pt->kal_timer->timerPtr = 0; 
    }

    memset(pt, 0, sizeof(*pt));
    return 0;
}

// 可选
int timer_gettime(timer_t timerid, struct itimerspec *curr_value) {
    errno = ENOSYS;
    return -1;
}

int timer_getoverrun(timer_t timer) {
    return 0;
}