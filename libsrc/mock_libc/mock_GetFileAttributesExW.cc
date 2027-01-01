#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

BOOL delegate_real_GetFileAttributesExW(const char *file, const int line, const char *func, LPCWSTR file_name,
                                        GET_FILEEX_INFO_LEVELS info_level_id, LPVOID file_information)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return GetFileAttributesExW(file_name, info_level_id, file_information);
}

BOOL mock_GetFileAttributesExW(const char *file, const int line, const char *func, LPCWSTR file_name,
                               GET_FILEEX_INFO_LEVELS info_level_id, LPVOID file_information)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->GetFileAttributesExW(file, line, func, file_name, info_level_id, file_information);
    }
    else
    {
        mock_ret = delegate_real_GetFileAttributesExW(file, line, func, file_name, info_level_id, file_information);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > GetFileAttributesExW %ls, %d, 0x%p", file_name, (int)info_level_id, file_information);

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
