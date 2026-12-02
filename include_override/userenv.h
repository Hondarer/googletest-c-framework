#ifdef _WIN32

    #ifndef _OVERRIDE_USERENV_H
        #define _OVERRIDE_USERENV_H

        /* Windows SDK のヘッダーを include */
        #include <../um/userenv.h>

        /* モックにすげ替え */
        #define _IN_OVERRIDE_HEADER_USERENV_H
        #include <mock_userenv.h>
        #undef _IN_OVERRIDE_HEADER_USERENV_H

    #endif // _OVERRIDE_USERENV_H

#endif // _WIN32
