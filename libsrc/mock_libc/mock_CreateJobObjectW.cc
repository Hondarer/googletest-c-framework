#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

HANDLE delegate_real_CreateJobObjectW(const char *file, const int line, const char *func,
                                      LPSECURITY_ATTRIBUTES attributes, LPCWSTR name)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return CreateJobObjectW(attributes, name);
}

HANDLE mock_CreateJobObjectW(const char *file, const int line, const char *func, LPSECURITY_ATTRIBUTES attributes,
                             LPCWSTR name)
{
    HANDLE mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->CreateJobObjectW(file, line, func, attributes, name);
    }
    else
    {
        mock_ret = delegate_real_CreateJobObjectW(file, line, func, attributes, name);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > CreateJobObjectW 0x%p, 0x%p", (void *)attributes, (void *)name);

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
