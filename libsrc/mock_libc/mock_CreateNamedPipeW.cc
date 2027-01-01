#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

HANDLE delegate_real_CreateNamedPipeW(const char *file, const int line, const char *func, LPCWSTR name, DWORD open_mode,
                                      DWORD pipe_mode, DWORD max_instances, DWORD out_buffer_size, DWORD in_buffer_size,
                                      DWORD default_timeout, LPSECURITY_ATTRIBUTES security_attributes)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return CreateNamedPipeW(name, open_mode, pipe_mode, max_instances, out_buffer_size, in_buffer_size, default_timeout,
                            security_attributes);
}

HANDLE mock_CreateNamedPipeW(const char *file, const int line, const char *func, LPCWSTR name, DWORD open_mode,
                             DWORD pipe_mode, DWORD max_instances, DWORD out_buffer_size, DWORD in_buffer_size,
                             DWORD default_timeout, LPSECURITY_ATTRIBUTES security_attributes)
{
    HANDLE mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->CreateNamedPipeW(file, line, func, name, open_mode, pipe_mode, max_instances,
                                               out_buffer_size, in_buffer_size, default_timeout, security_attributes);
    }
    else
    {
        mock_ret =
            delegate_real_CreateNamedPipeW(file, line, func, name, open_mode, pipe_mode, max_instances, out_buffer_size,
                                           in_buffer_size, default_timeout, security_attributes);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > CreateNamedPipeW %ls, 0x%lx, 0x%lx", name, open_mode, pipe_mode);

        if (getTraceLevel() >= TRACE_DETAIL)
        {
            printf(" from %s:%d -> 0x%p\n", file, line, (void *)mock_ret);
        }
        else
        {
            printf("\n");
        }
    }

    return mock_ret;
}

#endif // _WIN32
