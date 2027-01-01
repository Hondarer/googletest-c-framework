#include <test_com.h>
#include <mock_instance.h>
#include <mock_grp.h>

#ifndef _WIN32

int delegate_real_getgrouplist(const char *file, const int line, const char *func, const char *user, gid_t group,
                               gid_t *groups, int *ngroups)
{
    (void)file;
    (void)line;
    (void)func;

    return getgrouplist(user, group, groups, ngroups);
}

int mock_getgrouplist(const char *file, const int line, const char *func, const char *user, gid_t group, gid_t *groups,
                      int *ngroups)
{
    return TESTFW_MOCK_DISPATCH(_mock_grp, getgrouplist(file, line, func, user, group, groups, ngroups),
                                delegate_real_getgrouplist(file, line, func, user, group, groups, ngroups));
}

#endif // _WIN32
