#ifndef _MOCK_PWD_H
#define _MOCK_PWD_H

#ifndef _WIN32

    /* override 経由の場合、libc のヘッダーは include_override 側で取り込み済みである */
    #ifndef _IN_OVERRIDE_HEADER_PWD_H
        #include <pwd.h>
        #include <sys/types.h>
    #endif

    #ifdef __cplusplus
extern "C"
{
    #endif

    extern int mock_getpwnam_r(const char *, const int, const char *, const char *, struct passwd *, char *, size_t,
                               struct passwd **);
    extern int mock_getpwuid_r(const char *, const int, const char *, uid_t, struct passwd *, char *, size_t,
                               struct passwd **);

    #ifdef __cplusplus
}
    #endif

    #ifdef _IN_OVERRIDE_HEADER_PWD_H

        #define getpwnam_r(name, pwd, buf, buflen, result) \
            mock_getpwnam_r(__FILE__, __LINE__, __func__, name, pwd, buf, buflen, result)
        #define getpwuid_r(uid, pwd, buf, buflen, result) \
            mock_getpwuid_r(__FILE__, __LINE__, __func__, uid, pwd, buf, buflen, result)

    #else // _IN_OVERRIDE_HEADER_PWD_H

        #include <gmock/gmock.h>

extern int delegate_real_getpwnam_r(const char *, const int, const char *, const char *, struct passwd *, char *,
                                    size_t, struct passwd **);
extern int delegate_real_getpwuid_r(const char *, const int, const char *, uid_t, struct passwd *, char *, size_t,
                                    struct passwd **);

class Mock_pwd
{
  public:
    MOCK_METHOD(int, getpwnam_r,
                (const char *, const int, const char *, const char *, struct passwd *, char *, size_t,
                 struct passwd **));
    MOCK_METHOD(int, getpwuid_r,
                (const char *, const int, const char *, uid_t, struct passwd *, char *, size_t, struct passwd **));

    Mock_pwd();
    virtual ~Mock_pwd();
};

extern Mock_pwd *_mock_pwd;

    #endif // _IN_OVERRIDE_HEADER_PWD_H

#endif // _WIN32

#endif // _MOCK_PWD_H
