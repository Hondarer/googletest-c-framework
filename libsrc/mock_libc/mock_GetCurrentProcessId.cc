#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

DWORD delegate_real_GetCurrentProcessId(const char *file, const int line, const char *func)
{
    (void)file;
    (void)line;
    (void)func;

    return GetCurrentProcessId();
}

DWORD mock_GetCurrentProcessId(const char *file, const int line, const char *func)
{
    DWORD mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->GetCurrentProcessId(file, line, func);
    }
    else
    {
        mock_ret = delegate_real_GetCurrentProcessId(file, line, func);
    }

    if (getTraceLevel() >= TRACE_DETAIL)
    {
        printf("  > GetCurrentProcessId from %s:%d -> %lu\n", file, line, mock_ret);
    }

    return mock_ret;
}

#endif // _WIN32
