#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

void delegate_real_RaiseFailFastException(const char *file, const int line, const char *func,
                                          PEXCEPTION_RECORD exception_record, PCONTEXT context_record, DWORD flags)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    RaiseFailFastException(exception_record, context_record, flags);
}

void mock_RaiseFailFastException(const char *file, const int line, const char *func, PEXCEPTION_RECORD exception_record,
                                 PCONTEXT context_record, DWORD flags)
{
    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_call->RaiseFailFastException(file, line, func, exception_record, context_record, flags);
    }
    else
    {
        delegate_real_RaiseFailFastException(file, line, func, exception_record, context_record, flags);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > RaiseFailFastException 0x%p, 0x%p, %lu", (void *)exception_record, (void *)context_record,
               (unsigned long)flags);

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
