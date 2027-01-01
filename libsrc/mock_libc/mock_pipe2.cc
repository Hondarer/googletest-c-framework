#include <test_com.h>
#include <mock_instance.h>
#include <mock_unistd.h>

#ifndef _WIN32

int delegate_real_pipe2(const char *file, const int line, const char *func, int pipefd[2], int flags)
{
    (void)file;
    (void)line;
    (void)func;

    return pipe2(pipefd, flags);
}

int mock_pipe2(const char *file, const int line, const char *func, int pipefd[2], int flags)
{
    return TESTFW_MOCK_DISPATCH(_mock_unistd, pipe2(file, line, func, pipefd, flags),
                                delegate_real_pipe2(file, line, func, pipefd, flags));
}

#endif // _WIN32
