#ifndef _MOCK_DIRENT_H
#define _MOCK_DIRENT_H

#ifndef _WIN32

    /* override 経由の場合、libc のヘッダーは include_override 側で取り込み済みである */
    #ifndef _IN_OVERRIDE_HEADER_DIRENT_H
        #include <dirent.h>
    #endif

    #ifdef __cplusplus
extern "C"
{
    #endif

    extern DIR *mock_opendir(const char *, const int, const char *, const char *);
    extern struct dirent *mock_readdir(const char *, const int, const char *, DIR *);
    extern int mock_closedir(const char *, const int, const char *, DIR *);

    #ifdef __cplusplus
}
    #endif

    #ifdef _IN_OVERRIDE_HEADER_DIRENT_H

        #define opendir(name)  mock_opendir(__FILE__, __LINE__, __func__, name)
        #define readdir(dirp)  mock_readdir(__FILE__, __LINE__, __func__, dirp)
        #define closedir(dirp) mock_closedir(__FILE__, __LINE__, __func__, dirp)

    #else // _IN_OVERRIDE_HEADER_DIRENT_H

        #include <gmock/gmock.h>

extern DIR *delegate_real_opendir(const char *, const int, const char *, const char *);
extern struct dirent *delegate_real_readdir(const char *, const int, const char *, DIR *);
extern int delegate_real_closedir(const char *, const int, const char *, DIR *);

class Mock_dirent
{
  public:
    MOCK_METHOD(DIR *, opendir, (const char *, const int, const char *, const char *));
    MOCK_METHOD(struct dirent *, readdir, (const char *, const int, const char *, DIR *));
    MOCK_METHOD(int, closedir, (const char *, const int, const char *, DIR *));

    Mock_dirent();
    virtual ~Mock_dirent();
};

extern Mock_dirent *_mock_dirent;

    #endif // _IN_OVERRIDE_HEADER_DIRENT_H

#endif // _WIN32

#endif // _MOCK_DIRENT_H
