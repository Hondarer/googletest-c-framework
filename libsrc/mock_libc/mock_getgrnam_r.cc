#include <test_com.h>
#include <mock_instance.h>
#include <mock_grp.h>

#ifndef _WIN32

int delegate_real_getgrnam_r(const char *file, const int line, const char *func, const char *name, struct group *grp,
                             char *buf, size_t buflen, struct group **result)
{
    (void)file;
    (void)line;
    (void)func;

    return getgrnam_r(name, grp, buf, buflen, result);
}

int mock_getgrnam_r(const char *file, const int line, const char *func, const char *name, struct group *grp, char *buf,
                    size_t buflen, struct group **result)
{
    return TESTFW_MOCK_DISPATCH(_mock_grp, getgrnam_r(file, line, func, name, grp, buf, buflen, result),
                                delegate_real_getgrnam_r(file, line, func, name, grp, buf, buflen, result));
}

#endif // _WIN32
