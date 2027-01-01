#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

    #pragma comment(lib, "Advapi32.lib")

using namespace testing;

LSTATUS delegate_real_RegGetValueW(const char *file, const int line, const char *func, HKEY key, LPCWSTR sub_key,
                                   LPCWSTR value_name, DWORD flags, LPDWORD type, PVOID data, LPDWORD data_size)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return RegGetValueW(key, sub_key, value_name, flags, type, data, data_size);
}

LSTATUS mock_RegGetValueW(const char *file, const int line, const char *func, HKEY key, LPCWSTR sub_key,
                          LPCWSTR value_name, DWORD flags, LPDWORD type, PVOID data, LPDWORD data_size)
{
    LSTATUS mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->RegGetValueW(file, line, func, key, sub_key, value_name, flags, type, data, data_size);
    }
    else
    {
        mock_ret = delegate_real_RegGetValueW(file, line, func, key, sub_key, value_name, flags, type, data, data_size);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > RegGetValueW 0x%p, 0x%p, 0x%p, %lu", (void *)key, (const void *)sub_key, (const void *)value_name,
               (unsigned long)flags);

        if (getTraceLevel() >= TRACE_DETAIL)
        {
            printf(" from %s:%d -> %ld\n", file, line, (long)mock_ret);
        }
        else
        {
            printf("\n");
        }
    }

    return mock_ret;
}

#endif // _WIN32
