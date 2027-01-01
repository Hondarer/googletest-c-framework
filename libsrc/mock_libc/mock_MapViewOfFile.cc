#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

LPVOID delegate_real_MapViewOfFile(const char *file, const int line, const char *func, HANDLE mapping, DWORD access,
                                   DWORD offset_high, DWORD offset_low, SIZE_T bytes)
{
    (void)file;
    (void)line;
    (void)func;

    return MapViewOfFile(mapping, access, offset_high, offset_low, bytes);
}

LPVOID mock_MapViewOfFile(const char *file, const int line, const char *func, HANDLE mapping, DWORD access,
                          DWORD offset_high, DWORD offset_low, SIZE_T bytes)
{
    LPVOID mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->MapViewOfFile(file, line, func, mapping, access, offset_high, offset_low, bytes);
    }
    else
    {
        mock_ret = delegate_real_MapViewOfFile(file, line, func, mapping, access, offset_high, offset_low, bytes);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > MapViewOfFile 0x%p, %lu, %lu, %lu, %llu", (void *)mapping, access, offset_high, offset_low,
               (unsigned long long)bytes);

        if (getTraceLevel() >= TRACE_DETAIL)
        {
            printf(" from %s:%d -> 0x%p\n", file, line, mock_ret);
        }
        else
        {
            printf("\n");
        }
    }

    return mock_ret;
}

#endif // _WIN32
