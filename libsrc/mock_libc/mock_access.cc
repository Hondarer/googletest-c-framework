#ifndef _WIN32

    #include <test_com.h>
    #include <mock_instance.h>
    #include <mock_unistd.h>

using namespace testing;

int delegate_real_access(const char *file, const int line, const char *func, const char *path, int amode)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return access(path, amode);
}

int mock_access(const char *file, const int line, const char *func, const char *path, int amode)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_unistd); mock_call)
    {
        mock_ret = mock_call->access(file, line, func, path, amode);
    }
    else
    {
        mock_ret = delegate_real_access(file, line, func, path, amode);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > access %s, %d", path, amode);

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
