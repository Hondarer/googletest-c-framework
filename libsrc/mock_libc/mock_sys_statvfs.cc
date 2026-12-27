#include <mock_instance.h>
#include <test_com.h>
#include <sys/mock_statvfs.h>

#ifndef _WIN32

using namespace testing;

Mock_sys_statvfs *_mock_sys_statvfs = nullptr;

Mock_sys_statvfs::Mock_sys_statvfs()
{
    ON_CALL(*this, statvfs(_, _, _, _, _)).WillByDefault(Invoke(delegate_real_statvfs));

    TESTFW_REGISTER_MOCK_INSTANCE(_mock_sys_statvfs);
}

Mock_sys_statvfs::~Mock_sys_statvfs()
{
    TESTFW_UNREGISTER_MOCK_INSTANCE(_mock_sys_statvfs);
}

int delegate_real_statvfs(const char *file, const int line, const char *func, const char *path, struct statvfs *buf)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return statvfs(path, buf);
}

int mock_statvfs(const char *file, const int line, const char *func, const char *path, struct statvfs *buf)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_sys_statvfs); mock_call)
    {
        mock_ret = mock_call->statvfs(file, line, func, path, buf);
    }
    else
    {
        mock_ret = delegate_real_statvfs(file, line, func, path, buf);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > statvfs %s", path);
        if (getTraceLevel() >= TRACE_DETAIL)
        {
            printf(" from %s:%d -> %d\n", file, line, mock_ret);
        }
        else
        {
            printf("\n");
        }
    }

    return mock_ret;
}

#endif // _WIN32
