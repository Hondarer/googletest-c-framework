#ifndef _WIN32

    #include <test_com.h>
    #include <mock_instance.h>
    #include <mock_unistd.h>

using namespace testing;

char *delegate_real_getcwd(const char *file, const int line, const char *func, char *buf, size_t size)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return getcwd(buf, size);
}

char *mock_getcwd(const char *file, const int line, const char *func, char *buf, size_t size)
{
    char *mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_unistd); mock_call)
    {
        mock_ret = mock_call->getcwd(file, line, func, buf, size);
    }
    else
    {
        mock_ret = delegate_real_getcwd(file, line, func, buf, size);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > getcwd");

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
