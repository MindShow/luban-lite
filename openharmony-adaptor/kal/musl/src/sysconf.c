#include <errno.h>

#define _SC_PAGE_SIZE	30

long sysconf(int name)
{
    /* 只实现 _SC_PAGESIZE 相关 */
    switch (name) {
        case _SC_PAGE_SIZE:
            /* 最简单的实现：返回固定值4KB */
            return 4096;  /* 大多数现代系统的页大小 */
            
        default:
            /* 其他参数不支持 */
            errno = EINVAL;      /* Invalid argument */
            return -1;
    }
}