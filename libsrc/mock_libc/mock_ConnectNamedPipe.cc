#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

BOOL delegate_real_ConnectNamedPipe(const char *file, const int line, const char *func, HANDLE named_pipe,
                                    LPOVERLAPPED overlapped)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return ConnectNamedPipe(named_pipe, overlapped);
}

BOOL mock_ConnectNamedPipe(const char *file, const int line, const char *func, HANDLE named_pipe,
                           LPOVERLAPPED overlapped)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->ConnectNamedPipe(file, line, func, named_pipe, overlapped);
    }
    else
    {
        mock_ret = delegate_real_ConnectNamedPipe(file, line, func, named_pipe, overlapped);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > ConnectNamedPipe 0x%p, 0x%p", (void *)named_pipe, (void *)overlapped);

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
