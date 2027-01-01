#ifdef _WIN32

    #include <test_com.h>
    #include <mock_instance.h>
    #include <mock_time.h>

    #include <string.h>
    #include <errno.h>

using namespace testing;

errno_t delegate_fake_ctime_s(const char *file, const int line, const char *func, char *buf, size_t size,
                              const time_t *timep)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;
    (void)timep;

    if (buf == nullptr || size < 26)
    {
        return EINVAL;
    }

    return strcpy_s(buf, size, "Thu Jan  1 00:00:00 1970\n");
}

errno_t delegate_real_ctime_s(const char *file, const int line, const char *func, char *buf, size_t size,
                              const time_t *timep)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return ctime_s(buf, size, timep);
}

errno_t mock_ctime_s(const char *file, const int line, const char *func, char *buf, size_t size, const time_t *timep)
{
    errno_t mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_time); mock_call)
    {
        mock_ret = mock_call->ctime_s(file, line, func, buf, size, timep);
    }
    else
    {
        mock_ret = delegate_real_ctime_s(file, line, func, buf, size, timep);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > ctime_s 0x%p, %zu, 0x%p", (void *)buf, size, (const void *)timep);

        if (getTraceLevel() >= TRACE_DETAIL)
        {
            if (mock_ret != 0 || buf == nullptr)
            {
                printf(" from %s:%d -> %d\n", file, line, (int)mock_ret);
            }
            else
            {
                printf(" from %s:%d -> %.24s\n", file, line, buf);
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
