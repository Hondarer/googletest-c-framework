#include <test_com.h>
#include <mock_instance.h>
#include <mock_stdlib.h>

#ifndef _WIN32

using namespace testing;

char *delegate_real_realpath(const char *file, const int line, const char *func, const char *path, char *resolved)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return realpath(path, resolved);
}

char *mock_realpath(const char *file, const int line, const char *func, const char *path, char *resolved)
{
    char *mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_stdlib); mock_call)
    {
        mock_ret = mock_call->realpath(file, line, func, path, resolved);
    }
    else
    {
        mock_ret = delegate_real_realpath(file, line, func, path, resolved);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > realpath");

        if (getTraceLevel() >= TRACE_DETAIL)
        {
            printf(" from %s:%d\n", file, line);
        }
        else
        {
            printf("\n");
        }
    }

    return mock_ret;
}

#endif // _WIN32
