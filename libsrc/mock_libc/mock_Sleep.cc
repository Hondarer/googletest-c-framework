#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

void delegate_real_Sleep(const char *file, const int line, const char *func, DWORD milliseconds)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    Sleep(milliseconds);
}

void mock_Sleep(const char *file, const int line, const char *func, DWORD milliseconds)
{
    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_call->Sleep(file, line, func, milliseconds);
    }
    else
    {
        delegate_real_Sleep(file, line, func, milliseconds);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > Sleep %lu", milliseconds);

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
