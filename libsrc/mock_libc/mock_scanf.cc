#include <test_com.h>
#include <mock_instance.h>
#include <mock_stdio.h>

#include <stdarg.h>

using namespace testing;

int delegate_real_scanf(const char *file, const int line, const char *func, const char *format, va_list arg_ptr)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return vscanf(format, arg_ptr);
}

int mock_scanf(const char *file, const int line, const char *func, TESTFW_SCANF_FORMAT_STRING const char *fmt, ...)
{
    va_list args;
    int mock_ret;

    // 可変引数リストを初期化
    va_start(args, fmt);

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_stdio); mock_call)
    {
        mock_ret = mock_call->scanf(file, line, func, fmt, args);
    }
    else
    {
        mock_ret = delegate_real_scanf(file, line, func, fmt, args);
    }

    va_end(args);

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > scanf %s", fmt);

        if (getTraceLevel() >= TRACE_DETAIL)
        {
            printf(" from %s:%d -> %d\n", file, line, mock_ret);
        }
        else
        {
            printf("\n");
        }
    }

    return mock_ret;
}
