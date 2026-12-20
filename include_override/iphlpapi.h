#ifdef _WIN32

    #ifndef _OVERRIDE_IPHLPAPI_H
        #define _OVERRIDE_IPHLPAPI_H

        /* winsock2.h の override が戻したガードを SDK の IPTypes.h が検査する間だけ有効にする。
         * see: https://learn.microsoft.com/en-us/windows/win32/api/iptypes/ns-iptypes-ip_adapter_addresses_lh
         */
        #include <winsock2.h>
        #pragma push_macro("_WINSOCK2API_")
        #ifndef _WINSOCK2API_
            #define _WINSOCK2API_
        #endif
        #include <../um/iphlpapi.h>
        #pragma pop_macro("_WINSOCK2API_")

        /* モックにすげ替え */
        #define _IN_OVERRIDE_HEADER_IPHLPAPI_H
        #include <mock_iphlpapi.h>
        #undef _IN_OVERRIDE_HEADER_IPHLPAPI_H

    #endif // _OVERRIDE_IPHLPAPI_H

#endif // _WIN32
