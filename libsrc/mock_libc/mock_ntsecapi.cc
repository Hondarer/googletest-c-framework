#include <mock_instance.h>
#ifdef _WIN32

    #include <mock_ntsecapi.h>

using namespace testing;

Mock_ntsecapi *_mock_ntsecapi = nullptr;

Mock_ntsecapi::Mock_ntsecapi()
{
    ON_CALL(*this, LsaRegisterLogonProcess(_, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_LsaRegisterLogonProcess));
    ON_CALL(*this, LsaDeregisterLogonProcess(_, _, _, _))
        .WillByDefault(Invoke(delegate_real_LsaDeregisterLogonProcess));
    ON_CALL(*this, LsaLookupAuthenticationPackage(_, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_LsaLookupAuthenticationPackage));
    ON_CALL(*this, LsaLogonUser(_, _, _, _, _, _, _, _, _, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_LsaLogonUser));
    ON_CALL(*this, LsaFreeReturnBuffer(_, _, _, _)).WillByDefault(Invoke(delegate_real_LsaFreeReturnBuffer));
    ON_CALL(*this, LsaNtStatusToWinError(_, _, _, _)).WillByDefault(Invoke(delegate_real_LsaNtStatusToWinError));

    TESTFW_REGISTER_MOCK_INSTANCE(_mock_ntsecapi);
}

Mock_ntsecapi::~Mock_ntsecapi()
{
    TESTFW_UNREGISTER_MOCK_INSTANCE(_mock_ntsecapi);
}

#endif // _WIN32
