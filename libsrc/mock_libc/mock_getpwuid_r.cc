#include <test_com.h>
#include <mock_instance.h>
#include <mock_pwd.h>

#ifndef _WIN32

int delegate_real_getpwuid_r(const char *file, const int line, const char *func, uid_t uid, struct passwd *pwd,
                             char *buf, size_t buflen, struct passwd **result)
{
    (void)file;
    (void)line;
    (void)func;

    return getpwuid_r(uid, pwd, buf, buflen, result);
}

int mock_getpwuid_r(const char *file, const int line, const char *func, uid_t uid, struct passwd *pwd, char *buf,
                    size_t buflen, struct passwd **result)
{
    return TESTFW_MOCK_DISPATCH(_mock_pwd, getpwuid_r(file, line, func, uid, pwd, buf, buflen, result),
                                delegate_real_getpwuid_r(file, line, func, uid, pwd, buf, buflen, result));
}

#endif // _WIN32
