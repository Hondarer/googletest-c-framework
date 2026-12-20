#include <testfw.h>
#include <cstdlib>
#include <syslog.h>

#define STRINGIFY_ARCH_IMPL(arch) #arch
#define STRINGIFY_ARCH(arch)      STRINGIFY_ARCH_IMPL(arch)

TEST(mockSyslogTest, captures_formatted_message)
{
    // Arrange
    // 子プロセスでは同じテストの送信部分だけを実行する。
    if (std::getenv("MOCK_SYSLOG_TEST_CHILD") != nullptr)
    {
        syslog(LOG_INFO, "message %d", 42);

        return;
    }

    ProcessOptions options;
    options.env_set["MOCK_SYSLOG_TEST_CHILD"] = "1"; // [状態] - 子プロセスで syslog() を 1 回呼ぶ。

    // [状態] - 子プロセスに libmock_syslog.so を読み込ませる。
    options.preload_lib =
        findWorkspaceRoot() + "/framework/testfw/lib/" STRINGIFY_ARCH(TARGET_ARCH) "/libmock_syslog.so";

    // Pre-Assert

    // Act
    // see: https://man7.org/linux/man-pages/man5/proc_pid_exe.5.html
    // [手順] - 実行中のテストを子プロセスとして起動し、メッセージを取得する。
    ProcessResult result =
        startProcess("/proc/self/exe", {"--gtest_filter=mockSyslogTest.captures_formatted_message"}, options);

    // Assert
    EXPECT_EQ(0, result.exit_code) << result.stderr_out; // [確認_正常系] - 子プロセスが正常終了すること。

    // [確認_正常系] - 優先度と書式展開後の 1 行が得られること。
    EXPECT_EQ("<6>message 42", result.debug_log) << result.stderr_out;
}
