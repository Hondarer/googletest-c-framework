#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

BOOL delegate_real_AssignProcessToJobObject(const char *file, const int line, const char *func, HANDLE job,
                                            HANDLE process)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return AssignProcessToJobObject(job, process);
}

BOOL mock_AssignProcessToJobObject(const char *file, const int line, const char *func, HANDLE job, HANDLE process)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->AssignProcessToJobObject(file, line, func, job, process);
    }
    else
    {
        mock_ret = delegate_real_AssignProcessToJobObject(file, line, func, job, process);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > AssignProcessToJobObject 0x%p, 0x%p", (void *)job, (void *)process);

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
