#ifndef _MOCK_GRP_H
#define _MOCK_GRP_H

#ifndef _WIN32

    /* override 経由の場合、libc のヘッダーは include_override 側で取り込み済みである */
    #ifndef _IN_OVERRIDE_HEADER_GRP_H
        #include <grp.h>
        #include <sys/types.h>
    #endif

    #ifdef __cplusplus
extern "C"
{
    #endif

    extern int mock_getgrnam_r(const char *, const int, const char *, const char *, struct group *, char *, size_t,
                               struct group **);
    extern int mock_getgrgid_r(const char *, const int, const char *, gid_t, struct group *, char *, size_t,
                               struct group **);
    extern int mock_getgrouplist(const char *, const int, const char *, const char *, gid_t, gid_t *, int *);
    extern int mock_setgroups(const char *, const int, const char *, size_t, const gid_t *);

    #ifdef __cplusplus
}
    #endif

    #ifdef _IN_OVERRIDE_HEADER_GRP_H

        #define getgrnam_r(name, grp, buf, buflen, result) \
            mock_getgrnam_r(__FILE__, __LINE__, __func__, name, grp, buf, buflen, result)
        #define getgrgid_r(gid, grp, buf, buflen, result) \
            mock_getgrgid_r(__FILE__, __LINE__, __func__, gid, grp, buf, buflen, result)
        #define getgrouplist(user, group, groups, ngroups) \
            mock_getgrouplist(__FILE__, __LINE__, __func__, user, group, groups, ngroups)
        #define setgroups(size, list) mock_setgroups(__FILE__, __LINE__, __func__, size, list)

    #else // _IN_OVERRIDE_HEADER_GRP_H

        #include <gmock/gmock.h>

extern int delegate_real_getgrnam_r(const char *, const int, const char *, const char *, struct group *, char *, size_t,
                                    struct group **);
extern int delegate_real_getgrgid_r(const char *, const int, const char *, gid_t, struct group *, char *, size_t,
                                    struct group **);
extern int delegate_real_getgrouplist(const char *, const int, const char *, const char *, gid_t, gid_t *, int *);
extern int delegate_real_setgroups(const char *, const int, const char *, size_t, const gid_t *);

class Mock_grp
{
  public:
    MOCK_METHOD(int, getgrnam_r,
                (const char *, const int, const char *, const char *, struct group *, char *, size_t, struct group **));
    MOCK_METHOD(int, getgrgid_r,
                (const char *, const int, const char *, gid_t, struct group *, char *, size_t, struct group **));
    MOCK_METHOD(int, getgrouplist, (const char *, const int, const char *, const char *, gid_t, gid_t *, int *));
    MOCK_METHOD(int, setgroups, (const char *, const int, const char *, size_t, const gid_t *));

    Mock_grp();
    virtual ~Mock_grp();
};

extern Mock_grp *_mock_grp;

    #endif // _IN_OVERRIDE_HEADER_GRP_H

#endif // _WIN32

#endif // _MOCK_GRP_H
