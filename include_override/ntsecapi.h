#ifdef _WIN32

    #ifndef _OVERRIDE_NTSECAPI_H
        #define _OVERRIDE_NTSECAPI_H

        /* Windows SDK のヘッダーを include */
        #include <../um/ntsecapi.h>

        /* モックにすげ替え */
        #define _IN_OVERRIDE_HEADER_NTSECAPI_H
        #include <mock_ntsecapi.h>
        #undef _IN_OVERRIDE_HEADER_NTSECAPI_H

    #endif // _OVERRIDE_NTSECAPI_H

#endif // _WIN32
