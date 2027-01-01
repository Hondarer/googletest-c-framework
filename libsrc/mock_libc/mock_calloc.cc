#include <test_com.h>
#include <mock_instance.h>
#include <mock_stdlib.h>

using namespace testing;

void *delegate_real_calloc(const char *file, const int line, const char *func, size_t __nmemb, size_t __size)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

    return calloc(__nmemb, __size);
}

void *mock_calloc(const char *file, const int line, const char *func, size_t __nmemb, size_t __size)
{
    void *mock_ret = nullptr;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_stdlib); mock_call)
    {
        mock_ret = mock_call->calloc(file, line, func, __nmemb, __size);
    }
    else
    {
        mock_ret = delegate_real_calloc(file, line, func, __nmemb, __size);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > calloc %zd, %zd", __nmemb, __size);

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
