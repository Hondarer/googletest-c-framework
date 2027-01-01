#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

    #pragma comment(lib, "Advapi32.lib")

using namespace testing;

LSTATUS delegate_real_RegCloseKey(const char *file, const int line, const char *func, HKEY key)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return RegCloseKey(key);
}

LSTATUS mock_RegCloseKey(const char *file, const int line, const char *func, HKEY key)
{
    LSTATUS mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->RegCloseKey(file, line, func, key);
    }
    else
    {
        mock_ret = delegate_real_RegCloseKey(file, line, func, key);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > RegCloseKey 0x%p", (void *)key);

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
