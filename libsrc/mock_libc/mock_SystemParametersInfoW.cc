#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

    #pragma comment(lib, "User32.lib")

using namespace testing;

BOOL delegate_real_SystemParametersInfoW(const char *file, const int line, const char *func, UINT action, UINT param,
                                         PVOID pv_param, UINT win_ini)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return SystemParametersInfoW(action, param, pv_param, win_ini);
}

BOOL mock_SystemParametersInfoW(const char *file, const int line, const char *func, UINT action, UINT param,
                                PVOID pv_param, UINT win_ini)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->SystemParametersInfoW(file, line, func, action, param, pv_param, win_ini);
    }
    else
    {
        mock_ret = delegate_real_SystemParametersInfoW(file, line, func, action, param, pv_param, win_ini);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > SystemParametersInfoW %u, %u, 0x%p, %u", action, param, (void *)pv_param, win_ini);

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
