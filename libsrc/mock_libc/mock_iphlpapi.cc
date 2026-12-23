#include <mock_instance.h>
#include <mock_iphlpapi.h>
#include <test_com.h>

#ifdef _WIN32
    #pragma comment(lib, "iphlpapi.lib")
using namespace testing;

Mock_iphlpapi *_mock_iphlpapi = nullptr;

Mock_iphlpapi::Mock_iphlpapi()
{
    ON_CALL(*this, GetAdaptersAddresses(_, _, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_GetAdaptersAddresses));
    ON_CALL(*this, GetIpInterfaceEntry(_, _, _, _)).WillByDefault(Invoke(delegate_real_GetIpInterfaceEntry));

    TESTFW_REGISTER_MOCK_INSTANCE(_mock_iphlpapi);
}

Mock_iphlpapi::~Mock_iphlpapi()
{
    TESTFW_UNREGISTER_MOCK_INSTANCE(_mock_iphlpapi);
}

ULONG delegate_real_GetAdaptersAddresses(const char *file, const int line, const char *func, ULONG family, ULONG flags,
                                         PVOID reserved, PIP_ADAPTER_ADDRESSES addresses, PULONG size)
{
    (void)file;
    (void)line;
    (void)func;

    return GetAdaptersAddresses(family, flags, reserved, addresses, size);
}

ULONG mock_GetAdaptersAddresses(const char *file, const int line, const char *func, ULONG family, ULONG flags,
                                PVOID reserved, PIP_ADAPTER_ADDRESSES addresses, PULONG size)
{
    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_iphlpapi); mock_call)
    {
        return mock_call->GetAdaptersAddresses(file, line, func, family, flags, reserved, addresses, size);
    }
    else
    {
        return delegate_real_GetAdaptersAddresses(file, line, func, family, flags, reserved, addresses, size);
    }
}

DWORD delegate_real_GetIpInterfaceEntry(const char *file, const int line, const char *func, PMIB_IPINTERFACE_ROW row)
{
    (void)file;
    (void)line;
    (void)func;

    return GetIpInterfaceEntry(row);
}

DWORD mock_GetIpInterfaceEntry(const char *file, const int line, const char *func, PMIB_IPINTERFACE_ROW row)
{
    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_iphlpapi); mock_call)
    {
        return mock_call->GetIpInterfaceEntry(file, line, func, row);
    }
    else
    {
        return delegate_real_GetIpInterfaceEntry(file, line, func, row);
    }
}

#endif
