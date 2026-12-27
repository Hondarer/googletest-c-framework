#ifndef _WIN32

    #ifndef _OVERRIDE_DIRENT_H
        #define _OVERRIDE_DIRENT_H

        /* libc のヘッダーを include */
        #include_next <dirent.h>

        /* モックにすげ替え */
        #define _IN_OVERRIDE_HEADER_DIRENT_H
        #include <mock_dirent.h>
        #undef _IN_OVERRIDE_HEADER_DIRENT_H

    #endif // _OVERRIDE_DIRENT_H

#endif // _WIN32
