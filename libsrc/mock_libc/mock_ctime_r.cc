#ifndef _WIN32

    #include <test_com.h>
    #include <mock_instance.h>
    #include <mock_time.h>

    #include <string.h>

using namespace testing;

char *delegate_fake_ctime_r(const char *file, const int line, const char *func, const time_t *timep, char *buf)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;
    (void)timep;

    if (buf == nullptr)
    {
        return nullptr;
    }

    strcpy(buf, "Thu Jan  1 00:00:00 1970\n");

    return buf;
}

char *delegate_real_ctime_r(const char *file, const int line, const char *func, const time_t *timep, char *buf)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return ctime_r(timep, buf);
}

char *mock_ctime_r(const char *file, const int line, const char *func, const time_t *timep, char *buf)
{
    char *mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_time); mock_call)
    {
        mock_ret = mock_call->ctime_r(file, line, func, timep, buf);
    }
    else
    {
        mock_ret = delegate_real_ctime_r(file, line, func, timep, buf);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > ctime_r 0x%p, 0x%p", (const void *)timep, (void *)buf);

        if (getTraceLevel() >= TRACE_DETAIL)
        {
            if (mock_ret == nullptr)
            {
                printf(" from %s:%d -> NULL\n", file, line);
            }
            else
            {
                printf(" from %s:%d -> %.24s\n", file, line, mock_ret);
            }
        }
        else
        {
            printf("\n");
        }
    }

    return mock_ret;
}

#endif // _WIN32
