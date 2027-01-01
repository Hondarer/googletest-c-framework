#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

    #pragma comment(lib, "Advapi32.lib")

using namespace testing;

BOOL delegate_real_LogonUserW(const char *file, const int line, const char *func, LPCWSTR username, LPCWSTR domain,
                              LPCWSTR password, DWORD logon_type, DWORD logon_provider, PHANDLE token)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return LogonUserW(username, domain, password, logon_type, logon_provider, token);
}

BOOL mock_LogonUserW(const char *file, const int line, const char *func, LPCWSTR username, LPCWSTR domain,
                     LPCWSTR password, DWORD logon_type, DWORD logon_provider, PHANDLE token)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret =
            mock_call->LogonUserW(file, line, func, username, domain, password, logon_type, logon_provider, token);
    }
    else
    {
        mock_ret =
            delegate_real_LogonUserW(file, line, func, username, domain, password, logon_type, logon_provider, token);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > LogonUserW 0x%p, %lu, %lu", (const void *)username, (unsigned long)logon_type,
               (unsigned long)logon_provider);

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
