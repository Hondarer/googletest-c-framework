#include <test_com.h>
#include <mock_instance.h>
#include <mock_pwd.h>

#ifndef _WIN32

int delegate_real_getpwnam_r(const char *file, const int line, const char *func, const char *name, struct passwd *pwd,
                             char *buf, size_t buflen, struct passwd **result)
{
    (void)file;
    (void)line;
    (void)func;

    return getpwnam_r(name, pwd, buf, buflen, result);
}

int mock_getpwnam_r(const char *file, const int line, const char *func, const char *name, struct passwd *pwd, char *buf,
                    size_t buflen, struct passwd **result)
{
    return TESTFW_MOCK_DISPATCH(_mock_pwd, getpwnam_r(file, line, func, name, pwd, buf, buflen, result),
                                delegate_real_getpwnam_r(file, line, func, name, pwd, buf, buflen, result));
}

#endif // _WIN32
