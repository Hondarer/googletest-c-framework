#ifndef _MOCK_IPHLPAPI_H
#define _MOCK_IPHLPAPI_H
#ifdef _WIN32
    #ifndef _IN_OVERRIDE_HEADER_IPHLPAPI_H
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
