#include <testfw.h>
#include <mock_string.h>

extern "C"
{
    const char *caller_file(void);
    int caller_line(void);
    size_t call_strlen(const char *text);
}

TEST(mockLibcTest, without_mock)
{
    // Arrange

    // Pre-Assert

    // Act
    size_t result = call_strlen("test"); // [手順] - 置換マクロを通して strlen() を呼ぶ。

    // Assert
    EXPECT_EQ(4U, result); // [確認_正常系] - 実関数が数えた文字数が得られること。
}

TEST(mockLibcTest, with_default_action)
{
    // Arrange
    NiceMock<Mock_string> mock; // [状態] - Mock_string を登録する。

    // Pre-Assert

    // Act
    size_t result = call_strlen("test"); // [手順] - 置換マクロを通して strlen() を呼ぶ。

    // Assert
    EXPECT_EQ(4U, result); // [確認_正常系] - 実関数が数えた文字数が得られること。
}

TEST(mockLibcTest, overrides_result_at_call_site)
{
    // Arrange
    NiceMock<Mock_string> mock; // [状態] - Mock_string を登録する。

    // Pre-Assert
    // [Pre-Assert確認_正常系] - call_strlen() のファイル名、行番号、関数名と "test" が 1 回渡ること。
    // [Pre-Assert手順] - 42U を返す。
    EXPECT_CALL(mock, strlen(StrEq(caller_file()), caller_line(), StrEq("call_strlen"), StrEq("test")))
        .WillOnce(Return(42U));

    // Act
    size_t result = call_strlen("test"); // [手順] - 置換マクロを通して strlen() を呼ぶ。

    // Assert
    EXPECT_EQ(42U, result); // [確認_正常系] - 指定した戻り値が得られること。
}
