#ifdef _WIN32

    #include <mock_userenv.h>
    #include <test_com.h>

    #pragma comment(lib, "Userenv.lib")

using namespace testing;

BOOL delegate_real_CreateEnvironmentBlock(const char *file, const int line, const char *func, LPVOID *environment,
                                          HANDLE token, BOOL inherit)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return CreateEnvironmentBlock(environment, token, inherit);
}

BOOL mock_CreateEnvironmentBlock(const char *file, const int line, const char *func, LPVOID *environment, HANDLE token,
                                 BOOL inherit)
{
    BOOL mock_ret;

    if (_mock_userenv != nullptr)
    {
        mock_ret = _mock_userenv->CreateEnvironmentBlock(file, line, func, environment, token, inherit);
    }
    else
    {
        mock_ret = delegate_real_CreateEnvironmentBlock(file, line, func, environment, token, inherit);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > CreateEnvironmentBlock 0x%p, %d", (void *)token, (int)inherit);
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
