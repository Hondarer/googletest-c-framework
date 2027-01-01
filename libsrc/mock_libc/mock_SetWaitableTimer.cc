#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

BOOL delegate_real_SetWaitableTimer(const char *file, const int line, const char *func, HANDLE timer,
                                    const LARGE_INTEGER *due_time, LONG period, PTIMERAPCROUTINE routine,
                                    LPVOID routine_arg, BOOL resume)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return SetWaitableTimer(timer, due_time, period, routine, routine_arg, resume);
}

BOOL mock_SetWaitableTimer(const char *file, const int line, const char *func, HANDLE timer,
                           const LARGE_INTEGER *due_time, LONG period, PTIMERAPCROUTINE routine, LPVOID routine_arg,
                           BOOL resume)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->SetWaitableTimer(file, line, func, timer, due_time, period, routine, routine_arg, resume);
    }
    else
    {
        mock_ret =
            delegate_real_SetWaitableTimer(file, line, func, timer, due_time, period, routine, routine_arg, resume);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > SetWaitableTimer 0x%p, %lld, %ld, %d", (void *)timer,
               (due_time != nullptr) ? (long long)due_time->QuadPart : 0LL, period, resume);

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
