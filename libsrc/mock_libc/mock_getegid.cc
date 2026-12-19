#include <test_com.h>
#include <mock_instance.h>
#include <mock_unistd.h>

#ifndef _WIN32

gid_t delegate_real_getegid(const char *file, const int line, const char *func)
{
    (void)file;
    (void)line;
    (void)func;
    return getegid();
}

gid_t mock_getegid(const char *file, const int line, const char *func)
{
    return TESTFW_MOCK_DISPATCH(_mock_unistd, getegid(file, line, func),
                                delegate_real_getegid(file, line, func));
}

#endif // _WIN32
