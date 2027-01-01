#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

    #include <string.h>

using namespace testing;

void delegate_fake_GetSystemTimePreciseAsFileTime(const char *file, const int line, const char *func,
                                                  LPFILETIME file_time)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    if (file_time != nullptr)
    {
        memset(file_time, 0, sizeof(*file_time));
    }
}

void delegate_real_GetSystemTimePreciseAsFileTime(const char *file, const int line, const char *func,
                                                  LPFILETIME file_time)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    GetSystemTimePreciseAsFileTime(file_time);
}

void mock_GetSystemTimePreciseAsFileTime(const char *file, const int line, const char *func, LPFILETIME file_time)
{
    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_call->GetSystemTimePreciseAsFileTime(file, line, func, file_time);
    }
    else
    {
        delegate_real_GetSystemTimePreciseAsFileTime(file, line, func, file_time);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > GetSystemTimePreciseAsFileTime 0x%p", (void *)file_time);

        if (getTraceLevel() >= TRACE_DETAIL)
        {
            if (file_time == nullptr)
            {
                printf(" from %s:%d -> NULL\n", file, line);
            }
            else
            {
                printf(" from %s:%d -> %lu, %lu\n", file, line, (unsigned long)file_time->dwHighDateTime,
                       (unsigned long)file_time->dwLowDateTime);
            }
        }
        else
        {
            printf("\n");
        }
    }
}

#endif // _WIN32
