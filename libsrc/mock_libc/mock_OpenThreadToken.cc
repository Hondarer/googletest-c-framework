#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

    #pragma comment(lib, "Advapi32.lib")

using namespace testing;

BOOL delegate_real_OpenThreadToken(const char *file, const int line, const char *func, HANDLE thread_handle,
                                   DWORD desired_access, BOOL open_as_self, PHANDLE token_handle)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return OpenThreadToken(thread_handle, desired_access, open_as_self, token_handle);
}

BOOL mock_OpenThreadToken(const char *file, const int line, const char *func, HANDLE thread_handle,
                          DWORD desired_access, BOOL open_as_self, PHANDLE token_handle)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret =
            mock_call->OpenThreadToken(file, line, func, thread_handle, desired_access, open_as_self, token_handle);
    }
    else
    {
        mock_ret =
            delegate_real_OpenThreadToken(file, line, func, thread_handle, desired_access, open_as_self, token_handle);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > OpenThreadToken 0x%p, 0x%08lx, %d", (void *)thread_handle, (unsigned long)desired_access,
               (int)open_as_self);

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
