#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

BOOL delegate_real_GetOverlappedResult(const char *file, const int line, const char *func, HANDLE file_handle,
                                       LPOVERLAPPED overlapped, LPDWORD bytes_transferred, BOOL wait)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return GetOverlappedResult(file_handle, overlapped, bytes_transferred, wait);
}

BOOL mock_GetOverlappedResult(const char *file, const int line, const char *func, HANDLE file_handle,
                              LPOVERLAPPED overlapped, LPDWORD bytes_transferred, BOOL wait)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret =
            mock_call->GetOverlappedResult(file, line, func, file_handle, overlapped, bytes_transferred, wait);
    }
    else
    {
        mock_ret =
            delegate_real_GetOverlappedResult(file, line, func, file_handle, overlapped, bytes_transferred, wait);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > GetOverlappedResult 0x%p, 0x%p, %d", (void *)file_handle, (void *)overlapped, (int)wait);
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
