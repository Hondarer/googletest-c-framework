#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

    /*
     * mincore.lib は kernel32.lib と同じ名前の関数も持つため、kernel32.lib を先に指定する。
     * see: https://learn.microsoft.com/en-us/windows/win32/api/realtimeapiset/nf-realtimeapiset-queryunbiasedinterrupttimeprecise
     */
    #pragma comment(lib, "kernel32.lib")
    #pragma comment(lib, "mincore.lib")

using namespace testing;

void delegate_fake_QueryUnbiasedInterruptTimePrecise(const char *file, const int line, const char *func,
                                                     PULONGLONG interrupt_time)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    if (interrupt_time != nullptr)
    {
        *interrupt_time = 0U;
    }
}

void delegate_real_QueryUnbiasedInterruptTimePrecise(const char *file, const int line, const char *func,
                                                     PULONGLONG interrupt_time)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    QueryUnbiasedInterruptTimePrecise(interrupt_time);
}

void mock_QueryUnbiasedInterruptTimePrecise(const char *file, const int line, const char *func,
                                            PULONGLONG interrupt_time)
{
    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_call->QueryUnbiasedInterruptTimePrecise(file, line, func, interrupt_time);
    }
    else
    {
        delegate_real_QueryUnbiasedInterruptTimePrecise(file, line, func, interrupt_time);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > QueryUnbiasedInterruptTimePrecise 0x%p", (void *)interrupt_time);

        if (getTraceLevel() >= TRACE_DETAIL)
        {
            if (interrupt_time == nullptr)
            {
                printf(" from %s:%d -> NULL\n", file, line);
            }
            else
            {
                printf(" from %s:%d -> %llu\n", file, line, (unsigned long long)*interrupt_time);
            }
        }
        else
        {
            printf("\n");
        }
    }
}

#endif // _WIN32
