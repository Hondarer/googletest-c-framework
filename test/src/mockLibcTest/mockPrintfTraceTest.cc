#include <testfw.h>
#include <mock_stdio.h>

#include <stdarg.h>

#include <string>

namespace
{

// どのロケールでもマルチバイト文字へ変換できないため、書式の展開が失敗する。
const wchar_t kUnconvertibleText[] = {static_cast<wchar_t>(0xD800), L'\0'};

// 可変長引数を va_list にして mock_vfprintf() を呼び出す。
int call_vfprintf(FILE *stream, const char *format, ...)
{
    va_list args;

    va_start(args, format);
    const int ret = mock_vfprintf("caller.c", 3, "caller", stream, format, args);
    va_end(args);

    return ret;
}

} // namespace

class mockPrintfTraceTest : public Test
{
  protected:
    NiceMock<Mock_stdio> mock_stdio_;

    void SetUp() override
    {
        resetTraceLevel();

        for (const char *name : {"mock_printf", "mock_fprintf", "mock_vfprintf"})
        {
            setTraceLevel(name, TRACE_DETAIL);
        }

        ON_CALL(mock_stdio_, printf(_, _, _, _)).WillByDefault(Return(1));
        ON_CALL(mock_stdio_, fprintf(_, _, _, _, _)).WillByDefault(Return(2));
        ON_CALL(mock_stdio_, vfprintf(_, _, _, _, _)).WillByDefault(Return(3));
        testing::internal::CaptureStdout();
    }

    void TearDown() override
    {
        resetTraceLevel();
    }
};

// 書式の展開に失敗しても異常終了しないことの確認
TEST_F(mockPrintfTraceTest, format_failure_is_not_recorded)
{
    // Arrange
    // [状態] - 3 つの関数を記録の対象にし、マルチバイト文字へ変換できないワイド文字列を用意する。

    // Pre-Assert
    // [Pre-Assert確認_異常系] - 展開に失敗した文字列で printf() が呼び出されないこと。
    EXPECT_CALL(mock_stdio_, printf(_, _, _, _)).Times(0);

    // [Pre-Assert確認_異常系] - 展開に失敗した文字列で fprintf() が呼び出されないこと。
    EXPECT_CALL(mock_stdio_, fprintf(_, _, _, _, _)).Times(0);

    // [Pre-Assert確認_異常系] - 展開に失敗した文字列で vfprintf() が呼び出されないこと。
    EXPECT_CALL(mock_stdio_, vfprintf(_, _, _, _, _)).Times(0);

    // Act
    // [手順] - 変換できない文字列を指定して mock_printf() を呼び出す。
    int actual_ret_printf = mock_printf("caller.c", 1, "caller", "%ls", kUnconvertibleText);

    // [手順] - 変換できない文字列を指定して mock_fprintf() を呼び出す。
    int actual_ret_fprintf = mock_fprintf("caller.c", 2, "caller", stdout, "%ls", kUnconvertibleText);

    // [手順] - 変換できない文字列を指定して mock_vfprintf() を呼び出す。
    int actual_ret_vfprintf = call_vfprintf(stdout, "%ls", kUnconvertibleText);

    std::string actual_output = testing::internal::GetCapturedStdout(); // [手順] - 標準出力の内容を取得する。

    // Assert
    EXPECT_EQ(-1, actual_ret_printf);   // [確認_異常系] - mock_printf() の戻り値が -1 であること。
    EXPECT_EQ(-1, actual_ret_fprintf);  // [確認_異常系] - mock_fprintf() の戻り値が -1 であること。
    EXPECT_EQ(-1, actual_ret_vfprintf); // [確認_異常系] - mock_vfprintf() の戻り値が -1 であること。
    EXPECT_EQ("", actual_output);       // [確認_異常系] - 記録を出力しないこと。
}

// 記録の末尾の改行が 1 つだけになることの確認
TEST_F(mockPrintfTraceTest, one_trailing_newline_is_removed)
{
    // Arrange
    char stream_text[64]; // [状態] - 出力先のアドレスの表記を用意する。
    ASSERT_GT(snprintf(stream_text, sizeof(stream_text), "0x%p", (void *)stderr), 0); // [状態確認] - 用意できること。

    // Pre-Assert

    // Act
    // [手順] - 末尾に 2 つの改行がある文字列、改行のない文字列、空の文字列、改行だけの文字列を指定して呼び出す。
    (void)mock_printf("caller.c", 1, "caller", "a%d\n\n", 1);
    (void)mock_printf("caller.c", 1, "caller", "%s", "");
    (void)mock_fprintf("caller.c", 2, "caller", stderr, "b");
    (void)call_vfprintf(stderr, "\n");

    std::string actual_output = testing::internal::GetCapturedStdout(); // [手順] - 標準出力の内容を取得する。

    // Assert
    // [確認_正常系] - 末尾の改行を 1 つだけ除いて出力すること。
    EXPECT_EQ("  > printf a1\n from caller.c:1 -> 1\n"
              "  > printf  from caller.c:1 -> 1\n"
              "  > fprintf " +
                  std::string(stream_text) +
                  ", b from caller.c:2 -> 2\n"
                  "  > vfprintf " +
                  stream_text + ",  from caller.c:3 -> 3\n",
              actual_output);
}
