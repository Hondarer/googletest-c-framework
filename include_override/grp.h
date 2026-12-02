#ifndef _OVERRIDE_GRP_H
#define _OVERRIDE_GRP_H

#ifndef _WIN32
    /* libc のヘッダーを include */
    #include_next <grp.h>

    /* モックにすげ替え */
    #define _IN_OVERRIDE_HEADER_GRP_H
    #include <mock_grp.h>
    #undef _IN_OVERRIDE_HEADER_GRP_H
#endif // _WIN32

#endif // _OVERRIDE_GRP_H
