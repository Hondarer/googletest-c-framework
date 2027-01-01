#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

    #pragma comment(lib, "Advapi32.lib")

using namespace testing;

BOOL delegate_real_StartServiceCtrlDispatcherW(const char *file, const int line, const char *func,
                                               const SERVICE_TABLE_ENTRYW *service_start_table)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return StartServiceCtrlDispatcherW(service_start_table);
}

BOOL mock_StartServiceCtrlDispatcherW(const char *file, const int line, const char *func,
                                      const SERVICE_TABLE_ENTRYW *service_start_table)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->StartServiceCtrlDispatcherW(file, line, func, service_start_table);
    }
    else
    {
        mock_ret = delegate_real_StartServiceCtrlDispatcherW(file, line, func, service_start_table);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > StartServiceCtrlDispatcherW %p", (const void *)service_start_table);

        if (getTraceLevel() >= TRACE_DETAIL)
        {
            printf(" from %s:%d -> %d\n", file, line, (int)mock_ret);
        }
        else
        {
            printf("\n");
        }
    }

    return mock_ret;
}

#endif // _WIN32
