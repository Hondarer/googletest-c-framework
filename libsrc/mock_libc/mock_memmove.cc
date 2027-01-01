#include <test_com.h>
#include <mock_instance.h>
#include <mock_string.h>

using namespace testing;

void *delegate_real_memmove(const char *file, const int line, const char *func, void *dest, const void *src, size_t n)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return memmove(dest, src, n);
}

void *mock_memmove(const char *file, const int line, const char *func, void *dest, const void *src, size_t n)
{
    void *mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_string); mock_call)
    {
        mock_ret = mock_call->memmove(file, line, func, dest, src, n);
    }
    else
    {
        mock_ret = delegate_real_memmove(file, line, func, dest, src, n);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > memmove 0x%p, 0x%p, %zu", dest, src, n);

        if (getTraceLevel() >= TRACE_DETAIL)
        {
            if (mock_ret == nullptr)
            {
                printf(" from %s:%d -> NULL\n", file, line);
            }
            else
            {
                printf(" from %s:%d -> 0x%p\n", file, line, mock_ret);
            }
        }
        else
        {
            printf("\n");
        }
    }

    return mock_ret;
}
