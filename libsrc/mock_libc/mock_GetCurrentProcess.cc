#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

HANDLE delegate_real_GetCurrentProcess(const char *file, const int line, const char *func)
{
    (void)file;
    (void)line;
    (void)func;

    return GetCurrentProcess();
}

HANDLE mock_GetCurrentProcess(const char *file, const int line, const char *func)
{
    HANDLE mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->GetCurrentProcess(file, line, func);
    }
    else
    {
        mock_ret = delegate_real_GetCurrentProcess(file, line, func);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > GetCurrentProcess");

        if (getTraceLevel() >= TRACE_DETAIL)
        {
            printf(" from %s:%d -> 0x%p\n", file, line, (void *)mock_ret);
        }
        else
        {
            printf("\n");
        }
    }

    return mock_ret;
}

#endif // _WIN32
