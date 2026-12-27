#ifndef _WIN32

    #ifndef _OVERRIDE_SYS_STATVFS_H
        #define _OVERRIDE_SYS_STATVFS_H

        /* libc のヘッダーを include */
        #include_next <sys/statvfs.h>

        /* モックにすげ替え */
        #define _IN_OVERRIDE_HEADER_SYS_STATVFS_H
        #include <sys/mock_statvfs.h>
        #undef _IN_OVERRIDE_HEADER_SYS_STATVFS_H

    #endif // _OVERRIDE_SYS_STATVFS_H

#endif // _WIN32
