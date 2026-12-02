#ifndef _OVERRIDE_PWD_H
#define _OVERRIDE_PWD_H

#ifndef _WIN32
    /* libc のヘッダーを include */
    #include_next <pwd.h>

    /* モックにすげ替え */
    #define _IN_OVERRIDE_HEADER_PWD_H
    #include <mock_pwd.h>
    #undef _IN_OVERRIDE_HEADER_PWD_H
#endif // _WIN32

#endif // _OVERRIDE_PWD_H
