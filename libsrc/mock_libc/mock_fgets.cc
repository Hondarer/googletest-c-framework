#include <test_com.h>
#include <mock_instance.h>
#include <mock_stdio.h>

using namespace testing;

char *delegate_fake_fgets(const char *file, const int line, const char *func, char *s, int n, FILE *stream)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;
    (void)s;
    (void)n;
    (void)stream;

    return nullptr;
}

char *delegate_real_fgets(const char *file, const int line, const char *func, char *s, int n, FILE *stream)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return fgets(s, n, stream);
}

char *mock_fgets(const char *file, const int line, const char *func, char *s, int n, FILE *stream)
{
    char *mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_stdio); mock_call)
    {
        mock_ret = mock_call->fgets(file, line, func, s, n, stream);
    }
    else
    {
        mock_ret = delegate_real_fgets(file, line, func, s, n, stream);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > fgets 0x%p, %d, 0x%p", s, n, (void *)stream);

        if (getTraceLevel() >= TRACE_DETAIL)
        {
            printf(" from %s:%d -> %s\n", file, line, mock_ret);
        }
        else
        {
            printf("\n");
        }
    }

    return mock_ret;
}
