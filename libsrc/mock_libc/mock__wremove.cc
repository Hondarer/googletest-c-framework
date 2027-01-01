#ifdef _WIN32

    #include <test_com.h>
    #include <mock_instance.h>
    #include <mock_stdio.h>

using namespace testing;

int delegate_fake__wremove(const char *file, const int line, const char *func, const wchar_t *path)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;
    (void)path;

    return 0;
}

int delegate_real__wremove(const char *file, const int line, const char *func, const wchar_t *path)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return _wremove(path);
}

int mock__wremove(const char *file, const int line, const char *func, const wchar_t *path)
{
    int mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_stdio); mock_call)
    {
        mock_ret = mock_call->_wremove(file, line, func, path);
    }
    else
    {
        mock_ret = delegate_real__wremove(file, line, func, path);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > _wremove %ls", path);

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
