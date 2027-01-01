#ifdef _WIN32

    #include <mock_unistd.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

errno_t delegate_real__wsopen_s(const char *file, const int line, const char *func, int *fd, const wchar_t *path,
                                int oflag, int shflag, int pmode)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return _wsopen_s(fd, path, oflag, shflag, pmode);
}

errno_t mock__wsopen_s(const char *file, const int line, const char *func, int *fd, const wchar_t *path, int oflag,
                       int shflag, int pmode)
{
    errno_t mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_unistd); mock_call)
    {
        mock_ret = mock_call->_wsopen_s(file, line, func, fd, path, oflag, shflag, pmode);
    }
    else
    {
        mock_ret = delegate_real__wsopen_s(file, line, func, fd, path, oflag, shflag, pmode);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > _wsopen_s 0x%p, %ls, 0x%x, 0x%x, 0x%x", (void *)fd, path, oflag, shflag, pmode);

        if (getTraceLevel() >= TRACE_DETAIL)
        {
            printf(" from %s:%d -> %d\n", file, line, (int)mock_ret);
        }
        else
        {
            printf("\n");
        }
    }

    return mock_ret;
}

#endif // _WIN32
