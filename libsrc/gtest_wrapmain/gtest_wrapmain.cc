#include <gtest/gtest.h>

#include <gtest_wrapmain.h>
#include <testfw/console/console_internal.h>

#include <cstdlib>

using namespace testing;

namespace
{

// 環境変数 GTEST_DEATH_TEST_STYLE が未設定の場合だけ、既定の death_test_style を "threadsafe" にする。
// コマンド ラインの --gtest_death_test_style は、続く InitGoogleTest() の解析で上書きされる。
void set_default_death_test_style()
{
    bool has_env = false;

#if defined(_WIN32)
    char *value = nullptr;

    // see: https://learn.microsoft.com/en-us/cpp/c-runtime-library/reference/dupenv-s-wdupenv-s
    const errno_t err = _dupenv_s(&value, nullptr, "GTEST_DEATH_TEST_STYLE");
    has_env = (err != 0) || (value != nullptr);
    std::free(value);
#else
    has_env = (std::getenv("GTEST_DEATH_TEST_STYLE") != nullptr);
#endif

    if (!has_env)
    {
        GTEST_FLAG_SET(death_test_style, "threadsafe");
    }
}

} // namespace

// -Wl,--wrap=main を利用して main() を wrap した際のエントリ ポイント
int __wrap_main(int argc, char **argv)
{
    ScopedConsoleUtf8 scoped_console_utf8;
    printf("Running main() from %s\n", __FILE__);
    set_default_death_test_style();
    InitGoogleTest(&argc, argv);

    return RUN_ALL_TESTS();
}
