#ifndef _WIN32

    #include <test_com.h>
    #include <mock_instance.h>
    #include <sys/mock_wait.h>

using namespace testing;

pid_t delegate_real_waitpid(const char *file, const int line, const char *func, pid_t pid, int *stat_loc, int options)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return waitpid(pid, stat_loc, options);
}

pid_t mock_waitpid(const char *file, const int line, const char *func, pid_t pid, int *stat_loc, int options)
{
    pid_t mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_sys_wait); mock_call)
    {
        mock_ret = mock_call->waitpid(file, line, func, pid, stat_loc, options);
    }
    else
    {
        mock_ret = delegate_real_waitpid(file, line, func, pid, stat_loc, options);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        if (stat_loc == nullptr)
        {
            printf("  > waitpid %d, NULL, %d", pid, options);
        }
        else
        {
            printf("  > waitpid %d, %d, %d", pid, *stat_loc, options);
        }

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
