#ifdef _WIN32

    #include <mock_wtsapi32.h>
    #include <mock_instance.h>
    #include <test_com.h>

    #pragma comment(lib, "Wtsapi32.lib")

using namespace testing;

BOOL delegate_real_WTSQueryUserToken(const char *file, const int line, const char *func, ULONG session_id,
                                     PHANDLE token)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return WTSQueryUserToken(session_id, token);
}

BOOL mock_WTSQueryUserToken(const char *file, const int line, const char *func, ULONG session_id, PHANDLE token)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_wtsapi32); mock_call)
    {
        mock_ret = mock_call->WTSQueryUserToken(file, line, func, session_id, token);
    }
    else
    {
        mock_ret = delegate_real_WTSQueryUserToken(file, line, func, session_id, token);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > WTSQueryUserToken %lu", session_id);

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
