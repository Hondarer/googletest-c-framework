#ifdef _WIN32

    #include <mock_windows.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

BOOL delegate_real_CreateWellKnownSid(const char *file, const int line, const char *func, WELL_KNOWN_SID_TYPE type,
                                      PSID domain_sid, PSID sid, LPDWORD sid_size)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return CreateWellKnownSid(type, domain_sid, sid, sid_size);
}

BOOL mock_CreateWellKnownSid(const char *file, const int line, const char *func, WELL_KNOWN_SID_TYPE type,
                             PSID domain_sid, PSID sid, LPDWORD sid_size)
{
    BOOL mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_windows); mock_call)
    {
        mock_ret = mock_call->CreateWellKnownSid(file, line, func, type, domain_sid, sid, sid_size);
    }
    else
    {
        mock_ret = delegate_real_CreateWellKnownSid(file, line, func, type, domain_sid, sid, sid_size);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > CreateWellKnownSid %d, 0x%p", (int)type, sid);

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
