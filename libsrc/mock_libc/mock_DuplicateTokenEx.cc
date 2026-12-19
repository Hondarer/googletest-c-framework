#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

    #pragma comment(lib, "Advapi32.lib")

using namespace testing;

BOOL delegate_real_DuplicateTokenEx(const char *file, const int line, const char *func, HANDLE existing_token,
                                    DWORD desired_access, LPSECURITY_ATTRIBUTES token_attributes,
                                    SECURITY_IMPERSONATION_LEVEL impersonation_level, TOKEN_TYPE token_type,
                                    PHANDLE new_token)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return DuplicateTokenEx(existing_token, desired_access, token_attributes, impersonation_level, token_type,
                            new_token);
}

BOOL mock_DuplicateTokenEx(const char *file, const int line, const char *func, HANDLE existing_token,
                           DWORD desired_access, LPSECURITY_ATTRIBUTES token_attributes,
                           SECURITY_IMPERSONATION_LEVEL impersonation_level, TOKEN_TYPE token_type, PHANDLE new_token)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->DuplicateTokenEx(file, line, func, existing_token, desired_access, token_attributes,
                                                   impersonation_level, token_type, new_token);
    }
    else
    {
        mock_ret = delegate_real_DuplicateTokenEx(file, line, func, existing_token, desired_access, token_attributes,
                                                  impersonation_level, token_type, new_token);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > DuplicateTokenEx 0x%p, %d, %d", (void *)existing_token, (int)impersonation_level, (int)token_type);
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
