#ifdef _WIN32

    #include <mock_ntsecapi.h>
    #include <mock_instance.h>
    #include <test_com.h>

    #pragma comment(lib, "Advapi32.lib")

using namespace testing;

ULONG delegate_real_LsaNtStatusToWinError(const char *file, const int line, const char *func, NTSTATUS status)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return LsaNtStatusToWinError(status);
}

ULONG mock_LsaNtStatusToWinError(const char *file, const int line, const char *func, NTSTATUS status)
{
    ULONG mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_ntsecapi); mock_call)
    {
        mock_ret = mock_call->LsaNtStatusToWinError(file, line, func, status);
    }
    else
    {
        mock_ret = delegate_real_LsaNtStatusToWinError(file, line, func, status);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > LsaNtStatusToWinError 0x%08lx", (unsigned long)status);

        if (getTraceLevel() >= TRACE_DETAIL)
        {
            printf(" from %s:%d -> %lu\n", file, line, (unsigned long)mock_ret);
        }
        else
        {
            printf("\n");
        }
    }

    return mock_ret;
}

#endif // _WIN32
