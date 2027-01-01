#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

    #pragma comment(lib, "Advapi32.lib")

using namespace testing;

BOOL delegate_real_OpenProcessToken(const char *file, const int line, const char *func, HANDLE process_handle,
                                    DWORD desired_access, PHANDLE token_handle)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return OpenProcessToken(process_handle, desired_access, token_handle);
}

BOOL mock_OpenProcessToken(const char *file, const int line, const char *func, HANDLE process_handle,
                           DWORD desired_access, PHANDLE token_handle)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->OpenProcessToken(file, line, func, process_handle, desired_access, token_handle);
    }
    else
    {
        mock_ret = delegate_real_OpenProcessToken(file, line, func, process_handle, desired_access, token_handle);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > OpenProcessToken 0x%p, 0x%08lx", (void *)process_handle, (unsigned long)desired_access);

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
