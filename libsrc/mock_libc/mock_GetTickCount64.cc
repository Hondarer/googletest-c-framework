#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

ULONGLONG delegate_fake_GetTickCount64(const char *file, const int line, const char *func)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return 0;
}

ULONGLONG delegate_real_GetTickCount64(const char *file, const int line, const char *func)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return GetTickCount64();
}

ULONGLONG mock_GetTickCount64(const char *file, const int line, const char *func)
{
    ULONGLONG mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->GetTickCount64(file, line, func);
    }
    else
    {
        mock_ret = delegate_real_GetTickCount64(file, line, func);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > GetTickCount64");

        if (getTraceLevel() >= TRACE_DETAIL)
        {
            printf(" from %s:%d -> %llu\n", file, line, (unsigned long long)mock_ret);
        }
        else
        {
            printf("\n");
        }
    }

    return mock_ret;
}

#endif // _WIN32
