#ifndef _MOCK_SYS_STATVFS_H
#define _MOCK_SYS_STATVFS_H

#ifndef _WIN32

    /* override 経由の場合、libc のヘッダーは include_override 側で取り込み済みである */
    #ifndef _IN_OVERRIDE_HEADER_SYS_STATVFS_H
        #include <sys/statvfs.h>
    #endif

    #ifdef __cplusplus
extern "C"
{
    #endif

    extern int mock_statvfs(const char *, const int, const char *, const char *, struct statvfs *);

    #ifdef __cplusplus
}
    #endif

    #ifdef _IN_OVERRIDE_HEADER_SYS_STATVFS_H

        /* 構造体名 (struct statvfs) を置き換えないよう、引数を取る形で定義する。 */
        #define statvfs(path, buf) mock_statvfs(__FILE__, __LINE__, __func__, path, buf)

    #else // _IN_OVERRIDE_HEADER_SYS_STATVFS_H

        #include <gmock/gmock.h>

extern int delegate_real_statvfs(const char *, const int, const char *, const char *, struct statvfs *);

class Mock_sys_statvfs
{
  public:
    MOCK_METHOD(int, statvfs, (const char *, const int, const char *, const char *, struct statvfs *));

    Mock_sys_statvfs();
    virtual ~Mock_sys_statvfs();
};

extern Mock_sys_statvfs *_mock_sys_statvfs;

    #endif // _IN_OVERRIDE_HEADER_SYS_STATVFS_H

#endif // _WIN32

#endif // _MOCK_SYS_STATVFS_H
