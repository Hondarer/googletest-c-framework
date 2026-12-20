#include <mock_instance.h>
#include <mock_ifaddrs.h>
#include <test_com.h>

#ifndef _WIN32

using namespace testing;

Mock_ifaddrs *_mock_ifaddrs = nullptr;

Mock_ifaddrs::Mock_ifaddrs()
{
    ON_CALL(*this, getifaddrs(_, _, _, _)).WillByDefault(Invoke(delegate_real_getifaddrs));
    ON_CALL(*this, freeifaddrs(_, _, _, _)).WillByDefault(Invoke(delegate_real_freeifaddrs));

    TESTFW_REGISTER_MOCK_INSTANCE(_mock_ifaddrs);
}

Mock_ifaddrs::~Mock_ifaddrs()
{
    TESTFW_UNREGISTER_MOCK_INSTANCE(_mock_ifaddrs);
}

int delegate_real_getifaddrs(const char *file, const int line, const char *func, struct ifaddrs **list)
{
    (void)file;
    (void)line;
    (void)func;

    return getifaddrs(list);
}

int mock_getifaddrs(const char *file, const int line, const char *func, struct ifaddrs **list)
{
    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_ifaddrs); mock_call)
    {
        return mock_call->getifaddrs(file, line, func, list);
    }
    else
    {
        return delegate_real_getifaddrs(file, line, func, list);
    }
}

void delegate_real_freeifaddrs(const char *file, const int line, const char *func, struct ifaddrs *list)
{
    (void)file;
    (void)line;
    (void)func;

    freeifaddrs(list);
}

void mock_freeifaddrs(const char *file, const int line, const char *func, struct ifaddrs *list)
{
    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_ifaddrs); mock_call)
    {
        mock_call->freeifaddrs(file, line, func, list);
    }
    else
    {
        delegate_real_freeifaddrs(file, line, func, list);
    }
}

#endif
