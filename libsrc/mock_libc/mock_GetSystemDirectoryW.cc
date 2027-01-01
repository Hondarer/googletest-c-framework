#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

UINT delegate_real_GetSystemDirectoryW(const char *file, const int line, const char *func, LPWSTR buffer, UINT size)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return GetSystemDirectoryW(buffer, size);
}

UINT mock_GetSystemDirectoryW(const char *file, const int line, const char *func, LPWSTR buffer, UINT size)
{
    UINT mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->GetSystemDirectoryW(file, line, func, buffer, size);
    }
    else
    {
        mock_ret = delegate_real_GetSystemDirectoryW(file, line, func, buffer, size);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > GetSystemDirectoryW 0x%p, %u", (void *)buffer, size);

        if (getTraceLevel() >= TRACE_DETAIL)
        {
            printf(" from %s:%d -> %u\n", file, line, mock_ret);
        }
        else
        {
            printf("\n");
        }
    }

    return mock_ret;
}

#endif // _WIN32
