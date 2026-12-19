#ifndef TESTFW_MOCK_INSTANCE_H
#define TESTFW_MOCK_INSTANCE_H

#include <gtest/gtest.h>

#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <thread>

#if defined(_MSC_VER)
#include <intrin.h>
#endif

/**
 *  @file   mock_instance.h
 *  @brief  mock の登録と解除、および解除と呼び出しの競合を防ぐ共通の仕組みです。
 *
 *  @par    順序の規則
 *  呼び出し側と解除側は、次の順序で操作します。
 *  - 呼び出し側は、先に実行中の呼び出しの数を増やしてから、スロット (`_mock_X`) を読みます。
 *    読んだ値が nullptr なら、数えを戻して実体へ委譲します。
 *  - 解除側は、先にスロットへ nullptr を書いてから、数えが 0 になるまで待ちます。
 *
 *  この順序により、呼び出し側が nullptr 以外を読んだ場合は、その数えが必ず解除側の待ちに見えます。
 *  呼び出し側が nullptr を読んだ場合は mock を使いません。
 *
 *  @par    4 つの操作を順序一貫 (seq_cst) にする理由
 *  数えの増減とスロットの読み書きの 4 つの操作は、すべて順序一貫にします。
 *  呼び出し側の「数えを増やす、スロットを読む」と、解除側の「スロットを書く、数えを読む」は、
 *  それぞれ異なる 2 つの変数への書き込みの後に読み出しを行う組です。
 *  この組は、全スレッドが同じ順序を観測できる (順序一貫の) 場合に限り、
 *  「両側が互いの書き込みを見逃す」ことがありません。
 *  片側だけを取得と解放の順序にすると、書き込みの後の別変数の読み出しが前へ移り、この組の順序が保証されません。
 */

namespace testfw
{
namespace internal
{

/** @brief 実行中の関数名を記録する配列の要素数です。 */
constexpr std::size_t MOCK_SLOT_NAME_CAPACITY = 32U;

/** @brief mock の解除が実行中の呼び出しを待つ上限 [ms] の既定値です。 */
constexpr long long MOCK_DRAIN_LIMIT_MS_DEFAULT = 10000LL;

/** @brief 待ちの繰り返しで `yield` だけを行う回数です。 */
constexpr int MOCK_DRAIN_YIELD_COUNT = 64;

/** @brief `yield` の後の待ちの間隔 [us] です。 */
constexpr int MOCK_DRAIN_SLEEP_US = 200;

/**
 *  @brief  mock の型ごとの状態です。
 *
 *  関数内の静的変数 (mockSlotState()) として置き、静的記憶域のゼロ初期化だけで初期化します。
 *  動的な初期化を持たないため、静的な初期化の順序に依存しません。
 */
template <typename MockType> struct MockSlotState
{
    /** @brief 実行中の呼び出しの数です。 */
    std::atomic<std::size_t> in_flight;

    /** @brief 実行中の関数名の記録です。空きは nullptr です。 */
    std::atomic<const char *> names[MOCK_SLOT_NAME_CAPACITY];
};

/**
 *  @brief  mock の型ごとの状態を返します。
 *  @tparam MockType mock の型。
 *  @return 状態への参照。
 */
template <typename MockType> inline MockSlotState<MockType> &mockSlotState()
{
    static MockSlotState<MockType> state;

    return state;
}

/**
 *  @brief  自分のスレッドが、その型の呼び出し口の中にいる深さを返します。
 *
 *  実体のライブラリの中から同じ mock の呼び出し口へ再入する場合と、
 *  mock のアクションの中から mock を破棄する場合に、自分のスレッドの分を待ちの対象から除くために使います。
 *
 *  @tparam MockType mock の型。
 *  @return 深さへの参照。
 */
template <typename MockType> inline std::size_t &mockThreadDepth()
{
    thread_local std::size_t depth = 0U;

    return depth;
}

/**
 *  @brief  スロットを順序一貫で読みます。
 *  @tparam MockType mock の型。
 *  @param[in] slot スロット。
 *  @return スロットの値。
 */
template <typename MockType> inline MockType *loadSlot(MockType *&slot)
{
#if defined(_MSC_VER)
    return static_cast<MockType *>(_InterlockedCompareExchangePointer(reinterpret_cast<void *volatile *>(&slot),
                                                                      nullptr, nullptr));
#else
    return __atomic_load_n(&slot, __ATOMIC_SEQ_CST);
#endif
}

/**
 *  @brief  スロットへ順序一貫で書きます。
 *  @tparam MockType mock の型。
 *  @param[in,out] slot  スロット。
 *  @param[in]     value 書く値。
 */
template <typename MockType> inline void storeSlot(MockType *&slot, MockType *value)
{
#if defined(_MSC_VER)
    (void)_InterlockedExchangePointer(reinterpret_cast<void *volatile *>(&slot), value);
#else
    __atomic_store_n(&slot, value, __ATOMIC_SEQ_CST);
#endif
}

/**
 *  @brief  呼び出し口のガードです。
 *
 *  コンストラクターで数えを増やしてから、スロットを 1 回だけ読みます。
 *  デストラクターで数えを減らします。mock が登録されていなければ数えません。
 *  コピーを禁止します。
 *
 *  @tparam MockType mock の型。
 */
template <typename MockType> class MockCall
{
  public:
    /**
     *  @brief  数えを増やしてスロットを読みます。
     *  @param[in] slot          スロット。
     *  @param[in] function_name 呼び出し口の関数名。静的記憶域の文字列を渡してください。
     */
    MockCall(MockType *&slot, const char *function_name) : mock_(nullptr), name_index_(NO_NAME_INDEX)
    {
        MockSlotState<MockType> &state = mockSlotState<MockType>();

        state.in_flight.fetch_add(1U, std::memory_order_seq_cst);
        mock_ = loadSlot(slot);
        if (mock_ == nullptr)
        {
            state.in_flight.fetch_sub(1U, std::memory_order_seq_cst);
            return;
        }

        ++mockThreadDepth<MockType>();
        for (std::size_t i = 0U; i < MOCK_SLOT_NAME_CAPACITY; ++i)
        {
            const char *expected = nullptr;

            if (state.names[i].compare_exchange_strong(expected, function_name, std::memory_order_seq_cst))
            {
                name_index_ = i;
                break;
            }
        }
    }

    /** @brief 数えを減らします。 */
    ~MockCall()
    {
        if (mock_ == nullptr)
        {
            return;
        }

        MockSlotState<MockType> &state = mockSlotState<MockType>();

        if (name_index_ != NO_NAME_INDEX)
        {
            state.names[name_index_].store(nullptr, std::memory_order_seq_cst);
        }
        --mockThreadDepth<MockType>();
        state.in_flight.fetch_sub(1U, std::memory_order_seq_cst);
    }

    MockCall(const MockCall &) = delete;
    MockCall &operator=(const MockCall &) = delete;

    /** @brief mock が登録されていたかを返します。 */
    explicit operator bool() const
    {
        return mock_ != nullptr;
    }

    /** @brief 読んだ mock を返します。 */
    MockType *operator->() const
    {
        return mock_;
    }

  private:
    static constexpr std::size_t NO_NAME_INDEX = MOCK_SLOT_NAME_CAPACITY;

    MockType *mock_;
    std::size_t name_index_;
};

/**
 *  @brief  MockCall を作ります (TESTFW_MOCK_ACQUIRE の実体です)。
 *  @tparam MockType mock の型。
 *  @param[in] slot          スロット。
 *  @param[in] function_name 呼び出し口の関数名。
 *  @return ガード。
 */
template <typename MockType> inline MockCall<MockType> acquireMockCall(MockType *&slot, const char *function_name)
{
    return MockCall<MockType>(slot, function_name);
}

/**
 *  @brief  mock の解除が実行中の呼び出しを待つ上限 [ms] への参照を返します。
 *
 *  既定は MOCK_DRAIN_LIMIT_MS_DEFAULT です。単体テストが上限を短くするために書き換えます。
 *  テスト以外から書き換えてはなりません。
 *
 *  @return 上限 [ms] への参照。
 */
inline std::atomic<long long> &mockDrainLimitMs()
{
    static std::atomic<long long> limit_ms(MOCK_DRAIN_LIMIT_MS_DEFAULT);

    return limit_ms;
}

/**
 *  @brief  実行中の呼び出しが、自分のスレッドの深さの分を除いて 0 になるまで待ちます。
 *
 *  待ちは `yield` を MOCK_DRAIN_YIELD_COUNT 回、その後は MOCK_DRAIN_SLEEP_US の `sleep_for` の繰り返しで、
 *  `steady_clock` で上限を見ます。mutex と条件変数は使いません。
 *
 *  @tparam MockType mock の型。
 *  @param[in] limit_ms 待ちの上限 [ms]。
 *  @retval true  0 になった。
 *  @retval false 上限を超えた。
 */
template <typename MockType> inline bool drainMockCalls(long long limit_ms)
{
    MockSlotState<MockType> &state = mockSlotState<MockType>();
    const std::size_t own_depth = mockThreadDepth<MockType>();
    const std::chrono::steady_clock::time_point deadline =
        std::chrono::steady_clock::now() + std::chrono::milliseconds(limit_ms);
    int spin = 0;

    while (state.in_flight.load(std::memory_order_seq_cst) > own_depth)
    {
        if (std::chrono::steady_clock::now() >= deadline)
        {
            return false;
        }
        if (spin < MOCK_DRAIN_YIELD_COUNT)
        {
            ++spin;
            std::this_thread::yield();
        }
        else
        {
            std::this_thread::sleep_for(std::chrono::microseconds(MOCK_DRAIN_SLEEP_US));
        }
    }
    return true;
}

/**
 *  @brief  上限を mockDrainLimitMs() にして、実行中の呼び出しを待ちます。
 *  @tparam MockType mock の型。
 *  @retval true  0 になった。
 *  @retval false 上限を超えた。
 */
template <typename MockType> inline bool drainMockCalls()
{
    return drainMockCalls<MockType>(mockDrainLimitMs().load(std::memory_order_seq_cst));
}

/**
 *  @brief  実行中の呼び出しが残っているときの説明文を作ります。
 *
 *  関数名は 32 個までを示し、超えた分は数だけを示します。
 *
 *  @tparam MockType mock の型。
 *  @param[in] own_depth 自分のスレッドの深さ。待ちの対象から除いた数です。
 *  @return 実行中の数と関数名。
 */
template <typename MockType> inline std::string describeInFlightCalls(std::size_t own_depth)
{
    MockSlotState<MockType> &state = mockSlotState<MockType>();
    const std::size_t in_flight = state.in_flight.load(std::memory_order_seq_cst);
    const std::size_t remaining = in_flight > own_depth ? in_flight - own_depth : 0U;
    std::string names;
    std::size_t listed = 0U;

    for (std::size_t i = 0U; i < MOCK_SLOT_NAME_CAPACITY; ++i)
    {
        const char *name = state.names[i].load(std::memory_order_seq_cst);

        if (name != nullptr)
        {
            names += (listed == 0U) ? "" : ", ";
            names += name;
            ++listed;
        }
    }
    if (remaining > listed)
    {
        names += (listed == 0U) ? "" : ", ";
        names += "(" + std::to_string(remaining - listed) + " more call(s) not named)";
    }
    return std::to_string(remaining) + " in-flight call(s)|" + names;
}

// ----- 移行の間だけの切り替え (WBS 4.6 で、この節と unregisterMockInstance の呼び出しを取り除く) -----

/** @brief 上限を超えても失敗にせず、標準エラー出力へ報告する切り替えが有効かを返します。 */
inline bool isDrainReportOnly()
{
    bool enabled = false;
#if defined(_MSC_VER)
    char *value = nullptr;
    std::size_t length = 0U;

    if (_dupenv_s(&value, &length, "TESTFW_MOCK_DRAIN_REPORT_ONLY") == 0 && value != nullptr)
    {
        enabled = std::string(value) == "1";
        std::free(value);
    }
#else
    const char *value = std::getenv("TESTFW_MOCK_DRAIN_REPORT_ONLY");

    enabled = value != nullptr && std::string(value) == "1";
#endif
    return enabled;
}

/**
 *  @brief  上限を超えた待ちを、標準エラー出力へ報告します。
 *  @param[in] slot_name 説明文に出すスロット名。
 *  @param[in] limit_ms  待った時間 [ms]。
 *  @param[in] detail    describeInFlightCalls() の結果。
 */
inline void reportDrainOverrun(const char *slot_name, long long limit_ms, const std::string &detail)
{
    const std::size_t sep = detail.find('|');

    std::fprintf(stderr, "[TESTFW_MOCK_DRAIN_REPORT_ONLY] Mock %s waited %lld ms: %s: %s\n", slot_name, limit_ms,
                 detail.substr(0, sep).c_str(), detail.substr(sep + 1U).c_str());
    std::fflush(stderr);
}

// ----- 移行の間だけの切り替え ここまで -----

template <typename MockType> inline std::size_t &mockInstanceCount()
{
    static std::size_t count = 0U;

    return count;
}

template <typename MockType>
inline void registerMockInstance(MockType *&registered_mock, MockType *instance, const char *slot_name,
                                 const char *file, int line)
{
    std::size_t &count = mockInstanceCount<MockType>();

    if (count != 0U)
    {
        ADD_FAILURE_AT(file, line) << "Only one mock instance may exist for " << slot_name << " at a time.";
    }
    else
    {
        storeSlot(registered_mock, instance);
    }
    ++count;
}

template <typename MockType>
inline void unregisterMockInstance(MockType *&registered_mock, MockType *instance, const char *slot_name,
                                   const char *file, int line)
{
    std::size_t &count = mockInstanceCount<MockType>();

    if (count == 0U)
    {
        ADD_FAILURE_AT(file, line) << "Mock instance count is already zero for " << slot_name << ".";
        return;
    }

    --count;
    if (loadSlot(registered_mock) != instance)
    {
        // 多重生成で拒否された mock など、スロットを持たない mock は待たない。
        return;
    }

    // 先に nullptr を書き、その後に実行中の呼び出しを待つ。
    storeSlot(registered_mock, static_cast<MockType *>(nullptr));

    const long long limit_ms = mockDrainLimitMs().load(std::memory_order_seq_cst);

    if (!drainMockCalls<MockType>(limit_ms))
    {
        const std::string detail = describeInFlightCalls<MockType>(mockThreadDepth<MockType>());

        if (isDrainReportOnly())
        {
            reportDrainOverrun(slot_name, limit_ms, detail);
        }
        else
        {
            const std::size_t sep = detail.find('|');
            const std::string limit_text =
                (limit_ms % 1000LL == 0LL) ? std::to_string(limit_ms / 1000LL) + " s" : std::to_string(limit_ms) + " ms";

            ADD_FAILURE_AT(file, line) << "Mock " << slot_name << " still has " << detail.substr(0, sep) << " after "
                                       << limit_text << ": " << detail.substr(sep + 1U)
                                       << ".\nStop the threads that call the mock before destroying it. The process "
                                          "may crash after this failure.";
        }
    }
}

} // namespace internal
} // namespace testfw

#define TESTFW_REGISTER_MOCK_INSTANCE(mock_slot) \
    ::testfw::internal::registerMockInstance((mock_slot), this, #mock_slot, __FILE__, __LINE__)
#define TESTFW_UNREGISTER_MOCK_INSTANCE(mock_slot) \
    ::testfw::internal::unregisterMockInstance((mock_slot), this, #mock_slot, __FILE__, __LINE__)

/**
 *  @brief  呼び出し口の関数の `__func__` を関数名として、MockCall を作ります。
 *  @param slot スロット (`_mock_X`)。
 */
#define TESTFW_MOCK_ACQUIRE(slot) ::testfw::internal::acquireMockCall((slot), __func__)

/**
 *  @brief  式の形の呼び出し口です。mock があれば `mock_call` を mock に対して呼び、なければ `fallback_call` を評価します。
 *
 *  関数名は、マクロを書いた関数の `__func__` を、ラムダの外で評価して渡します。
 *
 *  @param slot          スロット (`_mock_X`)。
 *  @param mock_call     mock のメンバー関数の呼び出し (例: `f(args)`)。
 *  @param fallback_call mock がないときの実体の呼び出し。
 */
#define TESTFW_MOCK_DISPATCH(slot, mock_call, fallback_call)                                                    \
    ([&, testfw_mock_func_name_ = __func__]() -> decltype(fallback_call) {                                     \
        auto testfw_mock_guard_ = ::testfw::internal::acquireMockCall((slot), testfw_mock_func_name_);         \
        if (testfw_mock_guard_)                                                                                 \
        {                                                                                                       \
            return testfw_mock_guard_->mock_call;                                                               \
        }                                                                                                       \
        return fallback_call;                                                                                   \
    }())

#endif // TESTFW_MOCK_INSTANCE_H
