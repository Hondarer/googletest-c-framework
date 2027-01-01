#ifdef _WIN32

    #include <mock_userenv.h>
    #include <mock_instance.h>
    #include <test_com.h>

    #pragma comment(lib, "Userenv.lib")

using namespace testing;

BOOL delegate_real_LoadUserProfileW(const char *file, const int line, const char *func, HANDLE token,
                                    LPPROFILEINFOW profile_info)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return LoadUserProfileW(token, profile_info);
}

BOOL mock_LoadUserProfileW(const char *file, const int line, const char *func, HANDLE token,
                           LPPROFILEINFOW profile_info)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_userenv); mock_call)
    {
        mock_ret = mock_call->LoadUserProfileW(file, line, func, token, profile_info);
    }
    else
    {
        mock_ret = delegate_real_LoadUserProfileW(file, line, func, token, profile_info);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > LoadUserProfileW 0x%p, 0x%p", (void *)token, (void *)profile_info);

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
