#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

BOOL delegate_real_SetSecurityDescriptorDacl(const char *file, const int line, const char *func,
                                             PSECURITY_DESCRIPTOR security_descriptor, BOOL dacl_present, PACL dacl,
                                             BOOL dacl_defaulted)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return SetSecurityDescriptorDacl(security_descriptor, dacl_present, dacl, dacl_defaulted);
}

BOOL mock_SetSecurityDescriptorDacl(const char *file, const int line, const char *func,
                                    PSECURITY_DESCRIPTOR security_descriptor, BOOL dacl_present, PACL dacl,
                                    BOOL dacl_defaulted)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->SetSecurityDescriptorDacl(file, line, func, security_descriptor, dacl_present, dacl,
                                                        dacl_defaulted);
    }
    else
    {
        mock_ret = delegate_real_SetSecurityDescriptorDacl(file, line, func, security_descriptor, dacl_present, dacl,
                                                           dacl_defaulted);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > SetSecurityDescriptorDacl 0x%p, %d, 0x%p", security_descriptor, dacl_present, (void *)dacl);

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
