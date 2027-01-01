#include <test_com.h>
#include <mock_instance.h>
#include <mock_unistd.h>

#ifndef _WIN32

using namespace testing;

int delegate_real_chown(const char *file, const int line, const char *func, const char *path, uid_t owner, gid_t group)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return chown(path, owner, group);
}

int mock_chown(const char *file, const int line, const char *func, const char *path, uid_t owner, gid_t group)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_unistd); mock_call)
    {
        mock_ret = mock_call->chown(file, line, func, path, owner, group);
    }
    else
    {
        mock_ret = delegate_real_chown(file, line, func, path, owner, group);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > chown %s %u:%u", path, (unsigned int)owner, (unsigned int)group);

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
