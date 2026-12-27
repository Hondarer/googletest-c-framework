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

    if (getTraceLevel() > TRACE_NONE && str != nullptr)
    {
        size_t len = strlen(str);

        // 記録の末尾で改行するため、文字列の末尾の改行は出力しない。
        if (len > 0 && str[len - 1] == '\n')
        {
            --len;
        }

        printf("  > printf %.*s", (int)len, str);

        if (getTraceLevel() >= TRACE_DETAIL)
        {
            printf(" from %s:%d -> %d\n", file, line, mock_ret);
        }
        else
        {
            printf("\n");
        }
    }

    free(str);

    return mock_ret;
}
