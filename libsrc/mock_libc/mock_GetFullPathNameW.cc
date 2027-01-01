#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

DWORD delegate_real_GetFullPathNameW(const char *file, const int line, const char *func, LPCWSTR file_name,
                                     DWORD buffer_length, LPWSTR buffer, LPWSTR *file_part)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return GetFullPathNameW(file_name, buffer_length, buffer, file_part);
}

DWORD mock_GetFullPathNameW(const char *file, const int line, const char *func, LPCWSTR file_name, DWORD buffer_length,
                            LPWSTR buffer, LPWSTR *file_part)
{
    DWORD mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->GetFullPathNameW(file, line, func, file_name, buffer_length, buffer, file_part);
    }
    else
    {
        mock_ret = delegate_real_GetFullPathNameW(file, line, func, file_name, buffer_length, buffer, file_part);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > GetFullPathNameW %ls, %lu, 0x%p, 0x%p", file_name, (unsigned long)buffer_length, (void *)buffer,
               (void *)file_part);

        if (getTraceLevel() >= TRACE_DETAIL)
        {
            printf(" from %s:%d -> %lu\n", file, line, (unsigned long)mock_ret);
        }
        else
        {
            printf("\n");
        }
    }

    return mock_ret;
}

#endif // _WIN32
