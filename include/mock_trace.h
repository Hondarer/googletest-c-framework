#ifndef TESTFW_MOCK_TRACE_H
#define TESTFW_MOCK_TRACE_H

#include <test_com.h>

#include <cinttypes>
#include <cstdint>
#include <cstdio>
#include <string>
#include <type_traits>

/**
 *  @file   mock_trace.h
 *  @brief  mock の呼び出しを、型に応じた同じ形で記録する共通の処理です。
 *
 *  テストが `setTraceLevel()` で指定した関数だけを標準出力へ記録します。既定では何も出力しません。
 *
 *  @code
 *    > cplat_strcpy 0x7ffd1a20, 16, abc -> 0
 *  @endcode
 *
 *  @par    使い方
 *  関数を呼ぶ前に testfw::MockTrace を作り、呼んだ後に MockTrace::finish() を 1 回呼び出します。
 *  文字列の引数は、呼び出しの中で解放または変更されることがあるため、MockTrace を作った時点で読み取ります。
 *
 *  @code
 *  testfw::MockTrace trace("cplat_strcpy", dest, dest_size, src);
 *  const int ret = delegate_real_cplat_strcpy(dest, dest_size, src);
 *  trace.finish(ret);
 *  @endcode
 */

namespace testfw
{

/** @brief 中身を読まずに、アドレスだけを記録する引数です。mockTraceAddress() で作ります。 */
struct MockTraceAddress
{
    /** @brief 記録するアドレスです。 */
    const void *value;
};

/**
 *  @brief      中身を記録しない引数の印を付けます。
 *
 *  終端の NUL がないことがある文字列と、パスワードなど、出力に残さない文字列に使います。
 *
 *  @param[in]  value 引数のアドレス。
 *  @return     アドレスだけを記録する引数。
 */
inline MockTraceAddress mockTraceAddress(const void *value)
{
    return MockTraceAddress{value};
}

namespace internal
{

/** @brief 数値 1 個を文字列にする領域の大きさ [byte] です。 */
constexpr std::size_t MOCK_TRACE_NUMBER_SIZE = 64U;

/**
 *  @brief      値を、型に応じて文字列にします。
 *
 *  @tparam     T 値の型。
 *  @param[in]  value 値。
 *  @return     `const char *` は文字列 (null は `(null)`)、ほかのポインターは 16 進数のアドレス、
 *              整数、列挙型、真偽値は 10 進数、浮動小数点数は `%g` の形、それ以外は `{...}`。
 *              配列は、中身を読まずにアドレスにします。
 */
template <typename T> std::string mockTraceText([[maybe_unused]] const T &value)
{
    using Value = std::decay_t<T>;

    if constexpr (std::is_same_v<Value, MockTraceAddress>)
    {
        return mockTraceText(value.value);
    }
    else if constexpr (std::is_same_v<Value, const char *>)
    {
        const char *text = value;

        return (text != nullptr) ? std::string(text) : std::string("(null)");
    }
    else if constexpr (std::is_null_pointer_v<Value>)
    {
        return "0x0";
    }
    else if constexpr (std::is_enum_v<Value>)
    {
        return mockTraceText(static_cast<std::underlying_type_t<Value>>(value));
    }
    else if constexpr (std::is_pointer_v<Value> || std::is_arithmetic_v<Value>)
    {
        char text[MOCK_TRACE_NUMBER_SIZE];

        if constexpr (std::is_pointer_v<Value>)
        {
            // %p の書式は OS で異なるため、整数に変換して同じ形で出力する。
            const std::decay_t<decltype(value)> pointer = value;

            (void)std::snprintf(text, sizeof(text), "0x%" PRIxPTR, reinterpret_cast<std::uintptr_t>(pointer));
        }
        else if constexpr (std::is_floating_point_v<Value>)
        {
            (void)std::snprintf(text, sizeof(text), "%g", static_cast<double>(value));
        }
        else if constexpr (std::is_signed_v<Value>)
        {
            (void)std::snprintf(text, sizeof(text), "%" PRId64, static_cast<std::int64_t>(value));
        }
        else
        {
            (void)std::snprintf(text, sizeof(text), "%" PRIu64, static_cast<std::uint64_t>(value));
        }

        return text;
    }
    else
    {
        return "{...}";
    }
}

} // namespace internal

/**
 *  @brief  mock の 1 回の呼び出しの記録です。
 *
 *  `TRACE_INFO` では関数名と引数、`TRACE_DETAIL` では戻り値も出力します。
 *  指定されていない関数では、引数を読まず、何も出力しません。
 */
class MockTrace
{
  public:
    /**
     *  @brief      関数名と引数を読み取ります。
     *  @param[in]  function_name 関数名。`setTraceLevel()` に渡す名前です。静的記憶域の文字列を渡してください。
     *  @param[in]  arguments     引数。mock の仮引数を、宣言の順に渡してください。
     */
    template <typename... Arguments>
    explicit MockTrace(const char *function_name, const Arguments &...arguments) : function_name_(function_name)
    {
        if (isEnabled())
        {
            record_ = std::string("  > ") + function_name;
            appendArguments(arguments...);
        }
    }

    /**
     *  @brief      関数名、呼び出し元、引数を読み取ります。
     *  @param[in]  caller_file     呼び出し元のファイル名。
     *  @param[in]  caller_line     呼び出し元の行番号。
     *  @param[in]  caller_function 呼び出し元の関数名。
     *  @param[in]  function_name   関数名。静的記憶域の文字列を渡してください。
     *  @param[in]  arguments       引数。
     *  @return     呼び出し元を関数名の後に出力する記録。
     */
    template <typename... Arguments>
    static MockTrace withCaller(const char *caller_file, const int caller_line, const char *caller_function,
                                const char *function_name, const Arguments &...arguments)
    {
        MockTrace trace(function_name);

        if (trace.isEnabled())
        {
            trace.record_ += " (" + internal::mockTraceText(caller_file) + ":" + internal::mockTraceText(caller_line) +
                             " " + internal::mockTraceText(caller_function) + ")";
            trace.appendArguments(arguments...);
        }

        return trace;
    }

    /** @brief 戻り値のない関数の記録を出力します。 */
    void finish() const
    {
        if (!record_.empty())
        {
            (void)std::printf("%s\n", record_.c_str());
        }
    }

    /**
     *  @brief      戻り値のある関数の記録を出力します。
     *  @param[in]  return_value 戻り値。
     */
    template <typename T> void finish(const T &return_value) const
    {
        if (record_.empty())
        {
            return;
        }

        if (testing::_getTraceLevel(function_name_) >= testing::TRACE_DETAIL)
        {
            (void)std::printf("%s -> %s\n", record_.c_str(), internal::mockTraceText(return_value).c_str());
        }
        else
        {
            finish();
        }
    }

  private:
    /** @brief この関数の記録が指定されているかを返します。 */
    bool isEnabled() const
    {
        return testing::_getTraceLevel(function_name_) > testing::TRACE_NONE;
    }

    /** @brief 引数を、1 個目の前は空白、2 個目以降の前は `, ` で区切って加えます。 */
    template <typename... Arguments> void appendArguments(const Arguments &...arguments)
    {
        [[maybe_unused]] const char *separator = " ";

        ((record_ += separator, record_ += internal::mockTraceText(arguments), separator = ", "), ...);
    }

    const char *function_name_;
    std::string record_;
};

} // namespace testfw

#endif // TESTFW_MOCK_TRACE_H
