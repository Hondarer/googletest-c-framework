#include <test_com.h>
#include <mock_instance.h>
#include <sys/mock_stat.h>

#ifndef _WIN32

using namespace testing;

int delegate_real_futimens(const char *file, const int line, const char *func, int fd, const struct timespec *times)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return futimens(fd, times);
}

int mock_futimens(const char *file, const int line, const char *func, int fd, const struct timespec *times)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_sys_stat); mock_call)
    {
        mock_ret = mock_call->futimens(file, line, func, fd, times);
    }
    else
    {
        mock_ret = delegate_real_futimens(file, line, func, fd, times);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > futimens %d", fd);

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
