#ifdef _WIN32

    #include <mock_ntsecapi.h>
    #include <mock_instance.h>
    #include <test_com.h>

    #pragma comment(lib, "Secur32.lib")

using namespace testing;

NTSTATUS delegate_real_LsaLogonUser(MockCallSite site, HANDLE lsa_handle, PLSA_STRING origin_name,
                                    SECURITY_LOGON_TYPE logon_type, ULONG authentication_package,
                                    PVOID authentication_information, ULONG authentication_information_length,
                                    PTOKEN_GROUPS local_groups, PTOKEN_SOURCE source_context, PVOID *profile_buffer,
                                    PULONG profile_buffer_length, PLUID logon_id, PHANDLE token, PQUOTA_LIMITS quotas,
                                    PNTSTATUS sub_status)
{
    // avoid -Wunused-parameter
    (void)site;

    return LsaLogonUser(lsa_handle, origin_name, logon_type, authentication_package, authentication_information,
                        authentication_information_length, local_groups, source_context, profile_buffer,
                        profile_buffer_length, logon_id, token, quotas, sub_status);
}

NTSTATUS mock_LsaLogonUser(const char *file, const int line, const char *func, HANDLE lsa_handle,
                           PLSA_STRING origin_name, SECURITY_LOGON_TYPE logon_type, ULONG authentication_package,
                           PVOID authentication_information, ULONG authentication_information_length,
                           PTOKEN_GROUPS local_groups, PTOKEN_SOURCE source_context, PVOID *profile_buffer,
                           PULONG profile_buffer_length, PLUID logon_id, PHANDLE token, PQUOTA_LIMITS quotas,
                           PNTSTATUS sub_status)
{
    NTSTATUS mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_ntsecapi); mock_call)
    {
        mock_ret = mock_call->LsaLogonUser(MockCallSite{file, line, func}, lsa_handle, origin_name, logon_type,
                                           authentication_package, authentication_information,
                                           authentication_information_length, local_groups, source_context,
                                           profile_buffer, profile_buffer_length, logon_id, token, quotas, sub_status);
    }
    else
    {
        mock_ret = delegate_real_LsaLogonUser(
            MockCallSite{file, line, func}, lsa_handle, origin_name, logon_type, authentication_package,
            authentication_information, authentication_information_length, local_groups, source_context, profile_buffer,
            profile_buffer_length, logon_id, token, quotas, sub_status);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > LsaLogonUser 0x%p, %d", (void *)lsa_handle, (int)logon_type);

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
