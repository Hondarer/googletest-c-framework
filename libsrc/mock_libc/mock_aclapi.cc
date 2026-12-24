#include <mock_instance.h>
#ifdef _WIN32

    #include <mock_aclapi.h>

using namespace testing;

Mock_aclapi *_mock_aclapi = nullptr;

Mock_aclapi::Mock_aclapi()
{
    ON_CALL(*this, GetSecurityInfo(_, _, _, _, _, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_GetSecurityInfo));

    TESTFW_REGISTER_MOCK_INSTANCE(_mock_aclapi);
}

Mock_aclapi::~Mock_aclapi()
{
    TESTFW_UNREGISTER_MOCK_INSTANCE(_mock_aclapi);
}

#endif // _WIN32
