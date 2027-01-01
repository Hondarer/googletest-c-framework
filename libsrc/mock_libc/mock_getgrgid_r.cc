#include <test_com.h>
#include <mock_instance.h>
#include <mock_grp.h>

#ifndef _WIN32

int delegate_real_getgrgid_r(const char *file, const int line, const char *func, gid_t gid, struct group *grp,
                             char *buf, size_t buflen, struct group **result)
{
    (void)file;
    (void)line;
    (void)func;

    return getgrgid_r(gid, grp, buf, buflen, result);
}

int mock_getgrgid_r(const char *file, const int line, const char *func, gid_t gid, struct group *grp, char *buf,
                    size_t buflen, struct group **result)
{
    return TESTFW_MOCK_DISPATCH(_mock_grp, getgrgid_r(file, line, func, gid, grp, buf, buflen, result),
                                delegate_real_getgrgid_r(file, line, func, gid, grp, buf, buflen, result));
}

#endif // _WIN32
