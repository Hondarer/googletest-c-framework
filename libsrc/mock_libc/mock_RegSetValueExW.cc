#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

    #pragma comment(lib, "Advapi32.lib")

using namespace testing;

LSTATUS delegate_real_RegSetValueExW(const char *file, const int line, const char *func, HKEY key, LPCWSTR value_name,
                                     DWORD reserved, DWORD type, const BYTE *data, DWORD data_size)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return RegSetValueExW(key, value_name, reserved, type, data, data_size);
}

LSTATUS mock_RegSetValueExW(const char *file, const int line, const char *func, HKEY key, LPCWSTR value_name,
                            DWORD reserved, DWORD type, const BYTE *data, DWORD data_size)
{
    LSTATUS mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->RegSetValueExW(file, line, func, key, value_name, reserved, type, data, data_size);
    }
    else
    {
        mock_ret = delegate_real_RegSetValueExW(file, line, func, key, value_name, reserved, type, data, data_size);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > RegSetValueExW 0x%p, 0x%p, %lu, %lu", (void *)key, (const void *)value_name, (unsigned long)type,
               (unsigned long)data_size);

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
