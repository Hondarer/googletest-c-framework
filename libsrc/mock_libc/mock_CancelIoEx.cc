#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

BOOL delegate_real_CancelIoEx(const char *file, const int line, const char *func, HANDLE file_handle,
                              LPOVERLAPPED overlapped)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return CancelIoEx(file_handle, overlapped);
}

BOOL mock_CancelIoEx(const char *file, const int line, const char *func, HANDLE file_handle, LPOVERLAPPED overlapped)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->CancelIoEx(file, line, func, file_handle, overlapped);
    }
    else
    {
        mock_ret = delegate_real_CancelIoEx(file, line, func, file_handle, overlapped);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > CancelIoEx 0x%p, 0x%p", (void *)file_handle, (void *)overlapped);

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
