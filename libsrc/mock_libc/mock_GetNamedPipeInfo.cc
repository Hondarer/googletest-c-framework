#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

BOOL delegate_real_GetNamedPipeInfo(const char *file, const int line, const char *func, HANDLE pipe, LPDWORD flags,
                                    LPDWORD out_buffer_size, LPDWORD in_buffer_size, LPDWORD max_instances)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return GetNamedPipeInfo(pipe, flags, out_buffer_size, in_buffer_size, max_instances);
}

BOOL mock_GetNamedPipeInfo(const char *file, const int line, const char *func, HANDLE pipe, LPDWORD flags,
                           LPDWORD out_buffer_size, LPDWORD in_buffer_size, LPDWORD max_instances)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret =
            mock_call->GetNamedPipeInfo(file, line, func, pipe, flags, out_buffer_size, in_buffer_size, max_instances);
    }
    else
    {
        mock_ret = delegate_real_GetNamedPipeInfo(file, line, func, pipe, flags, out_buffer_size, in_buffer_size,
                                                  max_instances);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > GetNamedPipeInfo 0x%p", (void *)pipe);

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
