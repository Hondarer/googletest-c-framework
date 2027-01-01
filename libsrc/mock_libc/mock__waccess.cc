#ifdef _WIN32

    #include <mock_unistd.h>
    #include <mock_instance.h>
    #include <test_com.h>

using namespace testing;

int delegate_real__waccess(const char *file, const int line, const char *func, const wchar_t *path, int mode)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return _waccess(path, mode);
}

int mock__waccess(const char *file, const int line, const char *func, const wchar_t *path, int mode)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_unistd); mock_call)
    {
        mock_ret = mock_call->_waccess(file, line, func, path, mode);
    }
    else
    {
        mock_ret = delegate_real__waccess(file, line, func, path, mode);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > _waccess %ls, %d", path, mode);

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
