#ifdef _WIN32

    #ifndef _OVERRIDE_WTSAPI32_H
        #define _OVERRIDE_WTSAPI32_H

        /* Windows SDK のヘッダーを include */
        #include <../um/wtsapi32.h>

        /* モックにすげ替え */
        #define _IN_OVERRIDE_HEADER_WTSAPI32_H
        #include <mock_wtsapi32.h>
        #undef _IN_OVERRIDE_HEADER_WTSAPI32_H

    #endif // _OVERRIDE_WTSAPI32_H

#endif // _WIN32
