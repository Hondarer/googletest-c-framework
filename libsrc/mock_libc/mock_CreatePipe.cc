#ifdef _WIN32

    #include <mock_windows.h>
    #include <test_com.h>

using namespace testing;

BOOL delegate_real_CreatePipe(const char *file, const int line, const char *func, PHANDLE read_pipe, PHANDLE write_pipe,
                              LPSECURITY_ATTRIBUTES attributes, DWORD size)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return CreatePipe(read_pipe, write_pipe, attributes, size);
}

BOOL mock_CreatePipe(const char *file, const int line, const char *func, PHANDLE read_pipe, PHANDLE write_pipe,
                     LPSECURITY_ATTRIBUTES attributes, DWORD size)
{
    BOOL mock_ret;

    if (_mock_windows != nullptr)
    {
        mock_ret = _mock_windows->CreatePipe(file, line, func, read_pipe, write_pipe, attributes, size);
    }
    else
    {
        mock_ret = delegate_real_CreatePipe(file, line, func, read_pipe, write_pipe, attributes, size);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > CreatePipe 0x%p, 0x%p, 0x%p, %lu", (void *)read_pipe, (void *)write_pipe, (void *)attributes, size);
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
