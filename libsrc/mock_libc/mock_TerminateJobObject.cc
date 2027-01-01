#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

BOOL delegate_real_TerminateJobObject(const char *file, const int line, const char *func, HANDLE job, UINT exit_code)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return TerminateJobObject(job, exit_code);
}

BOOL mock_TerminateJobObject(const char *file, const int line, const char *func, HANDLE job, UINT exit_code)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->TerminateJobObject(file, line, func, job, exit_code);
    }
    else
    {
        mock_ret = delegate_real_TerminateJobObject(file, line, func, job, exit_code);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > TerminateJobObject 0x%p, %u", (void *)job, exit_code);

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
