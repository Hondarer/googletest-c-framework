#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

HANDLE delegate_real_CreateEventW(const char *file, const int line, const char *func, LPSECURITY_ATTRIBUTES attributes,
                                  BOOL manual_reset, BOOL initial_state, LPCWSTR name)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return CreateEventW(attributes, manual_reset, initial_state, name);
}

HANDLE mock_CreateEventW(const char *file, const int line, const char *func, LPSECURITY_ATTRIBUTES attributes,
                         BOOL manual_reset, BOOL initial_state, LPCWSTR name)
{
    HANDLE mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->CreateEventW(file, line, func, attributes, manual_reset, initial_state, name);
    }
    else
    {
        mock_ret = delegate_real_CreateEventW(file, line, func, attributes, manual_reset, initial_state, name);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > CreateEventW 0x%p, %d, %d, 0x%p", (void *)attributes, manual_reset, initial_state, (void *)name);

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
