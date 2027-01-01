#include <test_com.h>
#include <mock_instance.h>
#include <mock_termios.h>

#ifndef _WIN32

using namespace testing;

int delegate_real_tcsetattr(const char *file, const int line, const char *func, int fd, int optional_actions,
                            const struct termios *termios_p)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return tcsetattr(fd, optional_actions, termios_p);
}

int mock_tcsetattr(const char *file, const int line, const char *func, int fd, int optional_actions,
                   const struct termios *termios_p)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_termios); mock_call)
    {
        mock_ret = mock_call->tcsetattr(file, line, func, fd, optional_actions, termios_p);
    }
    else
    {
        mock_ret = delegate_real_tcsetattr(file, line, func, fd, optional_actions, termios_p);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > tcsetattr %d", fd);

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
