#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

BOOL delegate_real_AddAccessAllowedAce(const char *file, const int line, const char *func, PACL acl, DWORD ace_revision,
                                       DWORD access_mask, PSID sid)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return AddAccessAllowedAce(acl, ace_revision, access_mask, sid);
}

BOOL mock_AddAccessAllowedAce(const char *file, const int line, const char *func, PACL acl, DWORD ace_revision,
                              DWORD access_mask, PSID sid)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->AddAccessAllowedAce(file, line, func, acl, ace_revision, access_mask, sid);
    }
    else
    {
        mock_ret = delegate_real_AddAccessAllowedAce(file, line, func, acl, ace_revision, access_mask, sid);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > AddAccessAllowedAce 0x%p, 0x%lx, 0x%p", (void *)acl, access_mask, sid);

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
