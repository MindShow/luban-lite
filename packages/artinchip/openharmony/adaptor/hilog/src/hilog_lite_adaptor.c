#include <rtdbg.h>
#include <rtthread.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include "ohos_types.h"
#include "hilog_lite_adaptor.h"

static char* append_str(char *p, const char *s, const char *end)
{
    while (*s && p < end - 1)
    {
        *p++ = *s++;
    }
    return p;
}

static char* format_uint(char *p, const char *end, uint32_t val, int base, const char *digits, boolean prefix_hex)
{
    // 添加 0x 前缀
    if (prefix_hex && base == 16 && p + 2 <= end)
    {
        *p++ = '0';
        *p++ = 'x';
    }

    // 处理 0 特殊情况
    if (val == 0)
    {
        if (p < end)
        {
            *p++ = '0';
        }
        return p;
    }

    // 转换为字符（逆序）
    char tmp[12];  // 最多 32 位：10 进制 10 位，16 进制 8 位
    int i = 0;
    do
    {
        tmp[i++] = digits[val % base];
        val /= base;
    } while (val && i < 11);

    // 逆序写入输出缓冲区
    while (i > 0 && p < end)
    {
        *p++ = tmp[--i];
    }

    return p;
}

static char* format_int(char *p, const char *end, int val)
{
    if (val == 0)
    {
        if (p < end)
        {
            *p++ = '0';
        }
        return p;
    }

    boolean negative = (val < 0);
    if (negative)
    {
        if (p < end)
        {
            *p++ = '-';
        }
        else
        {
            return p;
        }
    }

    // 转为正数处理
    uint32_t uval = negative ? -(uint32_t)val : val;

    char tmp[12];
    int i = 0;
    do
    {
        tmp[i++] = '0' + (uval % 10);
        uval /= 10;
    } while (uval && i < 11);

    while (i > 0 && p < end)
    {
        *p++ = tmp[--i];
    }

    return p;
}

boolean hilog2RTtogHandler(const HiLogContent *content, uint32 len) {
    if (!content || !content->commonContent.fmt)
    {
        return false;
    }
    char buf[128];              // 输出缓冲区
    char *p = buf;              // 当前写入位置
    const char *f = content->commonContent.fmt;  // 格式串指针
    const char *end = buf + sizeof(buf) - 1;     // 缓冲区末尾（留 \0）
    uint8_t arg_count = content->commonContent.valueNumber;
    int arg_index = 0;

    // 限制参数数量
    if (arg_count > 6)  // 假设 LOG_MULTI_PARA_MAX = 6
    {
        arg_count = 6;
    }

    // 解析格式字符串
    while (*f && p < end)
    {
        if (*f == '%' && *(f + 1))
        {
            f++; // 跳过 %
            char spec = *f++;

            // 忽略长度修饰符（如 l, h）
            if (spec == 'l' || spec == 'h')
            {
                spec = *f++;
            }

            // 参数不足时输出 ???
            if (arg_index >= arg_count)
            {
                p = append_str(p, "???", end);
                continue;
            }

            uint32_t val = content->values[arg_index++];

            switch (spec)
            {
            case 'd':
            case 'i':
                p = format_int(p, end, (int)val);
                break;

            case 'u':
                p = format_uint(p, end, val, 10, "0123456789", false);
                break;

            case 'x':
            case 'X':
            case 'p':
                p = format_uint(p, end, val, 16, "0123456789abcdef", spec == 'p');
                break;

            case 'o':
                p = format_uint(p, end, val, 8, "01234567", false);
                break;

            case 'c':
                if (p < end)
                {
                    *p++ = (char)val;
                }
                break;

            case 's':
            {
                const char *str = (const char *)val;
                // 简单指针合法性检查（根据你的 MCU 地址空间调整）
                if (str &&
                    (uint32_t)str >= 0x20000000 &&
                    (uint32_t)str < 0x40000000)
                {
                    p = append_str(p, str, end);
                }
                else
                {
                    p = append_str(p, "<str>", end);
                }
                break;
            }

            default:
                // 未知格式符，原样输出
                if (p < end)
                {
                    *p++ = '%';
                }
                if (p < end)
                {
                    *p++ = spec;
                }
                break;
            }
        }
        else
        {
            // 普通字符
            if (p < end)
            {
                *p++ = *f;
            }
            f++;
        }
    }
    // 确保 null 结尾
    *p = '\0';

    // 使用 rtdbg.h 的 LOG_X 输出，自动适配 ulog 或 rt_kprintf
    switch (content->commonContent.level)
    {
    case 0: // DEBUG
        LOG_D("%s", buf);
        break;
    case 1: // INFO
        LOG_I("%s", buf);
        break;
    case 2: // WARN
        LOG_W("%s", buf);
        break;
    case 3: // ERROR
        LOG_E("%s", buf);
        break;
    default:
        LOG_I("%s", buf);
        break;
    }

    return true;
}

void BindHilog2RtLog () {
    HiLogRegisterProc(hilog2RTtogHandler);
}

void UnBindHilog2RtLog() {
    HiLogUnRegisterProc(hilog2RTtogHandler);
}