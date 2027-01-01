#include <test_com.h>
#include <mock_instance.h>
#include <mock_unistd.h>

using namespace testing;

#ifndef _WIN32

off_t delegate_real_lseek(const char *file, const int line, const char *func, int fd, off_t offset, int whence)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return lseek(fd, offset, whence);
}

off_t mock_lseek(const char *file, const int line, const char *func, int fd, off_t offset, int whence)
{
    off_t mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_unistd); mock_call)
    {
        mock_ret = mock_call->lseek(file, line, func, fd, offset, whence);
    }
    else
    {
        mock_ret = delegate_real_lseek(file, line, func, fd, offset, whence);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > lseek %d, %lld, %d", fd, (long long)offset, whence);

        if (getTraceLevel() >= TRACE_DETAIL)
        {
            printf(" from %s:%d -> %lld\n", file, line, (long long)mock_ret);
        }
        else
        {
            printf("\n");
        }
    }

    return mock_ret;
}

#else // _WIN32

__int64 delegate_real__lseeki64(const char *file, const int line, const char *func, int fd, __int64 offset, int whence)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return _lseeki64(fd, offset, whence);
}

__int64 mock__lseeki64(const char *file, const int line, const char *func, int fd, __int64 offset, int whence)
{
    __int64 mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_unistd); mock_call)
    {
        mock_ret = mock_call->_lseeki64(file, line, func, fd, offset, whence);
    }
    else
    {
        mock_ret = delegate_real__lseeki64(file, line, func, fd, offset, whence);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > _lseeki64 %d, %lld, %d", fd, (long long)offset, whence);

        if (getTraceLevel() >= TRACE_DETAIL)
        {
            printf(" from %s:%d -> %lld\n", file, line, (long long)mock_ret);
        }
        else
        {
            printf("\n");
        }
    }

    return mock_ret;
}

#endif // _WIN32
