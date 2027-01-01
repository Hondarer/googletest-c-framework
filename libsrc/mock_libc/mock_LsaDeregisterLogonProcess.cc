#ifdef _WIN32

    #include <mock_ntsecapi.h>
    #include <mock_instance.h>
    #include <test_com.h>

    #pragma comment(lib, "Secur32.lib")

using namespace testing;

NTSTATUS delegate_real_LsaDeregisterLogonProcess(const char *file, const int line, const char *func, HANDLE lsa_handle)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return LsaDeregisterLogonProcess(lsa_handle);
}

NTSTATUS mock_LsaDeregisterLogonProcess(const char *file, const int line, const char *func, HANDLE lsa_handle)
{
    NTSTATUS mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_ntsecapi); mock_call)
    {
        mock_ret = mock_call->LsaDeregisterLogonProcess(file, line, func, lsa_handle);
    }
    else
    {
        mock_ret = delegate_real_LsaDeregisterLogonProcess(file, line, func, lsa_handle);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > LsaDeregisterLogonProcess 0x%p", (void *)lsa_handle);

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
