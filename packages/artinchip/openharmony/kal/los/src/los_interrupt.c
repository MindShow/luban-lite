#include "los_interrupt.h"

UINT32 ArchIsIntActive(VOID)
{
    // TODO: –Ë“™  ≈‰
    return 0;
}

UINT32 ArchIntLock(VOID)
{
    rt_base_t level = rt_hw_interrupt_disable();
    return (UINT32)level;
}

UINT32 ArchIntUnLock(VOID)
{
    rt_hw_interrupt_enable(0);
    return LOS_OK;
}

VOID ArchIntRestore(UINT32 intSave)
{
    rt_hw_interrupt_enable((rt_base_t)intSave);
}
