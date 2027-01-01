#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

BOOL delegate_real_GetConsoleMode(const char *file, const int line, const char *func, HANDLE console_handle,
                                  LPDWORD mode)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return GetConsoleMode(console_handle, mode);
}

BOOL mock_GetConsoleMode(const char *file, const int line, const char *func, HANDLE console_handle, LPDWORD mode)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->GetConsoleMode(file, line, func, console_handle, mode);
    }
    else
    {
        mock_ret = delegate_real_GetConsoleMode(file, line, func, console_handle, mode);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > GetConsoleMode 0x%p, 0x%p", (void *)console_handle, (void *)mode);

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
