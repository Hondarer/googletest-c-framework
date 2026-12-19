#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

    #pragma comment(lib, "Advapi32.lib")

using namespace testing;

BOOL delegate_real_LookupAccountNameW(const char *file, const int line, const char *func, LPCWSTR system_name,
                                      LPCWSTR account_name, PSID sid, LPDWORD sid_size, LPWSTR referenced_domain_name,
                                      LPDWORD referenced_domain_name_size, PSID_NAME_USE use)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return LookupAccountNameW(system_name, account_name, sid, sid_size, referenced_domain_name,
                              referenced_domain_name_size, use);
}

BOOL mock_LookupAccountNameW(const char *file, const int line, const char *func, LPCWSTR system_name,
                             LPCWSTR account_name, PSID sid, LPDWORD sid_size, LPWSTR referenced_domain_name,
                             LPDWORD referenced_domain_name_size, PSID_NAME_USE use)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->LookupAccountNameW(file, line, func, system_name, account_name, sid, sid_size,
                                                     referenced_domain_name, referenced_domain_name_size, use);
    }
    else
    {
        mock_ret = delegate_real_LookupAccountNameW(file, line, func, system_name, account_name, sid, sid_size,
                                                    referenced_domain_name, referenced_domain_name_size, use);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > LookupAccountNameW 0x%p, 0x%p", (const void *)system_name, (const void *)account_name);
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
