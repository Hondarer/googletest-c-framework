#ifdef _WIN32

    #include <mock_ntsecapi.h>
    #include <mock_instance.h>
    #include <test_com.h>

    #pragma comment(lib, "Secur32.lib")

using namespace testing;

NTSTATUS delegate_real_LsaLookupAuthenticationPackage(const char *file, const int line, const char *func,
                                                      HANDLE lsa_handle, PLSA_STRING package_name,
                                                      PULONG authentication_package)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return LsaLookupAuthenticationPackage(lsa_handle, package_name, authentication_package);
}

NTSTATUS mock_LsaLookupAuthenticationPackage(const char *file, const int line, const char *func, HANDLE lsa_handle,
                                             PLSA_STRING package_name, PULONG authentication_package)
{
    NTSTATUS mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_ntsecapi); mock_call)
    {
        mock_ret = mock_call->LsaLookupAuthenticationPackage(file, line, func, lsa_handle, package_name,
                                                                  authentication_package);
    }
    else
    {
        mock_ret = delegate_real_LsaLookupAuthenticationPackage(file, line, func, lsa_handle, package_name,
                                                                authentication_package);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > LsaLookupAuthenticationPackage 0x%p, 0x%p", (void *)lsa_handle, (void *)package_name);
        if (getTraceLevel() >= TRACE_DETAIL)
        {
            printf(" from %s:%d -> 0x%08lx\n", file, line, (unsigned long)mock_ret);
        }
        else
        {
            printf("\n");
        }
    }

    return mock_ret;
}

#endif // _WIN32
