#include <test_com.h>
#include <mock_instance.h>
#include <mock_stdio.h>

using namespace testing;

int delegate_fake_remove(const char *file, const int line, const char *func, const char *path)
{
    (void)file;
    (void)line;
    (void)func;
    (void)path;

    return 0;
}

int delegate_real_remove(const char *file, const int line, const char *func, const char *path)
{
    (void)file;
    (void)line;
    (void)func;

    return ::remove(path);
}

int mock_remove(const char *file, const int line, const char *func, const char *path)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_stdio); mock_call)
    {
        mock_ret = mock_call->remove(file, line, func, path);
    }
    else
    {
        mock_ret = delegate_real_remove(file, line, func, path);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > remove %s", path);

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
