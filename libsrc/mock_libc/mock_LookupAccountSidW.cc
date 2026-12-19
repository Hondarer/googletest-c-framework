#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

    #pragma comment(lib, "Advapi32.lib")

using namespace testing;

BOOL delegate_real_LookupAccountSidW(const char *file, const int line, const char *func, LPCWSTR system_name, PSID sid,
                                     LPWSTR name, LPDWORD name_size, LPWSTR referenced_domain_name,
                                     LPDWORD referenced_domain_name_size, PSID_NAME_USE use)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return LookupAccountSidW(system_name, sid, name, name_size, referenced_domain_name, referenced_domain_name_size,
                             use);
}

BOOL mock_LookupAccountSidW(const char *file, const int line, const char *func, LPCWSTR system_name, PSID sid,
                            LPWSTR name, LPDWORD name_size, LPWSTR referenced_domain_name,
                            LPDWORD referenced_domain_name_size, PSID_NAME_USE use)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->LookupAccountSidW(file, line, func, system_name, sid, name, name_size,
                                                    referenced_domain_name, referenced_domain_name_size, use);
    }
    else
    {
        mock_ret = delegate_real_LookupAccountSidW(file, line, func, system_name, sid, name, name_size,
                                                   referenced_domain_name, referenced_domain_name_size, use);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > LookupAccountSidW 0x%p, 0x%p", (const void *)system_name, (void *)sid);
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
