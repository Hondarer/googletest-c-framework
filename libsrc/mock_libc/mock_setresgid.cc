#include <test_com.h>
#include <mock_instance.h>
#include <mock_unistd.h>

#ifndef _WIN32

int delegate_real_setresgid(const char *file, const int line, const char *func, gid_t rgid, gid_t egid, gid_t sgid)
{
    (void)file;
    (void)line;
    (void)func;

    return setresgid(rgid, egid, sgid);
}

int mock_setresgid(const char *file, const int line, const char *func, gid_t rgid, gid_t egid, gid_t sgid)
{
    return TESTFW_MOCK_DISPATCH(_mock_unistd, setresgid(file, line, func, rgid, egid, sgid),
                                delegate_real_setresgid(file, line, func, rgid, egid, sgid));
}

#endif // _WIN32
