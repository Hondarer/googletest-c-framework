#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

HANDLE delegate_real_GetStdHandle(const char *file, const int line, const char *func, DWORD std_handle)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return GetStdHandle(std_handle);
}

HANDLE mock_GetStdHandle(const char *file, const int line, const char *func, DWORD std_handle)
{
    HANDLE mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->GetStdHandle(file, line, func, std_handle);
    }
    else
    {
        mock_ret = delegate_real_GetStdHandle(file, line, func, std_handle);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > GetStdHandle %lu", std_handle);

        if (getTraceLevel() >= TRACE_DETAIL)
        {
            printf(" from %s:%d -> 0x%p\n", file, line, (void *)mock_ret);
        }
        else
        {
            printf("\n");
        }
    }

    return mock_ret;
}

#endif // _WIN32
