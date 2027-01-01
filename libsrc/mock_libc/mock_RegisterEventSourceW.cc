#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

HANDLE delegate_real_RegisterEventSourceW(const char *file, const int line, const char *func, LPCWSTR unc_server_name,
                                          LPCWSTR source_name)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return RegisterEventSourceW(unc_server_name, source_name);
}

HANDLE mock_RegisterEventSourceW(const char *file, const int line, const char *func, LPCWSTR unc_server_name,
                                 LPCWSTR source_name)
{
    HANDLE mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->RegisterEventSourceW(file, line, func, unc_server_name, source_name);
    }
    else
    {
        mock_ret = delegate_real_RegisterEventSourceW(file, line, func, unc_server_name, source_name);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > RegisterEventSourceW %ls", source_name);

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
