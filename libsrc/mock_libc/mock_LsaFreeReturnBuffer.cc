#ifdef _WIN32

    #include <mock_ntsecapi.h>
    #include <mock_instance.h>
    #include <test_com.h>

    #pragma comment(lib, "Secur32.lib")

using namespace testing;

NTSTATUS delegate_real_LsaFreeReturnBuffer(const char *file, const int line, const char *func, PVOID buffer)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return LsaFreeReturnBuffer(buffer);
}

NTSTATUS mock_LsaFreeReturnBuffer(const char *file, const int line, const char *func, PVOID buffer)
{
    NTSTATUS mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_ntsecapi); mock_call)
    {
        mock_ret = mock_call->LsaFreeReturnBuffer(file, line, func, buffer);
    }
    else
    {
        mock_ret = delegate_real_LsaFreeReturnBuffer(file, line, func, buffer);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > LsaFreeReturnBuffer 0x%p", (void *)buffer);

        if (getTraceLevel() >= TRACE_DETAIL)
        {
            printf(" from %s:%d -> 0x%08lx\n", file, line, (unsigned long)mock_ret);
        }
        else
        {
            printf("\n");
        }
    }

    return mock_ret;
}

#endif // _WIN32
