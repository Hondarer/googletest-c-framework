#include <mock_instance.h>
#ifdef _WIN32

    #include <mock_wtsapi32.h>

using namespace testing;

Mock_wtsapi32 *_mock_wtsapi32 = nullptr;

Mock_wtsapi32::Mock_wtsapi32()
{
    ON_CALL(*this, WTSEnumerateSessionsW(_, _, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_WTSEnumerateSessionsW));
    ON_CALL(*this, WTSQuerySessionInformationW(_, _, _, _, _, _, _, _))
        .WillByDefault(Invoke(delegate_real_WTSQuerySessionInformationW));
    ON_CALL(*this, WTSQueryUserToken(_, _, _, _, _)).WillByDefault(Invoke(delegate_real_WTSQueryUserToken));
    ON_CALL(*this, WTSFreeMemory(_, _, _, _)).WillByDefault(Invoke(delegate_real_WTSFreeMemory));

    TESTFW_REGISTER_MOCK_INSTANCE(_mock_wtsapi32);
}

Mock_wtsapi32::~Mock_wtsapi32()
{
    TESTFW_UNREGISTER_MOCK_INSTANCE(_mock_wtsapi32);
}

#endif // _WIN32
