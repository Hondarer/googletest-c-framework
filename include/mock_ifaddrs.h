#ifndef _MOCK_IFADDRS_H
#define _MOCK_IFADDRS_H
#ifndef _WIN32
    #ifndef _IN_OVERRIDE_HEADER_IFADDRS_H
        #include <ifaddrs.h>
    #endif

    #ifdef __cplusplus
extern "C"
{
    #endif
    extern int mock_getifaddrs(const char *, const int, const char *, struct ifaddrs **);
    extern void mock_freeifaddrs(const char *, const int, const char *, struct ifaddrs *);
    #ifdef __cplusplus
}
    #endif

    #ifdef _IN_OVERRIDE_HEADER_IFADDRS_H
        #define getifaddrs(list)  mock_getifaddrs(__FILE__, __LINE__, __func__, list)
        #define freeifaddrs(list) mock_freeifaddrs(__FILE__, __LINE__, __func__, list)

    #else
        #include <gmock/gmock.h>

extern int delegate_real_getifaddrs(const char *, const int, const char *, struct ifaddrs **);
extern void delegate_real_freeifaddrs(const char *, const int, const char *, struct ifaddrs *);

class Mock_ifaddrs
{
  public:
    MOCK_METHOD(int, getifaddrs, (const char *, const int, const char *, struct ifaddrs **));
    MOCK_METHOD(void, freeifaddrs, (const char *, const int, const char *, struct ifaddrs *));

    Mock_ifaddrs();
    virtual ~Mock_ifaddrs();
};

extern Mock_ifaddrs *_mock_ifaddrs;
    #endif
#endif
#endif
