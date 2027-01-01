#ifndef _WIN32

    #include <test_com.h>
    #include <mock_instance.h>
    #include <mock_unistd.h>

using namespace testing;

int delegate_real_fsync(const char *file, const int line, const char *func, int fd)
{
    (void)file;
    (void)line;
    (void)func;

    return fsync(fd);
}

int mock_fsync(const char *file, const int line, const char *func, int fd)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_unistd); mock_call)
    {
        mock_ret = mock_call->fsync(file, line, func, fd);
    }
    else
    {
        mock_ret = delegate_real_fsync(file, line, func, fd);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > fsync");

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
