#ifdef _WIN32

    #include <mock_userenv.h>
    #include <test_com.h>

    #pragma comment(lib, "Userenv.lib")

using namespace testing;

BOOL delegate_real_DestroyEnvironmentBlock(const char *file, const int line, const char *func, LPVOID environment)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return DestroyEnvironmentBlock(environment);
}

BOOL mock_DestroyEnvironmentBlock(const char *file, const int line, const char *func, LPVOID environment)
{
    BOOL mock_ret;

    if (_mock_userenv != nullptr)
    {
        mock_ret = _mock_userenv->DestroyEnvironmentBlock(file, line, func, environment);
    }
    else
    {
        mock_ret = delegate_real_DestroyEnvironmentBlock(file, line, func, environment);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > DestroyEnvironmentBlock 0x%p", (void *)environment);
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
