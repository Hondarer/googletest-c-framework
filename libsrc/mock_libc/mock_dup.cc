#include <test_com.h>
#include <mock_instance.h>
#include <mock_unistd.h>

using namespace testing;

#ifndef _WIN32

int delegate_real_dup(const char *file, const int line, const char *func, int fd)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return dup(fd);
}

int mock_dup(const char *file, const int line, const char *func, int fd)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_unistd); mock_call)
    {
        mock_ret = mock_call->dup(file, line, func, fd);
    }
    else
    {
        mock_ret = delegate_real_dup(file, line, func, fd);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > dup %d", fd);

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

#else // _WIN32

int delegate_real__dup(const char *file, const int line, const char *func, int fd)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return _dup(fd);
}

int mock__dup(const char *file, const int line, const char *func, int fd)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_unistd); mock_call)
    {
        mock_ret = mock_call->_dup(file, line, func, fd);
    }
    else
    {
        mock_ret = delegate_real__dup(file, line, func, fd);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > _dup %d", fd);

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
