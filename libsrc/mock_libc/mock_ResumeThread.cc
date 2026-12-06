#ifdef _WIN32

    #include <mock_windows.h>
    #include <test_com.h>

using namespace testing;

DWORD delegate_real_ResumeThread(const char *file, const int line, const char *func, HANDLE thread)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return ResumeThread(thread);
}

DWORD mock_ResumeThread(const char *file, const int line, const char *func, HANDLE thread)
{
    DWORD mock_ret;

    if (_mock_windows != nullptr)
    {
        mock_ret = _mock_windows->ResumeThread(file, line, func, thread);
    }
    else
    {
        mock_ret = delegate_real_ResumeThread(file, line, func, thread);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > ResumeThread 0x%p", (void *)thread);
        if (getTraceLevel() >= TRACE_DETAIL)
        {
            printf(" from %s:%d -> %lu\n", file, line, mock_ret);
        }
        else
        {
            printf("\n");
        }
    }

    return mock_ret;
}

#endif // _WIN32
