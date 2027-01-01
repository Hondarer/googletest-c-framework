#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

BOOL delegate_real_GetAce(const char *file, const int line, const char *func, PACL acl, DWORD ace_index, LPVOID *ace)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return GetAce(acl, ace_index, ace);
}

BOOL mock_GetAce(const char *file, const int line, const char *func, PACL acl, DWORD ace_index, LPVOID *ace)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->GetAce(file, line, func, acl, ace_index, ace);
    }
    else
    {
        mock_ret = delegate_real_GetAce(file, line, func, acl, ace_index, ace);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > GetAce 0x%p, %lu", (void *)acl, ace_index);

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
