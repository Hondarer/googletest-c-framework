#include <test_com.h>
#include <mock_instance.h>
#include <mock_stdio.h>

#include <stdarg.h>

using namespace testing;

int delegate_real_printf(const char *file, const int line, const char *func, const char *str)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return printf("%s", str);
}

int mock_printf(const char *file, const int line, const char *func, TESTFW_PRINTF_FORMAT_STRING const char *fmt, ...)
{
    va_list args;
    char *str;
    int mock_ret;

    // 可変引数リストを初期化
    va_start(args, fmt);

    str = allocvprintf(fmt, args);
    va_end(args);

    if (str == nullptr)
    {
        mock_ret = -1;
    }
    else if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_stdio); mock_call)
    {
        mock_ret = mock_call->printf(file, line, func, str);
    }
    else
    {
        mock_ret = delegate_real_printf(file, line, func, str);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        size_t len = strlen(str);
        char *trimmed_str = (char *)malloc(len + 1);
        memcpy(trimmed_str, str, len + 1);
        if (trimmed_str != nullptr)
        {
            if (len > 0 && trimmed_str[len - 1] == '\n')
            {
                trimmed_str[len - 1] = '\0';
            }
            printf("  > printf %s", trimmed_str);
            free(trimmed_str);
            if (getTraceLevel() >= TRACE_DETAIL)
            {
                printf(" from %s:%d -> %d\n", file, line, mock_ret);
            }
            else
            {
                printf("\n");
            }
        }
    }

    free(str);

    return mock_ret;
}
