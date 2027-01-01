#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

BOOL delegate_real_SetConsoleOutputCP(const char *file, const int line, const char *func, UINT code_page_id)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return SetConsoleOutputCP(code_page_id);
}

BOOL mock_SetConsoleOutputCP(const char *file, const int line, const char *func, UINT code_page_id)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->SetConsoleOutputCP(file, line, func, code_page_id);
    }
    else
    {
        mock_ret = delegate_real_SetConsoleOutputCP(file, line, func, code_page_id);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > SetConsoleOutputCP %u", code_page_id);

        if (getTraceLevel() >= TRACE_DETAIL)
        {
            printf(" from %s:%d -> %d\n", file, line, mock_ret);
        }
        else
        {
            printf("\n");
        }
    }

    return mock_ret;
}

#endif // _WIN32
