#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

UINT delegate_real_GetConsoleOutputCP(const char *file, const int line, const char *func)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return GetConsoleOutputCP();
}

UINT mock_GetConsoleOutputCP(const char *file, const int line, const char *func)
{
    UINT mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->GetConsoleOutputCP(file, line, func);
    }
    else
    {
        mock_ret = delegate_real_GetConsoleOutputCP(file, line, func);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > GetConsoleOutputCP");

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
