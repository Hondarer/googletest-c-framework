#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

BOOL delegate_real_PostQueuedCompletionStatus(const char *file, const int line, const char *func,
                                              HANDLE completion_port, DWORD bytes_transferred, ULONG_PTR completion_key,
                                              LPOVERLAPPED overlapped)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return PostQueuedCompletionStatus(completion_port, bytes_transferred, completion_key, overlapped);
}

BOOL mock_PostQueuedCompletionStatus(const char *file, const int line, const char *func, HANDLE completion_port,
                                     DWORD bytes_transferred, ULONG_PTR completion_key, LPOVERLAPPED overlapped)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->PostQueuedCompletionStatus(file, line, func, completion_port, bytes_transferred,
                                                             completion_key, overlapped);
    }
    else
    {
        mock_ret = delegate_real_PostQueuedCompletionStatus(file, line, func, completion_port, bytes_transferred,
                                                            completion_key, overlapped);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > PostQueuedCompletionStatus 0x%p, %lu", (void *)completion_port, (unsigned long)bytes_transferred);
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
