#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

BOOL delegate_real_RevertToSelf(const char *file, const int line, const char *func)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return RevertToSelf();
}

BOOL mock_RevertToSelf(const char *file, const int line, const char *func)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->RevertToSelf(file, line, func);
    }
    else
    {
        mock_ret = delegate_real_RevertToSelf(file, line, func);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > RevertToSelf");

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
