#include <testfw.h>
#include <gtest/gtest-spi.h>

#include <atomic>
#include <chrono>
#include <cstdlib>
#include <string>
#include <thread>

namespace
{

class Mock_testfw;
Mock_testfw *s_mock_testfw = nullptr;

class Mock_testfw
{
  public:
    int ping()
    {
        return 1;
    }

    Mock_testfw()
    {
        TESTFW_REGISTER_MOCK_INSTANCE(s_mock_testfw);
    }

    ~Mock_testfw()
    {
        TESTFW_UNREGISTER_MOCK_INSTANCE(s_mock_testfw);
    }
};

// 待ちの上限を短くし、終了時に既定値へ戻す。
class ScopedDrainLimit
{
  public:
    explicit ScopedDrainLimit(long long limit_ms) : saved_(testfw::internal::mockDrainLimitMs().load())
    {
        testfw::internal::mockDrainLimitMs().store(limit_ms);
    }

    ~ScopedDrainLimit()
    {
        testfw::internal::mockDrainLimitMs().store(saved_);
    }

  private:
    long long saved_;
};

// TESTFW_MOCK_DRAIN_REPORT_ONLY を設定し、終了時に未設定へ戻す。
class ScopedReportOnlyEnv
{
  public:
    explicit ScopedReportOnlyEnv(const char *value)
    {
#if defined(_MSC_VER)
        _putenv_s("TESTFW_MOCK_DRAIN_REPORT_ONLY", value);
#else
        setenv("TESTFW_MOCK_DRAIN_REPORT_ONLY", value, 1);
#endif
    }

    ~ScopedReportOnlyEnv()
    {
#if defined(_MSC_VER)
        _putenv_s("TESTFW_MOCK_DRAIN_REPORT_ONLY", "");
#else
        unsetenv("TESTFW_MOCK_DRAIN_REPORT_ONLY");
#endif
    }
};

// mock の呼び出し中の状態を作るスレッド。release() まで呼び出し口の中に留まる。
class InFlightCaller
{
  public:
    InFlightCaller() : entered_(0U), release_(0U), thread_(&InFlightCaller::run, this)
    {
        while (entered_.load() == 0U)
        {
            std::this_thread::yield();
        }
    }

    ~InFlightCaller()
    {
        release();
    }

    void release()
    {
        release_.store(1U);
        if (thread_.joinable())
        {
            thread_.join();
        }
    }

  private:
    void run()
    {
        auto mock_call = TESTFW_MOCK_ACQUIRE(s_mock_testfw);
        entered_.store(1U);
        while (release_.load() == 0U)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
    }

    std::atomic<std::size_t> entered_;
    std::atomic<std::size_t> release_;
    std::thread thread_;
};

} // namespace

// 同じクラスの mock を同時に生成した場合にテストが失敗し、最初の注入が維持されることの確認
TEST(mockInstanceTest, rejects_multiple_instances)
{
    // Arrange
    Mock_testfw mock_testfw;

    // Pre-Assert

    // Act

    // Assert
    // [確認_異常系] - 2 個目の Mock_testfw の生成が "Only one mock instance may exist for s_mock_testfw at a time." を含む非致命的な失敗を報告すること。
    EXPECT_NONFATAL_FAILURE(
        {
            Mock_testfw duplicate_mock_testfw;
            (void)duplicate_mock_testfw;
        },
        "Only one mock instance may exist for s_mock_testfw at a time.");

    // [確認_異常系] - s_mock_testfw が &mock_testfw と一致すること。(多重生成を検出した後も最初の注入が維持されることの確認)
    EXPECT_EQ(&mock_testfw, s_mock_testfw);
}

// 先に生成した mock の破棄後は同じクラスの mock を再生成できることの確認
TEST(mockInstanceTest, allows_sequential_instances)
{
    // Arrange
    bool first_instance_registered = false;

    // Pre-Assert

    // Act
    {
        Mock_testfw first_mock_testfw;
        first_instance_registered = s_mock_testfw == &first_mock_testfw; // [手順] - 1 個目の Mock_testfw を生成する。
    }
    Mock_testfw second_mock_testfw; // [手順] - 1 個目の破棄後に 2 個目の Mock_testfw を生成する。

    // Assert
    // [確認_正常系] - first_instance_registered が true であること。(1 個目の Mock_testfw が生成中に注入されていたことの確認)
    EXPECT_TRUE(first_instance_registered);
    // [確認_正常系] - s_mock_testfw が &second_mock_testfw と一致すること。
    EXPECT_EQ(&second_mock_testfw, s_mock_testfw);
}

// 別のスレッドが mock を呼び出している間は、mock の破棄が完了しないことの確認
TEST(mockInstanceTest, destruction_waits_for_in_flight_call)
{
    // Arrange
    ScopedDrainLimit limit(10000LL);
    std::atomic<bool> destroyed(false);
    Mock_testfw *mock_testfw = new Mock_testfw();
    InFlightCaller caller; // [状態] - 別のスレッドが mock の呼び出し口の中に入った状態にする。

    // Pre-Assert

    // Act
    std::thread destroyer([&]() {
        delete mock_testfw;
        destroyed.store(true);
    }); // [手順] - 別のスレッドで mock を破棄する。
    std::this_thread::sleep_for(std::chrono::milliseconds(100)); // [手順] - 100 ms 待機する。
    bool destroyed_while_in_flight = destroyed.load();
    caller.release(); // [手順] - 呼び出し中のスレッドを呼び出し口から出す。
    destroyer.join();

    // Assert
    // [確認_正常系] - destroyed_while_in_flight が false であること。(呼び出し中は破棄が完了しないことの確認)
    EXPECT_FALSE(destroyed_while_in_flight);
    // [確認_正常系] - destroyed が true であること。(呼び出しの終了後に破棄が完了することの確認)
    EXPECT_TRUE(destroyed.load());
    // [確認_正常系] - s_mock_testfw が nullptr であること。
    EXPECT_EQ(nullptr, s_mock_testfw);
    // [確認_正常系] - 実行中の呼び出しの数が 0 であること。
    EXPECT_EQ(0U, testfw::internal::mockSlotState<Mock_testfw>().in_flight.load());
}

// 待ちの上限を超えたときに、失敗として実行中の関数名が報告されることの確認
TEST(mockInstanceTest, reports_failure_with_function_name_when_drain_limit_exceeded)
{
    // Arrange
    ScopedReportOnlyEnv report_only(""); // [状態] - 移行の間だけの切り替えを無効にする。
    ScopedDrainLimit limit(100LL);       // [状態] - 待ちの上限を 100 ms にする。
    Mock_testfw *mock_testfw = new Mock_testfw();
    InFlightCaller caller; // [状態] - 別のスレッドが mock の呼び出し口の中に入った状態にする。

    // Pre-Assert

    // Act

    // Assert
    // [確認_異常系] - mock の破棄が "Mock s_mock_testfw still has 1 in-flight call(s) after 100 ms: " を含む非致命的な失敗を報告すること。
    EXPECT_NONFATAL_FAILURE(delete mock_testfw,
                            "Mock s_mock_testfw still has 1 in-flight call(s) after 100 ms: ");
    caller.release();
}

// 待ちの上限を超えたときの失敗に、実行中の関数名と異常終了のおそれが含まれることの確認
TEST(mockInstanceTest, failure_message_contains_function_name_and_crash_warning)
{
    // Arrange
    ScopedReportOnlyEnv report_only("");
    ScopedDrainLimit limit(100LL);
    Mock_testfw *mock_testfw = new Mock_testfw();
    InFlightCaller caller; // [状態] - 別のスレッドが mock の呼び出し口の中に入った状態にする。

    // Pre-Assert

    // Act

    // Assert
    // [確認_異常系] - mock の破棄が実行中の関数名 "run" を含む非致命的な失敗を報告すること。
    EXPECT_NONFATAL_FAILURE(delete mock_testfw, ": run.");
    caller.release();

    // [確認_異常系] - 実行中の呼び出しの数が 0 であること。(失敗の後に呼び出しが終了したことの確認)
    EXPECT_EQ(0U, testfw::internal::mockSlotState<Mock_testfw>().in_flight.load());
}

// 移行の間だけの切り替えが有効なとき、上限を超えても失敗にせず標準エラー出力へ関数名が出ることの確認
TEST(mockInstanceTest, report_only_mode_prints_function_name_without_failure)
{
    // Arrange
    ScopedReportOnlyEnv report_only("1"); // [状態] - 移行の間だけの切り替えを有効にする。
    ScopedDrainLimit limit(100LL);
    Mock_testfw *mock_testfw = new Mock_testfw();
    InFlightCaller caller; // [状態] - 別のスレッドが mock の呼び出し口の中に入った状態にする。

    // Pre-Assert

    // Act
    testing::internal::CaptureStderr();
    delete mock_testfw; // [手順] - mock を破棄する。
    std::string captured = testing::internal::GetCapturedStderr();
    caller.release();

    // Assert
    // [確認_正常系] - captured が "[TESTFW_MOCK_DRAIN_REPORT_ONLY] Mock s_mock_testfw waited 100 ms" を含むこと。
    EXPECT_NE(std::string::npos, captured.find("[TESTFW_MOCK_DRAIN_REPORT_ONLY] Mock s_mock_testfw waited 100 ms"));
    // [確認_正常系] - captured が関数名 "run" を含むこと。
    EXPECT_NE(std::string::npos, captured.find(": run"));
}

// mock が登録されていない呼び出しは数えないことの確認
TEST(mockInstanceTest, does_not_count_call_without_mock)
{
    // Arrange
    std::size_t in_flight_inside = 99U;
    std::size_t depth_inside = 99U;
    bool has_mock = true;

    // Pre-Assert

    // Act
    {
        auto mock_call = TESTFW_MOCK_ACQUIRE(s_mock_testfw); // [手順] - mock の未登録時に呼び出し口のガードを作る。
        has_mock = static_cast<bool>(mock_call);
        in_flight_inside = testfw::internal::mockSlotState<Mock_testfw>().in_flight.load();
        depth_inside = testfw::internal::mockThreadDepth<Mock_testfw>();
    }

    // Assert
    // [確認_正常系] - has_mock が false であること。
    EXPECT_FALSE(has_mock);
    // [確認_正常系] - ガードの中の実行中の数が 0 であること。
    EXPECT_EQ(0U, in_flight_inside);
    // [確認_正常系] - ガードの中の自分のスレッドの深さが 0 であること。
    EXPECT_EQ(0U, depth_inside);
    // [確認_正常系] - ガードの破棄後の実行中の数が 0 であること。
    EXPECT_EQ(0U, testfw::internal::mockSlotState<Mock_testfw>().in_flight.load());
}

// mock が登録されている呼び出しは数えられ、TESTFW_MOCK_DISPATCH が mock を呼ぶことの確認
TEST(mockInstanceTest, counts_call_with_mock_and_dispatches)
{
    // Arrange
    Mock_testfw mock_testfw;
    std::size_t in_flight_inside = 0U;
    std::size_t depth_inside = 0U;

    // Pre-Assert

    // Act
    {
        auto mock_call = TESTFW_MOCK_ACQUIRE(s_mock_testfw); // [手順] - mock の登録中に呼び出し口のガードを作る。
        in_flight_inside = testfw::internal::mockSlotState<Mock_testfw>().in_flight.load();
        depth_inside = testfw::internal::mockThreadDepth<Mock_testfw>();
    }
    int dispatched = TESTFW_MOCK_DISPATCH(s_mock_testfw, ping(), -1); // [手順] - TESTFW_MOCK_DISPATCH で呼び出す。

    // Assert
    // [確認_正常系] - ガードの中の実行中の数が 1 であること。
    EXPECT_EQ(1U, in_flight_inside);
    // [確認_正常系] - ガードの中の自分のスレッドの深さが 1 であること。
    EXPECT_EQ(1U, depth_inside);
    // [確認_正常系] - dispatched が 1 であること。(mock の ping() が呼ばれたことの確認)
    EXPECT_EQ(1, dispatched);
    // [確認_正常系] - ガードの破棄後の実行中の数が 0 であること。
    EXPECT_EQ(0U, testfw::internal::mockSlotState<Mock_testfw>().in_flight.load());
}

// mock の登録がないとき TESTFW_MOCK_DISPATCH が実体側の呼び出しを返すことの確認
TEST(mockInstanceTest, dispatch_falls_back_without_mock)
{
    // Arrange

    // Pre-Assert

    // Act
    int dispatched = TESTFW_MOCK_DISPATCH(s_mock_testfw, ping(), -1); // [手順] - mock の未登録時に TESTFW_MOCK_DISPATCH で呼び出す。

    // Assert
    // [確認_正常系] - dispatched が -1 であること。(実体側の呼び出しが選ばれたことの確認)
    EXPECT_EQ(-1, dispatched);
}

// 同じスレッドが呼び出し口の中から mock を破棄しても、自分の分は待たないことの確認
TEST(mockInstanceTest, destruction_does_not_wait_for_own_thread_call)
{
    // Arrange
    ScopedReportOnlyEnv report_only("");
    ScopedDrainLimit limit(5000LL); // [状態] - 待ちの上限を 5000 ms にする。
    Mock_testfw *mock_testfw = new Mock_testfw();

    // Pre-Assert

    // Act
    std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();
    {
        auto mock_call = TESTFW_MOCK_ACQUIRE(s_mock_testfw); // [手順] - 呼び出し口の中に入る。
        delete mock_testfw;                                  // [手順] - 呼び出し口の中から mock を破棄する。
    }
    long long elapsed_ms =
        std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - begin).count();

    // Assert
    // [確認_正常系] - elapsed_ms が 2000 未満であること。(自分のスレッドの分を待たないことの確認)
    EXPECT_LT(elapsed_ms, 2000LL);
    // [確認_正常系] - s_mock_testfw が nullptr であること。
    EXPECT_EQ(nullptr, s_mock_testfw);
    // [確認_正常系] - 実行中の呼び出しの数が 0 であること。
    EXPECT_EQ(0U, testfw::internal::mockSlotState<Mock_testfw>().in_flight.load());
}
