#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

DWORD delegate_real_WaitForMultipleObjects(const char *file, const int line, const char *func, DWORD count,
                                           const HANDLE *handles, BOOL wait_all, DWORD milliseconds)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return WaitForMultipleObjects(count, handles, wait_all, milliseconds);
}

DWORD mock_WaitForMultipleObjects(const char *file, const int line, const char *func, DWORD count,
                                  const HANDLE *handles, BOOL wait_all, DWORD milliseconds)
{
    DWORD mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->WaitForMultipleObjects(file, line, func, count, handles, wait_all, milliseconds);
    }
    else
    {
        mock_ret = delegate_real_WaitForMultipleObjects(file, line, func, count, handles, wait_all, milliseconds);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > WaitForMultipleObjects %lu, 0x%p, %d, %lu", count, (void *)handles, wait_all, milliseconds);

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
