#include <mock_instance.h>
#include <test_com.h>
#include <mock_dirent.h>

#ifndef _WIN32

using namespace testing;

Mock_dirent *_mock_dirent = nullptr;

Mock_dirent::Mock_dirent()
{
    ON_CALL(*this, opendir(_, _, _, _)).WillByDefault(Invoke(delegate_real_opendir));
    ON_CALL(*this, readdir(_, _, _, _)).WillByDefault(Invoke(delegate_real_readdir));
    ON_CALL(*this, closedir(_, _, _, _)).WillByDefault(Invoke(delegate_real_closedir));

    TESTFW_REGISTER_MOCK_INSTANCE(_mock_dirent);
}

Mock_dirent::~Mock_dirent()
{
    TESTFW_UNREGISTER_MOCK_INSTANCE(_mock_dirent);
}

DIR *delegate_real_opendir(const char *file, const int line, const char *func, const char *name)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return opendir(name);
}

DIR *mock_opendir(const char *file, const int line, const char *func, const char *name)
{
    DIR *mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_dirent); mock_call)
    {
        mock_ret = mock_call->opendir(file, line, func, name);
    }
    else
    {
        mock_ret = delegate_real_opendir(file, line, func, name);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > opendir %s", name);
        if (getTraceLevel() >= TRACE_DETAIL)
        {
            printf(" from %s:%d -> 0x%p\n", file, line, (void *)mock_ret);
        }
        else
        {
            printf("\n");
        }
    }

    return mock_ret;
}

struct dirent *delegate_real_readdir(const char *file, const int line, const char *func, DIR *dirp)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return readdir(dirp);
}

struct dirent *mock_readdir(const char *file, const int line, const char *func, DIR *dirp)
{
    struct dirent *mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_dirent); mock_call)
    {
        mock_ret = mock_call->readdir(file, line, func, dirp);
    }
    else
    {
        mock_ret = delegate_real_readdir(file, line, func, dirp);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > readdir 0x%p", (void *)dirp);
        if (getTraceLevel() >= TRACE_DETAIL)
        {
            printf(" from %s:%d -> 0x%p\n", file, line, (void *)mock_ret);
        }
        else
        {
            printf("\n");
        }
    }

    return mock_ret;
}

int delegate_real_closedir(const char *file, const int line, const char *func, DIR *dirp)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return closedir(dirp);
}

int mock_closedir(const char *file, const int line, const char *func, DIR *dirp)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_dirent); mock_call)
    {
        mock_ret = mock_call->closedir(file, line, func, dirp);
    }
    else
    {
        mock_ret = delegate_real_closedir(file, line, func, dirp);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > closedir");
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
