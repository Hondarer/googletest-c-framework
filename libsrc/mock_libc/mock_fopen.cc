#include <test_com.h>
#include <mock_instance.h>
#include <mock_stdio.h>

#include <string.h>

using namespace testing;

FILE *delegate_fake_fopen(const char *file, const int line, const char *func, const char *filename, const char *modes)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;
    (void)filename;
    (void)modes;

    FILE *fp = (FILE *)malloc(sizeof(FILE));

    return fp;
}

FILE *delegate_real_fopen(const char *file, const int line, const char *func, const char *filename, const char *modes)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

#ifndef _WIN32
    // Linux
    return fopen(filename, modes);
#else
    // Windows
    FILE *fp = nullptr;
    errno_t err = fopen_s(&fp, filename, modes);
    if (err != 0)
    {
        return nullptr;
    }

    return fp;
#endif
}

FILE *mock_fopen(const char *file, const int line, const char *func, const char *filename, const char *modes)
{
    FILE *mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_stdio); mock_call)
    {
        mock_ret = mock_call->fopen(file, line, func, filename, modes);
    }
    else
    {
        mock_ret = delegate_real_fopen(file, line, func, filename, modes);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > fopen %s, %s", filename, modes);

        if (getTraceLevel() >= TRACE_DETAIL)
        {
            if (mock_ret == nullptr)
            {
                printf(" from %s:%d -> NULL\n", file, line);
            }
            else
            {
                printf(" from %s:%d -> 0x%p\n", file, line, (void *)mock_ret);
            }
        }
        else
        {
            printf("\n");
        }
    }

    return mock_ret;
}
