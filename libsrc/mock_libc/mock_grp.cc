#include <mock_instance.h>
#include <mock_grp.h>

#ifndef _WIN32

using namespace testing;

Mock_grp *_mock_grp = nullptr;

Mock_grp::Mock_grp()
{
    ON_CALL(*this, getgrnam_r(_, _, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_getgrnam_r));
    ON_CALL(*this, getgrgid_r(_, _, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_getgrgid_r));
    ON_CALL(*this, getgrouplist(_, _, _, _, _, _, _)).WillByDefault(Invoke(delegate_real_getgrouplist));
    ON_CALL(*this, setgroups(_, _, _, _, _)).WillByDefault(Invoke(delegate_real_setgroups));

    TESTFW_REGISTER_MOCK_INSTANCE(_mock_grp);
}

Mock_grp::~Mock_grp()
{
    TESTFW_UNREGISTER_MOCK_INSTANCE(_mock_grp);
}

#endif // _WIN32
