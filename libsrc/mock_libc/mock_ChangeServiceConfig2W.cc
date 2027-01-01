#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

    #pragma comment(lib, "Advapi32.lib")

using namespace testing;

BOOL delegate_real_ChangeServiceConfig2W(const char *file, const int line, const char *func, SC_HANDLE service,
                                         DWORD info_level, LPVOID info)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return ChangeServiceConfig2W(service, info_level, info);
}

BOOL mock_ChangeServiceConfig2W(const char *file, const int line, const char *func, SC_HANDLE service, DWORD info_level,
                                LPVOID info)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->ChangeServiceConfig2W(file, line, func, service, info_level, info);
    }
    else
    {
        mock_ret = delegate_real_ChangeServiceConfig2W(file, line, func, service, info_level, info);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > ChangeServiceConfig2W %p, %lu", (void *)service, (unsigned long)info_level);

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
