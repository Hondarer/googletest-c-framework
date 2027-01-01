#include <test_com.h>
#include <mock_instance.h>
#include <mock_stdlib.h>

#ifndef _WIN32

using namespace testing;

int delegate_real_unsetenv(const char *file, const int line, const char *func, const char *name)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return unsetenv(name);
}

int mock_unsetenv(const char *file, const int line, const char *func, const char *name)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_stdlib); mock_call)
    {
        mock_ret = mock_call->unsetenv(file, line, func, name);
    }
    else
    {
        mock_ret = delegate_real_unsetenv(file, line, func, name);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > unsetenv %s", name != nullptr ? name : "(null)");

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

#endif // _WIN32
