#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

    #pragma comment(lib, "Advapi32.lib")

using namespace testing;

LSTATUS delegate_real_RegCreateKeyExW(const char *file, const int line, const char *func, HKEY key, LPCWSTR sub_key,
                                      DWORD reserved, LPWSTR class_name, DWORD options, REGSAM desired,
                                      const LPSECURITY_ATTRIBUTES security_attributes, PHKEY result_key,
                                      LPDWORD disposition)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return RegCreateKeyExW(key, sub_key, reserved, class_name, options, desired, security_attributes, result_key,
                           disposition);
}

LSTATUS mock_RegCreateKeyExW(const char *file, const int line, const char *func, HKEY key, LPCWSTR sub_key,
                             DWORD reserved, LPWSTR class_name, DWORD options, REGSAM desired,
                             const LPSECURITY_ATTRIBUTES security_attributes, PHKEY result_key, LPDWORD disposition)
{
    LSTATUS mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->RegCreateKeyExW(file, line, func, key, sub_key, reserved, class_name, options, desired,
                                              security_attributes, result_key, disposition);
    }
    else
    {
        mock_ret = delegate_real_RegCreateKeyExW(file, line, func, key, sub_key, reserved, class_name, options, desired,
                                                 security_attributes, result_key, disposition);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > RegCreateKeyExW 0x%p, 0x%p", (void *)key, (const void *)sub_key);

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
