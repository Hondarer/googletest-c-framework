#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

BOOL delegate_real_SetSecurityDescriptorControl(const char *file, const int line, const char *func,
                                                PSECURITY_DESCRIPTOR security_descriptor,
                                                SECURITY_DESCRIPTOR_CONTROL control_bits_of_interest,
                                                SECURITY_DESCRIPTOR_CONTROL control_bits_to_set)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return SetSecurityDescriptorControl(security_descriptor, control_bits_of_interest, control_bits_to_set);
}

BOOL mock_SetSecurityDescriptorControl(const char *file, const int line, const char *func,
                                       PSECURITY_DESCRIPTOR security_descriptor,
                                       SECURITY_DESCRIPTOR_CONTROL control_bits_of_interest,
                                       SECURITY_DESCRIPTOR_CONTROL control_bits_to_set)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->SetSecurityDescriptorControl(file, line, func, security_descriptor,
                                                           control_bits_of_interest, control_bits_to_set);
    }
    else
    {
        mock_ret = delegate_real_SetSecurityDescriptorControl(file, line, func, security_descriptor,
                                                              control_bits_of_interest, control_bits_to_set);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > SetSecurityDescriptorControl 0x%p, 0x%x, 0x%x", security_descriptor,
               (unsigned int)control_bits_of_interest, (unsigned int)control_bits_to_set);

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
