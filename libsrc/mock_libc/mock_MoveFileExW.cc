#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

BOOL delegate_real_MoveFileExW(const char *file, const int line, const char *func, LPCWSTR existing_file_name,
                               LPCWSTR new_file_name, DWORD flags)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return MoveFileExW(existing_file_name, new_file_name, flags);
}

BOOL mock_MoveFileExW(const char *file, const int line, const char *func, LPCWSTR existing_file_name,
                      LPCWSTR new_file_name, DWORD flags)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->MoveFileExW(file, line, func, existing_file_name, new_file_name, flags);
    }
    else
    {
        mock_ret = delegate_real_MoveFileExW(file, line, func, existing_file_name, new_file_name, flags);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > MoveFileExW %ls, %ls, 0x%lx", existing_file_name, new_file_name, (unsigned long)flags);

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
