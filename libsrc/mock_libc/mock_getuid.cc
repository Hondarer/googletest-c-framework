#include <test_com.h>
#include <mock_instance.h>
#include <mock_unistd.h>

#ifndef _WIN32

uid_t delegate_real_getuid(const char *file, const int line, const char *func)
{
    (void)file;
    (void)line;
    (void)func;
    return getuid();
}

uid_t mock_getuid(const char *file, const int line, const char *func)
{
    return TESTFW_MOCK_DISPATCH(_mock_unistd, getuid(file, line, func),
                                delegate_real_getuid(file, line, func));
}

#endif // _WIN32
