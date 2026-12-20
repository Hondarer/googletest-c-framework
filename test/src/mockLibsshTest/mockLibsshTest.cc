#include <testfw.h>
#include <mock_libssh.h>

extern "C"
{
    const char *caller_file(void);
    int caller_line(void);
    const char *call_ssh_get_error(void *error);
}

TEST(mockLibsshTest, without_mock)
{
    // Arrange

    // Pre-Assert

    // Act
    const char *result = call_ssh_get_error(nullptr); // [手順] - 置換マクロを通して ssh_get_error() を呼ぶ。

    // Assert
    EXPECT_STREQ("No error", result); // [確認_正常系] - 偽の実装のメッセージが得られること。
}

TEST(mockLibsshTest, with_default_action)
{
    // Arrange
    NiceMock<Mock_libssh> mock; // [状態] - Mock_libssh を登録する。

    // Pre-Assert

    // Act
    const char *result = call_ssh_get_error(nullptr); // [手順] - 置換マクロを通して ssh_get_error() を呼ぶ。

    // Assert
    EXPECT_STREQ("No error", result); // [確認_正常系] - 偽の実装のメッセージが得られること。
}

TEST(mockLibsshTest, overrides_result_at_call_site)
{
    // Arrange
    NiceMock<Mock_libssh> mock; // [状態] - Mock_libssh を登録する。

    // Pre-Assert
    // [Pre-Assert確認_正常系] - call_ssh_get_error() のファイル名、行番号、関数名と nullptr が 1 回渡ること。
    // [Pre-Assert手順] - "injected" を返す。
    EXPECT_CALL(mock, ssh_get_error(StrEq(caller_file()), caller_line(), StrEq("call_ssh_get_error"), nullptr))
        .WillOnce(Return("injected"));

    // Act
    const char *result = call_ssh_get_error(nullptr); // [手順] - 置換マクロを通して ssh_get_error() を呼ぶ。

    // Assert
    EXPECT_STREQ("injected", result); // [確認_正常系] - 指定した戻り値が得られること。
}
