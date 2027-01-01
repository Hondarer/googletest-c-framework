#ifdef _WIN32

    #include <mock_wtsapi32.h>
    #include <mock_instance.h>
    #include <test_com.h>

    #pragma comment(lib, "Wtsapi32.lib")

using namespace testing;

void delegate_real_WTSFreeMemory(const char *file, const int line, const char *func, PVOID memory)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    WTSFreeMemory(memory);
}

void mock_WTSFreeMemory(const char *file, const int line, const char *func, PVOID memory)
{
    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_wtsapi32); mock_call)
    {
        mock_call->WTSFreeMemory(file, line, func, memory);
    }
    else
    {
        delegate_real_WTSFreeMemory(file, line, func, memory);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > WTSFreeMemory 0x%p", (void *)memory);

        if (getTraceLevel() >= TRACE_DETAIL)
        {
            printf(" from %s:%d\n", file, line);
        }
        else
        {
            printf("\n");
        }
    }
}

#endif // _WIN32
