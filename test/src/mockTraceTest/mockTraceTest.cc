#include <testfw.h>
#include <mock_trace.h>

#include <cstdint>
#include <sstream>
#include <string>

namespace
{

enum plain_kind
{
    PLAIN_KIND_SECOND = 2
};

enum class signed_kind : int8_t
{
    NEGATIVE = -3
};

struct timespan
{
    int64_t seconds;
    int64_t nanoseconds;
};

using callback = void (*)(int);

// 表の実引数の列を、記録と呼び出しの両方に使うための関数。文字列の先頭の文字を返す。
int first_character(const char *text)
{
    return text[0];
}

} // namespace

class mockTraceTest : public Test
{
  protected:
    void SetUp() override
    {
        resetTraceLevel();
        testing::internal::CaptureStdout();
    }

    void TearDown() override
    {
        resetTraceLevel();
    }

    // SetUp() の後に標準出力へ出力された文字列を返す。
    std::string output()
    {
        return testing::internal::GetCapturedStdout();
    }
};

// 記録の対象に指定していない関数を出力しないことの確認
TEST_F(mockTraceTest, disabled_function_is_not_recorded)
{
    // Arrange
    setTraceLevel("other", TRACE_DETAIL); // [状態] - 別の関数だけを記録の対象にする。

    // Pre-Assert

    // Act
    // [手順] - 指定していない関数の、戻り値のある記録と、戻り値のない記録を出力する。
    testfw::MockTrace("sample", 1).finish(0);
    testfw::MockTrace("sample", 1).finish();

    std::string actual_output = output(); // [手順] - 標準出力の内容を取得する。

    // Assert
    EXPECT_EQ("", actual_output); // [確認_正常系] - 何も出力しないこと。
}

// 出力の詳しさごとの形の確認
TEST_F(mockTraceTest, level_selects_return_value)
{
    // Arrange
    setTraceLevel("info", TRACE_INFO);     // [状態] - info を TRACE_INFO にする。
    setTraceLevel("detail", TRACE_DETAIL); // [状態] - detail を TRACE_DETAIL にする。

    // Pre-Assert

    // Act
    testfw::MockTrace("info", 1, 2).finish(3);   // [手順] - info の、戻り値のある記録を出力する。
    testfw::MockTrace("detail", 1, 2).finish(3); // [手順] - detail の、戻り値のある記録を出力する。
    testfw::MockTrace("detail").finish();        // [手順] - detail の、引数も戻り値もない記録を出力する。

    std::string actual_output = output(); // [手順] - 標準出力の内容を取得する。

    // Assert
    // [確認_正常系] - info では戻り値がなく、detail では戻り値があり、引数がなければ関数名だけになること。
    EXPECT_EQ("  > info 1, 2\n"
              "  > detail 1, 2 -> 3\n"
              "  > detail\n",
              actual_output);
}

// 型ごとの表し方の確認
TEST_F(mockTraceTest, values_are_recorded_by_type)
{
    // Arrange
    const char *null_text = nullptr;
    char *null_buffer = nullptr;
    callback null_callback = nullptr;
    const timespan value = {1, 2};
    setTraceLevel("sample", TRACE_INFO); // [状態] - sample を記録の対象にする。

    // Pre-Assert

    // Act
    // [手順] - 文字列、ポインター、整数、列挙型、真偽値、浮動小数点数、構造体を記録する。
    testfw::MockTrace("sample", static_cast<const char *>("abc"), null_text, null_buffer, null_callback, nullptr)
        .finish();
    testfw::MockTrace("sample", INT64_MIN, UINT64_MAX, static_cast<uint8_t>(200), 'A', L'A').finish();
    testfw::MockTrace("sample", PLAIN_KIND_SECOND, signed_kind::NEGATIVE, true, 1.5, 0.25F, value).finish();

    std::string actual_output = output(); // [手順] - 標準出力の内容を取得する。

    // Assert
    // [確認_正常系] - 型ごとに決めた形で出力すること。
    EXPECT_EQ("  > sample abc, (null), 0x0, 0x0, 0x0\n"
              "  > sample -9223372036854775808, 18446744073709551615, 200, 65, 65\n"
              "  > sample 2, -3, 1, 1.5, 0.25, {...}\n",
              actual_output);
}

// 書き込み先と印を付けた引数の中身を出力しないことの確認
TEST_F(mockTraceTest, addresses_do_not_expose_contents)
{
    // Arrange
    char destination[] = "destination";
    const char *password = "password";
    wchar_t wide[] = L"wide";

    // [状態] - アドレスを、両 OS で同じ 16 進数の形で用意する。
    std::ostringstream expected;
    expected << std::hex << "  > sample 0x" << reinterpret_cast<uintptr_t>(destination) << ", 0x"
             << reinterpret_cast<uintptr_t>(password) << ", 0x" << reinterpret_cast<uintptr_t>(wide) << "\n";
    setTraceLevel("sample", TRACE_INFO); // [状態] - sample を記録の対象にする。

    // Pre-Assert

    // Act
    // [手順] - 書き込み先、印を付けた文字列、ワイド文字列を記録する。
    testfw::MockTrace("sample", static_cast<char *>(destination), testfw::mockTraceAddress(password), wide).finish();

    std::string actual_output = output(); // [手順] - 標準出力の内容を取得する。

    // Assert
    EXPECT_EQ(expected.str(), actual_output); // [確認_正常系] - アドレスだけを出力すること。
}

// 引数の文字列を、呼び出しの前に読み取ることの確認
TEST_F(mockTraceTest, text_is_read_before_the_call)
{
    // Arrange
    char text[] = "before";
    setTraceLevel("sample", TRACE_INFO); // [状態] - sample を記録の対象にする。

    // Pre-Assert

    // Act
    // [手順] - 記録を作った後に、引数の文字列を変えて出力する。
    testfw::MockTrace trace("sample", static_cast<const char *>(text));
    text[0] = 'X';
    trace.finish(static_cast<const char *>(text));

    std::string actual_output = output(); // [手順] - 標準出力の内容を取得する。

    // Assert
    EXPECT_EQ("  > sample before\n", actual_output); // [確認_正常系] - 変える前の文字列を出力すること。
}

// 呼び出し元を関数名の後に出力することの確認
TEST_F(mockTraceTest, caller_follows_function_name)
{
    // Arrange
    setTraceLevel("sample", TRACE_DETAIL); // [状態] - sample を記録の対象にする。

    // Pre-Assert

    // Act
    // [手順] - 呼び出し元を指定した記録を、指定した関数と、指定していない関数で出力する。
    testfw::MockTrace::withCaller("caller.c", 12, "caller", "sample", 1, 2).finish(3);
    testfw::MockTrace::withCaller("caller.c", 12, "caller", "other", 1, 2).finish(3);

    std::string actual_output = output(); // [手順] - 標準出力の内容を取得する。

    // Assert
    // [確認_正常系] - 指定した関数だけを、関数名、呼び出し元、引数、戻り値の順に出力すること。
    EXPECT_EQ("  > sample (caller.c:12 caller) 1, 2 -> 3\n", actual_output);
}

// 関数の表のマクロと同じく、かっこを含む実引数の列を 1 つのマクロ引数で受け取る。
#define TRACE_TABLE_CALL(name, args)   testfw::MockTraceFunction(name) args.finish()
#define TRACE_TABLE_CALLER(name, args) testfw::MockTraceFunction(name).withCaller args.finish()

// 関数の表の実引数の列から記録を作れることの確認
TEST_F(mockTraceTest, table_arguments_are_recorded)
{
    // Arrange
    const char *text = "abc";
    setTraceLevel("sample", TRACE_INFO); // [状態] - sample を記録の対象にする。

    // Pre-Assert

    // Act
    TRACE_TABLE_CALL("sample", ());                              // [手順] - 引数のない列から記録を作る。
    TRACE_TABLE_CALL("sample", (1, text));                       // [手順] - 引数のある列から記録を作る。
    TRACE_TABLE_CALLER("sample", ("caller.c", 12, "caller", 1)); // [手順] - 呼び出し元のある列から記録を作る。

    std::string actual_output = output(); // [手順] - 標準出力の内容を取得する。

    // Assert
    // [確認_正常系] - 引数の有無によらず、同じ形で出力すること。
    EXPECT_EQ("  > sample\n"
              "  > sample 1, abc\n"
              "  > sample (caller.c:12 caller) 1\n",
              actual_output);
}

// 印を付けた実引数を、関数の呼び出しにもそのまま渡せることの確認
TEST_F(mockTraceTest, marked_argument_is_passed_to_function)
{
    // Arrange
    const char *text = "abc";

    // Pre-Assert

    // Act
    int actual_character = first_character(testfw::mockTraceAddress(text)); // [手順] - 印を付けた文字列を渡す。

    // Assert
    EXPECT_EQ('a', actual_character); // [確認_正常系] - 元の文字列を受け取ること。
}
