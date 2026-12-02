#include <mock_instance.h>
#include <mock_pwd.h>

#ifndef _WIN32

using namespace testing;

Mock_pwd *_mock_pwd = nullptr;

Mock_pwd::Mock_pwd()
{
    ON_CALL(*this, getpwnam_r(_, _, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_getpwnam_r));
    ON_CALL(*this, getpwuid_r(_, _, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_getpwuid_r));

    TESTFW_REGISTER_MOCK_INSTANCE(_mock_pwd);
}

Mock_pwd::~Mock_pwd()
{
    TESTFW_UNREGISTER_MOCK_INSTANCE(_mock_pwd);
}

#endif // _WIN32
