#include <test_com.h>
#include <mock_instance.h>
#include <mock_unistd.h>

#ifndef _WIN32

int delegate_real_setresuid(const char *file, const int line, const char *func, uid_t ruid, uid_t euid, uid_t suid)
{
    (void)file;
    (void)line;
    (void)func;

    return setresuid(ruid, euid, suid);
}

int mock_setresuid(const char *file, const int line, const char *func, uid_t ruid, uid_t euid, uid_t suid)
{
    return TESTFW_MOCK_DISPATCH(_mock_unistd, setresuid(file, line, func, ruid, euid, suid),
                                delegate_real_setresuid(file, line, func, ruid, euid, suid));
}

#endif // _WIN32
