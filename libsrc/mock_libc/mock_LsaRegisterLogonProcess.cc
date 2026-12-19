#ifdef _WIN32

    #include <mock_ntsecapi.h>
    #include <mock_instance.h>
    #include <test_com.h>

    #pragma comment(lib, "Secur32.lib")

using namespace testing;

NTSTATUS delegate_real_LsaRegisterLogonProcess(const char *file, const int line, const char *func,
                                               PLSA_STRING logon_process_name, PHANDLE lsa_handle,
                                               PLSA_OPERATIONAL_MODE security_mode)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return LsaRegisterLogonProcess(logon_process_name, lsa_handle, security_mode);
}

NTSTATUS mock_LsaRegisterLogonProcess(const char *file, const int line, const char *func,
                                      PLSA_STRING logon_process_name, PHANDLE lsa_handle,
                                      PLSA_OPERATIONAL_MODE security_mode)
{
    NTSTATUS mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_ntsecapi); mock_call)
    {
        mock_ret =
            mock_call->LsaRegisterLogonProcess(file, line, func, logon_process_name, lsa_handle, security_mode);
    }
    else
    {
        mock_ret =
            delegate_real_LsaRegisterLogonProcess(file, line, func, logon_process_name, lsa_handle, security_mode);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > LsaRegisterLogonProcess 0x%p", (void *)logon_process_name);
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
