#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

DWORD delegate_real_WTSGetActiveConsoleSessionId(const char *file, const int line, const char *func)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return WTSGetActiveConsoleSessionId();
}

DWORD mock_WTSGetActiveConsoleSessionId(const char *file, const int line, const char *func)
{
    DWORD mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->WTSGetActiveConsoleSessionId(file, line, func);
    }
    else
    {
        mock_ret = delegate_real_WTSGetActiveConsoleSessionId(file, line, func);
    }

    if (getTraceLevel() >= TRACE_DETAIL)
    {
        printf("  > WTSGetActiveConsoleSessionId from %s:%d -> %lu\n", file, line, mock_ret);
    }

    return mock_ret;
}

#endif // _WIN32
