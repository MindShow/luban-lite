#include "los_tick.h"

UINT64 LOS_TickCountGet(VOID)
{
    return (UINT64)rt_tick_get();
}
