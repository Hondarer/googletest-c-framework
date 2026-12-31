#ifndef TESTFW_MOCK_TRACE_H
#define TESTFW_MOCK_TRACE_H

#include <test_com.h>

#include <cinttypes>
#include <cstdint>
#include <cstdio>
#include <initializer_list>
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
 *
 *  関数の表から mock を作る場合は、表の実引数の列を testfw::MockTraceFunction に続けて書きます。
 *  実引数の列は `(dest, dest_size, src)` や `()` のように、かっこを含みます。
 *
 *  @code
 *  const testfw::MockTrace trace = testfw::MockTraceFunction(#name) args;
 *  @endcode
 */

namespace testfw
{

/**
 *  @brief  中身を読まずに、アドレスだけを記録する文字列です。mockTraceAddress() で作ります。
 *
 *  `const char *` へ暗黙に変換するため、記録と関数の呼び出しに、同じ実引数の列を使えます。
 */
struct MockTraceAddress
{
    /** @brief 記録するアドレスです。 */
    const char *value;

    /** @brief 関数の実引数に使う文字列を返します。 */
    operator const char *() const
    {
        return value;
    }
};

/**
 *  @brief      中身を記録しない文字列の印を付けます。
 *
 *  終端の NUL がないことがある文字列と、パスワードなど、出力に残さない文字列に使います。
 *  `const char *` のほかのポインターは、印がなくてもアドレスだけを記録します。
 *
 *  @param[in]  value 文字列のアドレス。
 *  @return     アドレスだけを記録する文字列。
 */
inline MockTraceAddress mockTraceAddress(const char *value)
{
    return MockTraceAddress{value};
}

namespace internal
{

/** @brief 数値 1 個を文字列にする領域の大きさ [byte] です。 */
constexpr std::size_t MOCK_TRACE_NUMBER_SIZE = 64U;

/**
 *  @brief  引数または戻り値 1 個を、型によらない形で持ちます。
 *
 *  `const char *` は文字列 (null は `(null)`)、ほかのポインターは 16 進数のアドレス、
 *  整数、列挙型、真偽値は 10 進数、浮動小数点数は `%g` の形、それ以外は `{...}` にします。
 *  配列は、中身を読まずにアドレスにします。
 *
 *  文字列を作る処理を引数の型の組み合わせごとに展開しないよう、型の判定だけをテンプレートにします。
 */
class MockTraceValue
{
  public:
    /**
     *  @brief      値の種類を、型から決めて取り込みます。文字列の中身は読みません。
     *  @param[in]  value 値。
     */
    template <typename T> explicit MockTraceValue(const T &value)
    {
        (void)value;

        using Value = std::decay_t<T>;

        if constexpr (std::is_same_v<Value, MockTraceAddress>)
        {
            setAddress(value.value);
        }
        else if constexpr (std::is_same_v<Value, const char *>)
        {
            kind_ = Kind::text;
            text_ = value;
        }
        else if constexpr (std::is_null_pointer_v<Value>)
        {
            kind_ = Kind::address;
        }
        else if constexpr (std::is_pointer_v<Value>)
        {
            const std::decay_t<decltype(value)> pointer = value;

            setAddress(pointer);
        }
        else if constexpr (std::is_enum_v<Value>)
        {
            setNumber(static_cast<std::underlying_type_t<Value>>(value));
        }
        else if constexpr (std::is_arithmetic_v<Value>)
        {
            setNumber(value);
        }
    }

    /** @brief 記録に出力する文字列を返します。 */
    std::string toString() const
    {
        char number[MOCK_TRACE_NUMBER_SIZE];

        switch (kind_)
        {
        case Kind::text:
            return (text_ != nullptr) ? std::string(text_) : std::string("(null)");

        case Kind::address:
            // %p の書式は OS で異なるため、整数に変換した値を同じ形で出力する。
            (void)std::snprintf(number, sizeof(number), "0x%" PRIx64, unsigned_);
            return number;

        case Kind::signed_integer:
            (void)std::snprintf(number, sizeof(number), "%" PRId64, signed_);
            return number;

        case Kind::unsigned_integer:
            (void)std::snprintf(number, sizeof(number), "%" PRIu64, unsigned_);
            return number;

        case Kind::floating:
            (void)std::snprintf(number, sizeof(number), "%g", floating_);
            return number;

        case Kind::opaque:
        default:
            return "{...}";
        }
    }

  private:
    // 詰め物が入らないよう、ほかのメンバーと同じ大きさにする。
    enum class Kind : std::int64_t
    {
        opaque,
        text,
        address,
        signed_integer,
        unsigned_integer,
        floating
    };

    template <typename Pointer> void setAddress(const Pointer pointer)
    {
        kind_ = Kind::address;
        unsigned_ = static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(pointer));
    }

    template <typename Number> void setNumber(const Number number)
    {
        if constexpr (std::is_floating_point_v<Number>)
        {
            kind_ = Kind::floating;
            floating_ = static_cast<double>(number);
        }
        else if constexpr (std::is_signed_v<Number>)
        {
            kind_ = Kind::signed_integer;
            signed_ = static_cast<std::int64_t>(number);
        }
        else
        {
            kind_ = Kind::unsigned_integer;
            unsigned_ = static_cast<std::uint64_t>(number);
        }
    }

    Kind kind_ = Kind::opaque;
    const char *text_ = nullptr;
    std::int64_t signed_ = 0;
    std::uint64_t unsigned_ = 0U;
    double floating_ = 0.0;
};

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
            appendArguments({internal::MockTraceValue(arguments)...});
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
            trace.appendCaller(caller_file, caller_line, caller_function);
            trace.appendArguments({internal::MockTraceValue(arguments)...});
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
        if (!record_.empty())
        {
            finishValue(internal::MockTraceValue(return_value));
        }
    }

  private:
    /** @brief この関数の記録が指定されているかを返します。 */
    bool isEnabled() const
    {
        return testing::_getTraceLevel(function_name_) > testing::TRACE_NONE;
    }

    /** @brief 呼び出し元を加えます。 */
    void appendCaller(const char *caller_file, const int caller_line, const char *caller_function)
    {
        record_ += " (" + internal::MockTraceValue(caller_file).toString() + ":" + std::to_string(caller_line) + " " +
                   internal::MockTraceValue(caller_function).toString() + ")";
    }

    /** @brief 引数を、1 個目の前は空白、2 個目以降の前は `, ` で区切って加えます。 */
    void appendArguments(const std::initializer_list<internal::MockTraceValue> arguments)
    {
        const char *separator = " ";

        for (const internal::MockTraceValue &argument : arguments)
        {
            record_ += separator;
            record_ += argument.toString();
            separator = ", ";
        }
    }

    /** @brief 出力の詳しさに応じて、戻り値を付けた記録を出力します。 */
    void finishValue(const internal::MockTraceValue &return_value) const
    {
        if (testing::_getTraceLevel(function_name_) >= testing::TRACE_DETAIL)
        {
            (void)std::printf("%s -> %s\n", record_.c_str(), return_value.toString().c_str());
        }
        else
        {
            finish();
        }
    }

    const char *function_name_;
    std::string record_;
};

/**
 *  @brief  関数名を先に受け取り、続けて書いた実引数の列から MockTrace を作ります。
 *
 *  関数の表のマクロで使います。実引数がない関数でも、同じ書き方ができます。
 */
class MockTraceFunction
{
  public:
    /**
     *  @brief      記録する関数の名前を受け取ります。
     *  @param[in]  function_name 関数名。静的記憶域の文字列を渡してください。
     */
    explicit MockTraceFunction(const char *function_name) : function_name_(function_name) {}

    /**
     *  @brief      関数名と引数を読み取ります。
     *  @param[in]  arguments 引数。
     *  @return     呼び出しの記録。
     */
    template <typename... Arguments> MockTrace operator()(const Arguments &...arguments) const
    {
        return MockTrace(function_name_, arguments...);
    }

    /**
     *  @brief      関数名、呼び出し元、引数を読み取ります。
     *  @param[in]  caller_file     呼び出し元のファイル名。
     *  @param[in]  caller_line     呼び出し元の行番号。
     *  @param[in]  caller_function 呼び出し元の関数名。
     *  @param[in]  arguments       引数。
     *  @return     呼び出し元を関数名の後に出力する記録。
     */
    template <typename... Arguments>
    MockTrace withCaller(const char *caller_file, const int caller_line, const char *caller_function,
                         const Arguments &...arguments) const
    {
        return MockTrace::withCaller(caller_file, caller_line, caller_function, function_name_, arguments...);
    }

  private:
    const char *function_name_;
};

} // namespace testfw

#endif // TESTFW_MOCK_TRACE_H
