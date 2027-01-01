#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

BOOL delegate_real_GetDiskFreeSpaceExW(const char *file, const int line, const char *func, LPCWSTR directory_name,
                                       PULARGE_INTEGER free_bytes_available, PULARGE_INTEGER total_bytes,
                                       PULARGE_INTEGER total_free_bytes)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return GetDiskFreeSpaceExW(directory_name, free_bytes_available, total_bytes, total_free_bytes);
}

BOOL mock_GetDiskFreeSpaceExW(const char *file, const int line, const char *func, LPCWSTR directory_name,
                              PULARGE_INTEGER free_bytes_available, PULARGE_INTEGER total_bytes,
                              PULARGE_INTEGER total_free_bytes)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->GetDiskFreeSpaceExW(file, line, func, directory_name, free_bytes_available, total_bytes,
                                                  total_free_bytes);
    }
    else
    {
        mock_ret = delegate_real_GetDiskFreeSpaceExW(file, line, func, directory_name, free_bytes_available,
                                                     total_bytes, total_free_bytes);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > GetDiskFreeSpaceExW %ls, 0x%p, 0x%p, 0x%p", directory_name, (void *)free_bytes_available,
               (void *)total_bytes, (void *)total_free_bytes);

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
