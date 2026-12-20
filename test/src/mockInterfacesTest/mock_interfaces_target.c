#include "mock_interfaces_target.h"

#ifdef _WIN32
    #include <winsock2.h>
    #include <iphlpapi.h>

unsigned long mock_interfaces_target(void)
{
    ULONG size = 0;
    return GetAdaptersAddresses(AF_INET, 0, NULL, NULL, &size);
}
#else
    #include <ifaddrs.h>
    #include <stddef.h>

int mock_interfaces_target(void)
{
    struct ifaddrs *list = NULL;
    int result = getifaddrs(&list);
    if (result == 0)
    {
        freeifaddrs(list);
    }

    return result;
}
#endif
