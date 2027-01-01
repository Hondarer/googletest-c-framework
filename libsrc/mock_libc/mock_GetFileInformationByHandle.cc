#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

BOOL delegate_real_GetFileInformationByHandle(const char *file, const int line, const char *func, HANDLE file_handle,
                                              LPBY_HANDLE_FILE_INFORMATION file_information)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return GetFileInformationByHandle(file_handle, file_information);
}

BOOL mock_GetFileInformationByHandle(const char *file, const int line, const char *func, HANDLE file_handle,
                                     LPBY_HANDLE_FILE_INFORMATION file_information)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->GetFileInformationByHandle(file, line, func, file_handle, file_information);
    }
    else
    {
        mock_ret = delegate_real_GetFileInformationByHandle(file, line, func, file_handle, file_information);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > GetFileInformationByHandle 0x%p, 0x%p", (void *)file_handle, (void *)file_information);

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
