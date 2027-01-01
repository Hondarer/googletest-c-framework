#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

BOOL delegate_real_ReportEventW(const char *file, const int line, const char *func, HANDLE event_log, WORD type,
                                WORD category, DWORD event_id, PSID user_sid, WORD string_count, DWORD data_size,
                                LPCWSTR *strings, LPVOID raw_data)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return ReportEventW(event_log, type, category, event_id, user_sid, string_count, data_size, strings, raw_data);
}

BOOL mock_ReportEventW(const char *file, const int line, const char *func, HANDLE event_log, WORD type, WORD category,
                       DWORD event_id, PSID user_sid, WORD string_count, DWORD data_size, LPCWSTR *strings,
                       LPVOID raw_data)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->ReportEventW(file, line, func, event_log, type, category, event_id, user_sid,
                                           string_count, data_size, strings, raw_data);
    }
    else
    {
        mock_ret = delegate_real_ReportEventW(file, line, func, event_log, type, category, event_id, user_sid,
                                              string_count, data_size, strings, raw_data);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > ReportEventW 0x%p, %u, 0x%lx, 0x%p", (void *)event_log, (unsigned int)type, event_id, user_sid);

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
