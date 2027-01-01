#include <test_com.h>
#include <mock_instance.h>
#include <mock_stdlib.h>

#include <string>

using namespace testing;

char *delegate_real_getenv(const char *file, const int line, const char *func, const char *name)
{
    // avoid -Wunused-parameter
    (void)file;
    (void)line;
    (void)func;

#ifndef _WIN32
    return getenv(name);
#else
    static thread_local std::string env_value;
    char *raw_value = nullptr;
    size_t val_len = 0;

    if (_dupenv_s(&raw_value, &val_len, name) != 0 || raw_value == nullptr)
    {
        return nullptr;
    }

    env_value.assign(raw_value, val_len > 0 ? val_len - 1 : 0);
    free(raw_value);

    return const_cast<char *>(env_value.c_str());
#endif
}

char *mock_getenv(const char *file, const int line, const char *func, const char *name)
{
    char *mock_ret;

    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_stdlib); mock_call)
    {
        mock_ret = mock_call->getenv(file, line, func, name);
    }
    else
    {
        mock_ret = delegate_real_getenv(file, line, func, name);
    }

    if (getTraceLevel() > TRACE_NONE)
    {
        printf("  > getenv %s", name);

        if (getTraceLevel() >= TRACE_DETAIL)
        {
            printf(" from %s:%d -> %s\n", file, line, mock_ret != nullptr ? mock_ret : "(null)");
        }
        else
        {
            printf("\n");
        }
    }

    return mock_ret;
}
