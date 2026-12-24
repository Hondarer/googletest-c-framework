#ifdef _WIN32

    #ifndef _OVERRIDE_ACLAPI_H
        #define _OVERRIDE_ACLAPI_H

        /* Windows SDK のヘッダーを include */
        #include <../um/aclapi.h>

        /* モックにすげ替え */
        #define _IN_OVERRIDE_HEADER_ACLAPI_H
        #include <mock_aclapi.h>
        #undef _IN_OVERRIDE_HEADER_ACLAPI_H

    #endif // _OVERRIDE_ACLAPI_H

#endif // _WIN32
