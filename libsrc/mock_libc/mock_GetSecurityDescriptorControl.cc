#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

BOOL delegate_real_GetSecurityDescriptorControl(const char *file, const int line, const char *func,
                                                PSECURITY_DESCRIPTOR security_descriptor,
                                                PSECURITY_DESCRIPTOR_CONTROL control, LPDWORD revision)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return GetSecurityDescriptorControl(security_descriptor, control, revision);
}

BOOL mock_GetSecurityDescriptorControl(const char *file, const int line, const char *func,
                                       PSECURITY_DESCRIPTOR security_descriptor, PSECURITY_DESCRIPTOR_CONTROL control,
                                       LPDWORD revision)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->GetSecurityDescriptorControl(file, line, func, security_descriptor, control, revision);
    }
    else
    {
        mock_ret = delegate_real_GetSecurityDescriptorControl(file, line, func, security_descriptor, control, revision);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > GetSecurityDescriptorControl 0x%p", security_descriptor);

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
