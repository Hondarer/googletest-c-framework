#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

BOOL delegate_real_GetQueuedCompletionStatus(const char *file, const int line, const char *func, HANDLE completion_port,
                                             LPDWORD bytes_transferred, PULONG_PTR completion_key,
                                             LPOVERLAPPED *overlapped, DWORD milliseconds)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return GetQueuedCompletionStatus(completion_port, bytes_transferred, completion_key, overlapped, milliseconds);
}

BOOL mock_GetQueuedCompletionStatus(const char *file, const int line, const char *func, HANDLE completion_port,
                                    LPDWORD bytes_transferred, PULONG_PTR completion_key, LPOVERLAPPED *overlapped,
                                    DWORD milliseconds)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->GetQueuedCompletionStatus(file, line, func, completion_port, bytes_transferred,
                                                            completion_key, overlapped, milliseconds);
    }
    else
    {
        mock_ret = delegate_real_GetQueuedCompletionStatus(file, line, func, completion_port, bytes_transferred,
                                                           completion_key, overlapped, milliseconds);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > GetQueuedCompletionStatus 0x%p, %lu", (void *)completion_port, (unsigned long)milliseconds);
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
