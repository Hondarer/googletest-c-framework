#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

BOOL delegate_real_GenerateConsoleCtrlEvent(const char *file, const int line, const char *func, DWORD ctrl_event,
                                            DWORD process_group_id)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return GenerateConsoleCtrlEvent(ctrl_event, process_group_id);
}

BOOL mock_GenerateConsoleCtrlEvent(const char *file, const int line, const char *func, DWORD ctrl_event,
                                   DWORD process_group_id)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->GenerateConsoleCtrlEvent(file, line, func, ctrl_event, process_group_id);
    }
    else
    {
        mock_ret = delegate_real_GenerateConsoleCtrlEvent(file, line, func, ctrl_event, process_group_id);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > GenerateConsoleCtrlEvent %lu, %lu", ctrl_event, process_group_id);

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
