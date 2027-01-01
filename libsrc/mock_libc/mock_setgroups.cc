#include <test_com.h>
#include <mock_instance.h>
#include <mock_grp.h>

#ifndef _WIN32

int delegate_real_setgroups(const char *file, const int line, const char *func, size_t size, const gid_t *list)
{
    (void)file;
    (void)line;
    (void)func;

    return setgroups(size, list);
}

int mock_setgroups(const char *file, const int line, const char *func, size_t size, const gid_t *list)
{
    return TESTFW_MOCK_DISPATCH(_mock_grp, setgroups(file, line, func, size, list),
                                delegate_real_setgroups(file, line, func, size, list));
}

#endif // _WIN32
