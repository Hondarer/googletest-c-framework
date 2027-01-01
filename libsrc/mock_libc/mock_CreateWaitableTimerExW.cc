#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

HANDLE delegate_real_CreateWaitableTimerExW(const char *file, const int line, const char *func,
                                            LPSECURITY_ATTRIBUTES attributes, LPCWSTR name, DWORD flags,
                                            DWORD desired_access)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return CreateWaitableTimerExW(attributes, name, flags, desired_access);
}

HANDLE mock_CreateWaitableTimerExW(const char *file, const int line, const char *func, LPSECURITY_ATTRIBUTES attributes,
                                   LPCWSTR name, DWORD flags, DWORD desired_access)
{
    HANDLE mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->CreateWaitableTimerExW(file, line, func, attributes, name, flags, desired_access);
    }
    else
    {
        mock_ret = delegate_real_CreateWaitableTimerExW(file, line, func, attributes, name, flags, desired_access);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > CreateWaitableTimerExW 0x%p, 0x%p, 0x%08lx, 0x%08lx", (void *)attributes, (const void *)name, flags,
               desired_access);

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
