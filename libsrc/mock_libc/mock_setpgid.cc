#include <test_com.h>
#include <mock_unistd.h>

#ifndef _WIN32

int delegate_real_setpgid(const char *file, const int line, const char *func, pid_t pid, pid_t pgid)
{
    (void)file;
    (void)line;
    (void)func;
    return setpgid(pid, pgid);
}

int mock_setpgid(const char *file, const int line, const char *func, pid_t pid, pid_t pgid)
{
    return (_mock_unistd != nullptr) ? _mock_unistd->setpgid(file, line, func, pid, pgid)
                                     : delegate_real_setpgid(file, line, func, pid, pgid);
}

#endif // _WIN32
