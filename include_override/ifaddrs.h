#ifndef _OVERRIDE_IFADDRS_H
#define _OVERRIDE_IFADDRS_H

#ifndef _WIN32
    #include_next <ifaddrs.h>

    #define _IN_OVERRIDE_HEADER_IFADDRS_H
    #include <mock_ifaddrs.h>
    #undef _IN_OVERRIDE_HEADER_IFADDRS_H
#endif // _WIN32

#endif // _OVERRIDE_IFADDRS_H
