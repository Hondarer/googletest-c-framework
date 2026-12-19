#ifdef _WIN32

    #include <mock_wtsapi32.h>
    #include <mock_instance.h>
    #include <test_com.h>

    #pragma comment(lib, "Wtsapi32.lib")

using namespace testing;

BOOL delegate_real_WTSQuerySessionInformationW(const char *file, const int line, const char *func, HANDLE server,
                                               DWORD session_id, WTS_INFO_CLASS info_class, LPWSTR *buffer,
                                               DWORD *bytes_returned)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return WTSQuerySessionInformationW(server, session_id, info_class, buffer, bytes_returned);
}

BOOL mock_WTSQuerySessionInformationW(const char *file, const int line, const char *func, HANDLE server,
                                      DWORD session_id, WTS_INFO_CLASS info_class, LPWSTR *buffer,
                                      DWORD *bytes_returned)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_wtsapi32); mock_call)
    {
        mock_ret = mock_call->WTSQuerySessionInformationW(file, line, func, server, session_id, info_class, buffer,
                                                               bytes_returned);
    }
    else
    {
        mock_ret = delegate_real_WTSQuerySessionInformationW(file, line, func, server, session_id, info_class, buffer,
                                                             bytes_returned);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > WTSQuerySessionInformationW 0x%p, %lu, %d", (void *)server, session_id, (int)info_class);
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
