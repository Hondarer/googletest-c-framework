#ifndef _WIN32

    #include <test_com.h>
    #include <mock_instance.h>
    #include <mock_unistd.h>

using namespace testing;

pid_t delegate_real_fork(const char *file, const int line, const char *func)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return fork();
}

pid_t mock_fork(const char *file, const int line, const char *func)
{
    pid_t mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_unistd); mock_call)
    {
        mock_ret = mock_call->fork(file, line, func);
    }
    else
    {
        mock_ret = delegate_real_fork(file, line, func);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > fork");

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
