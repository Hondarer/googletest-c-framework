#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

BOOL delegate_real_SetEvent(const char *file, const int line, const char *func, HANDLE event)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return SetEvent(event);
}

BOOL mock_SetEvent(const char *file, const int line, const char *func, HANDLE event)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->SetEvent(file, line, func, event);
    }
    else
    {
        mock_ret = delegate_real_SetEvent(file, line, func, event);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > SetEvent 0x%p", (void *)event);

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
