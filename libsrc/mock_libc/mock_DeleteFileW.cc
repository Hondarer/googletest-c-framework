#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

BOOL delegate_real_DeleteFileW(const char *file, const int line, const char *func, LPCWSTR file_name)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return DeleteFileW(file_name);
}

BOOL mock_DeleteFileW(const char *file, const int line, const char *func, LPCWSTR file_name)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->DeleteFileW(file, line, func, file_name);
    }
    else
    {
        mock_ret = delegate_real_DeleteFileW(file, line, func, file_name);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > DeleteFileW %ls", file_name);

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
