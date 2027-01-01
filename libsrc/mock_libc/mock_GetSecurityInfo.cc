#ifdef _WIN32

    #include <mock_aclapi.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

DWORD delegate_real_GetSecurityInfo(const char *file, const int line, const char *func, HANDLE handle,
                                    SE_OBJECT_TYPE object_type, SECURITY_INFORMATION security_info, PSID *owner_sid,
                                    PSID *group_sid, PACL *dacl, PACL *sacl, PSECURITY_DESCRIPTOR *security_descriptor)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return GetSecurityInfo(handle, object_type, security_info, owner_sid, group_sid, dacl, sacl, security_descriptor);
}

DWORD mock_GetSecurityInfo(const char *file, const int line, const char *func, HANDLE handle,
                           SE_OBJECT_TYPE object_type, SECURITY_INFORMATION security_info, PSID *owner_sid,
                           PSID *group_sid, PACL *dacl, PACL *sacl, PSECURITY_DESCRIPTOR *security_descriptor)
{
    DWORD mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_aclapi); mock_call)
    {
        mock_ret = mock_call->GetSecurityInfo(file, line, func, handle, object_type, security_info, owner_sid,
                                              group_sid, dacl, sacl, security_descriptor);
    }
    else
    {
        mock_ret = delegate_real_GetSecurityInfo(file, line, func, handle, object_type, security_info, owner_sid,
                                                 group_sid, dacl, sacl, security_descriptor);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > GetSecurityInfo 0x%p, %d, 0x%lx", (void *)handle, (int)object_type, security_info);

        if (getTraceLevel() >= TRACE_DETAIL)
        {
            printf(" from %s:%d -> %lu\n", file, line, mock_ret);
        }
        else
        {
            printf("\n");
        }
    }

    return mock_ret;
}

#endif // _WIN32
