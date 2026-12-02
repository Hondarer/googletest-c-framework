#include <mock_instance.h>
#ifdef _WIN32

    #include <mock_userenv.h>

using namespace testing;

Mock_userenv *_mock_userenv = nullptr;

Mock_userenv::Mock_userenv()
{
    ON_CALL(*this, LoadUserProfileW(_, _, _, _, _)).WillByDefault(Invoke(delegate_real_LoadUserProfileW));
    ON_CALL(*this, UnloadUserProfile(_, _, _, _, _)).WillByDefault(Invoke(delegate_real_UnloadUserProfile));
    ON_CALL(*this, CreateEnvironmentBlock(_, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_CreateEnvironmentBlock));
    ON_CALL(*this, DestroyEnvironmentBlock(_, _, _, _)).WillByDefault(Invoke(delegate_real_DestroyEnvironmentBlock));

    TESTFW_REGISTER_MOCK_INSTANCE(_mock_userenv);
}

Mock_userenv::~Mock_userenv()
{
    TESTFW_UNREGISTER_MOCK_INSTANCE(_mock_userenv);
}

#endif // _WIN32
