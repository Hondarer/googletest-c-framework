#ifdef _WIN32

    #include <mock_wtsapi32.h>
    #include <mock_instance.h>
    #include <test_com.h>

    #pragma comment(lib, "Wtsapi32.lib")

using namespace testing;

BOOL delegate_real_WTSEnumerateSessionsW(const char *file, const int line, const char *func, HANDLE server,
                                         DWORD reserved, DWORD version, PWTS_SESSION_INFOW *session_info, DWORD *count)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return WTSEnumerateSessionsW(server, reserved, version, session_info, count);
}

BOOL mock_WTSEnumerateSessionsW(const char *file, const int line, const char *func, HANDLE server, DWORD reserved,
                                DWORD version, PWTS_SESSION_INFOW *session_info, DWORD *count)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_wtsapi32); mock_call)
    {
        mock_ret =
            mock_call->WTSEnumerateSessionsW(file, line, func, server, reserved, version, session_info, count);
    }
    else
    {
        mock_ret =
            delegate_real_WTSEnumerateSessionsW(file, line, func, server, reserved, version, session_info, count);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > WTSEnumerateSessionsW 0x%p, %lu, %lu", (void *)server, reserved, version);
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
