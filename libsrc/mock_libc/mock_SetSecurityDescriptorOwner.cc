#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

BOOL delegate_real_SetSecurityDescriptorOwner(const char *file, const int line, const char *func,
                                              PSECURITY_DESCRIPTOR security_descriptor, PSID owner,
                                              BOOL owner_defaulted)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return SetSecurityDescriptorOwner(security_descriptor, owner, owner_defaulted);
}

BOOL mock_SetSecurityDescriptorOwner(const char *file, const int line, const char *func,
                                     PSECURITY_DESCRIPTOR security_descriptor, PSID owner, BOOL owner_defaulted)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->SetSecurityDescriptorOwner(file, line, func, security_descriptor, owner, owner_defaulted);
    }
    else
    {
        mock_ret =
            delegate_real_SetSecurityDescriptorOwner(file, line, func, security_descriptor, owner, owner_defaulted);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > SetSecurityDescriptorOwner 0x%p, 0x%p", security_descriptor, owner);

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
