#ifndef _MOCK_IPHLPAPI_H
#define _MOCK_IPHLPAPI_H
#ifdef _WIN32
    #ifndef _IN_OVERRIDE_HEADER_IPHLPAPI_H
        /* mock_windows.h と同じく、winsock2.h より前に WIN32_LEAN_AND_MEAN を定義する。
         * 定義しないと windows.h が rpcndr.h などを取り込み、testfw.h の using namespace std; の後では
         * SDK の byte と std::byte があいまいになる (C2872)。
         */
        #ifndef WIN32_LEAN_AND_MEAN
            #define WIN32_LEAN_AND_MEAN
        #endif /* WIN32_LEAN_AND_MEAN */
        #include <winsock2.h>
        #include <iphlpapi.h>
    #endif

    #ifdef __cplusplus
extern "C"
{
    #endif
    extern ULONG mock_GetAdaptersAddresses(const char *, const int, const char *, ULONG, ULONG, PVOID,
                                           PIP_ADAPTER_ADDRESSES, PULONG);
    #ifdef __cplusplus
}
    #endif

    #ifdef _IN_OVERRIDE_HEADER_IPHLPAPI_H
        #define GetAdaptersAddresses(family, flags, reserved, addresses, size) \
            mock_GetAdaptersAddresses(__FILE__, __LINE__, __func__, family, flags, reserved, addresses, size)

    #else
        #include <gmock/gmock.h>

extern ULONG delegate_real_GetAdaptersAddresses(const char *, const int, const char *, ULONG, ULONG, PVOID,
                                                PIP_ADAPTER_ADDRESSES, PULONG);

class Mock_iphlpapi
{
  public:
    MOCK_METHOD(ULONG, GetAdaptersAddresses,
                (const char *, const int, const char *, ULONG, ULONG, PVOID, PIP_ADAPTER_ADDRESSES, PULONG));

    Mock_iphlpapi();
    virtual ~Mock_iphlpapi();
};

extern Mock_iphlpapi *_mock_iphlpapi;
    #endif
#endif
#endif
