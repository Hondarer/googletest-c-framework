#include <test_com.h>
#include <mock_instance.h>
#include <mock_stdio.h>

#include <stdarg.h>
#include <string.h>

using namespace testing;

/* 可変長引数は展開済みの文字列として Mock クラスへ渡す。
 * see: .claude/skills/create-testfw-mock/SKILL.md の「printf 系モック」 */
int delegate_real_snprintf(const char *file, const int line, const char *func, char *s, const size_t n, const char *str)
{
    (void)file;
    (void)line;
    (void)func;

    return snprintf(s, n, "%s", str);
}

int mock_snprintf(const char *file, const int line, const char *func, char *s, const size_t n,
                  TESTFW_PRINTF_FORMAT_STRING const char *format, ...)
{
    va_list args;
    char *str;
    int mock_ret;

    va_start(args, format);
    str = allocvprintf(format, args);
    va_end(args);

    if (str == nullptr)
    {
        mock_ret = -1;
    }
    else if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_stdio); mock_call)
    {
        mock_ret = mock_call->snprintf(file, line, func, s, n, str);
    }
    else
    {
        mock_ret = delegate_real_snprintf(file, line, func, s, n, str);
    }

    if (getTraceLevel() > TRACE_NONE && str != nullptr)
    {
        printf("  > snprintf 0x%p, %zu, %s", (void *)s, n, str);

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
