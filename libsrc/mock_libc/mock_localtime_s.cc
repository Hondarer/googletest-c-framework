#ifdef _WIN32

    #include <test_com.h>
    #include <mock_instance.h>
    #include <mock_time.h>

    #include <string.h>

using namespace testing;

errno_t delegate_fake_localtime_s(const char *file, const int line, const char *func, struct tm *local_tm,
                                  const time_t *timep)
{
    (void)file;
    (void)line;
    (void)func;
    (void)timep;

    if (local_tm == nullptr)
    {
        return EINVAL;
    }

    memset(local_tm, 0, sizeof(*local_tm));

    return 0;
}

errno_t delegate_real_localtime_s(const char *file, const int line, const char *func, struct tm *local_tm,
                                  const time_t *timep)
{
    (void)file;
    (void)line;
    (void)func;

    return localtime_s(local_tm, timep);
}

errno_t mock_localtime_s(const char *file, const int line, const char *func, struct tm *local_tm, const time_t *timep)
{
    errno_t mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_time); mock_call)
    {
        mock_ret = mock_call->localtime_s(file, line, func, local_tm, timep);
    }
    else
    {
        mock_ret = delegate_real_localtime_s(file, line, func, local_tm, timep);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > localtime_s 0x%p, 0x%p", (void *)local_tm, (const void *)timep);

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
