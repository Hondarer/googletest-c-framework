#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

BOOL delegate_real_SetThreadToken(const char *file, const int line, const char *func, PHANDLE thread, HANDLE token)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return SetThreadToken(thread, token);
}

BOOL mock_SetThreadToken(const char *file, const int line, const char *func, PHANDLE thread, HANDLE token)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->SetThreadToken(file, line, func, thread, token);
    }
    else
    {
        mock_ret = delegate_real_SetThreadToken(file, line, func, thread, token);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > SetThreadToken 0x%p, 0x%p", (void *)thread, (void *)token);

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
