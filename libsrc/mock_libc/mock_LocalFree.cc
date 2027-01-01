#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

HLOCAL delegate_real_LocalFree(const char *file, const int line, const char *func, HLOCAL memory)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return LocalFree(memory);
}

HLOCAL mock_LocalFree(const char *file, const int line, const char *func, HLOCAL memory)
{
    HLOCAL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->LocalFree(file, line, func, memory);
    }
    else
    {
        mock_ret = delegate_real_LocalFree(file, line, func, memory);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > LocalFree 0x%p", (void *)memory);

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
