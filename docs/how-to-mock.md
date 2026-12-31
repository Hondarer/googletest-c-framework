# How to mock

mock 関数を追加するときの共通ルールを示します。

## 用語

- mock
    - ここではテスト ダブル全般を指す総称として扱います。
- override ヘッダー
    - 差し替え前のヘッダーを読み込んだ後に、関数呼び出しを mock へ差し替えるためのヘッダーです。
    - 置換マクロが注入されるのは、ベース名が `TEST_SRCS` に一致するソース (makefw の `makesrc_c_cpp.mk` が `CFLAGS_TEST` / `CXXFLAGS_TEST` + `-D_IN_TEST_SRC` でコンパイルするテスト対象) だけです。テストの `.cc`、mock ライブラリ、`ADD_SRCS` には適用されません。
    - このため `read` / `write` / `close` のような一般名の CRT 関数も、C++ テスト コードとの名前衝突を心配せずにマクロで mock 化できます。
- Mock クラス
    - Google Mock の `MOCK_METHOD` を並べたクラスです。テスト中の振る舞いはここで定義します。
- mock 関数本体
    - 置換マクロの着地点になる関数です。グローバル ポインター経由で Mock クラスへ委譲します。
- 差し替え前の処理、ヘッダー、API
    - mock が委譲する元の処理と、override ヘッダーが読み込む元のヘッダーや API です。「本物」や「実際の処理」とは呼ばず、指す対象に応じて次のように呼びます。

Table: 委譲先と差し替え前のヘッダーの呼び方

| 対象 | 製品コード (`prod`) | libc、OpenSSL などのライブラリ | 特定のライブラリに限らない説明 |
| --- | --- | --- | --- |
| 委譲先の処理 | 製品 (prod) の処理 | libc の処理、OpenSSL の処理 | 差し替え前の処理 |
| ヘッダー | 製品 (prod) のヘッダー | libc のヘッダー、OpenSSL のヘッダー | 差し替え前のヘッダー |
| API | 製品 (prod) の API | libc の API、OpenSSL の API | 差し替え前の API |

## 流れ

1. Mock クラスへ `MOCK_METHOD` を追加します。
2. Mock クラスのコンストラクター、または切り替えメソッドへ `ON_CALL` の既定動作を追加します。
3. 関数本体を実装し、Mock クラスまたは既定処理へ流れる経路を作ります。

## 命名規則

- mock ヘッダー: `mock_<module>.h` または `mock_<lib>.h`
- override ヘッダー: 差し替え前のヘッダーと同じヘッダー名
- 置換先関数名: 対象ライブラリの既存パターンに従います
- 既定処理: `delegate_real_<func>` / `delegate_fake_<func>` など
- グローバル ポインター: `_mock_<lib>`
- Mock クラス: `Mock_<lib>`
- テスト内の Mock オブジェクト変数: 型名をすべて小文字にした識別子 (`Mock_cplat` → `mock_cplat`、`Mock_stdio` → `mock_stdio`)

命名は既存ライブラリと揃えます。新規命名を持ち込まず、同一ライブラリ内の既存パターンに合わせてください。  
変数名 `mock_` や `mock` は、どの Mock クラスかを表さないため使いません。  
判定手順と検証コマンドは [コーディング規範](../../../app/general/docs/coding-guideline.md) の「テストのモック オブジェクト変数」を正とします。

### 試験側の戻り値中継

結果コード以外の戻り値も対象にする点は同じですが、場所で名前を分けます。

Table: 戻り値中継変数の定義場所と役割

| 場所 | 変数 | 役割 |
|---|---|---|
| mock 関数本体 | `mock_ret` | 委譲先の値を受けて返す |
| テスト本体 | `actual_ret` | 試験対象の実際の戻り値を `EXPECT_*` で検証する |

どちらも生産コードの `ret` とは混ぜません。

mock 関数本体は、意味論よりもテンプレート性を優先し、経路に応じて次の 2 形のどちらかに揃えます。

if / else の双方で委譲先を代入する場合は、初期化子を付けません。  
ダミーの初期化子を付けると、代入漏れの経路をコンパイラ警告で見つけにくくなります。

```cpp
T mock_ret;

if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_sample); mock_call)
{
    mock_ret = mock_call->sample_func(...);
}
else
{
    mock_ret = delegate_real_sample_func(...);
}

return mock_ret;
```

既定値を設定し、mock がないときはその値を返す場合は、宣言時の初期化子で既定値を与えます。  
宣言の直後に同じ定数を代入する行は記述しません。

```cpp
T mock_ret = 0;

if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_sample); mock_call)
{
    mock_ret = mock_call->sample_func(...);
}

return mock_ret;
```

テスト本体は、エビデンス用に呼び出しと同じ行で宣言して構いません。

```cpp
int actual_ret = sample_func(...); // [手順]
EXPECT_EQ(SAMPLE_OK, actual_ret);  // [確認]
```

同一テスト関数で複数の戻り値を残すときは、`actual_ret_<区別>` とします。  
`rtc_` 接頭辞は使いません。

```cpp
int actual_ret_open = sample_open(...); // [手順]
int actual_ret_read = sample_read(...); // [手順]
```

テスト本体に `mock_ret` は使いません。そこは mock の中継ではなく、実際の戻り値です。  
`rtc`、`rtc_*`、`ret`、同じ役の `result` も使いません。

対象外は次のとおりです。

- 差し替え前の API の出力引数名 (`gmtime_r` の `struct tm *result` など)
- 生産コードの結果コード変数 (規範本則の `ret` / `result`)

## Mock クラスの追加

`MOCK_METHOD` に、テストから制御したい関数を追加します。

```cpp
MOCK_METHOD(int, sample_func, (int, const char *));
```

- 引数なし関数は空の `()` を使います。
- 可変長引数は、Mock クラスで直接扱える形へ変換して宣言します。

ヘッダーで定義する Mock クラスは、デストラクターを `virtual` で宣言し、`mock_<lib>.cc` だけで定義します。

```cpp
class Mock_sample
{
  public:
    MOCK_METHOD(int, sample_func, (int, const char *));

    Mock_sample();
    virtual ~Mock_sample();
};
```

仮想関数を持たないクラスでは、GCC がクラスのデバッグ情報をヘッダーを取り込む翻訳単位ごとに出力します。  
モック ライブラリは 1 関数を 1 翻訳単位とするため、`MOCK_METHOD` の数と翻訳単位の数の積でデバッグ情報が増えます。  
インラインでない仮想関数を持つクラスでは、その関数を定義する翻訳単位だけがクラスのデバッグ情報を出力します。  
デストラクターを仮想関数とし、その定義を `mock_<lib>.cc` へ置くことで、デバッグ情報を 1 か所へ集めます。  
テストの 1 つの翻訳単位だけで使う Mock クラスは、重複が起きないため対象外です。

## モック ライブラリのビルド設定

app のモックは `test/libsrc/` 配下、testfw のモックは `libsrc/` 配下に置きます。  
多数の `ON_CALL` を並べたコンストラクターのような巨大な関数は、コンパイラの上限を超えることがあります。  
GCC は変数追跡の上限を超えると備考を出力し、MSVC はオブジェクトのセクション数が上限を超えると C1128 で停止します。  
これを防ぐため、上記の配置では Linux で `-fno-var-tracking-assignments`、Windows で `/bigobj` が自動的に付与されます。  
app 側の付与条件と理由は [ビルド構成](../../makefw/docs/build-configurations.md) の「テスト ビルドでの扱い」、testfw 側は `libsrc/makepart.mk` を参照してください。

モックごとの `makepart.mk` で、これらのフラグや変数追跡の上限を個別に指定しません。

app は `test/include_override/` に override ヘッダーを置けます。  
makefw は、テストする app 自身と、その依存先の app の `test/include_override/` を、テスト対象 (`TEST_SRCS`) のコンパイルだけに追加します。  
外部ライブラリの mock 関数へ呼び出し元のファイル名、行番号、関数名を渡す場合は、この方式で呼び出しを mock 関数へ置き換えます。  
override ヘッダー、モック ヘッダー、モック ライブラリは、外部ライブラリを取り込む app の `test/` 配下にまとめて置きます。

## 注入ライフサイクル

テスト Fixture やテスト本体で `Mock_<lib>` を生成すると、そのコンストラクターで `_mock_<lib>` が現在のオブジェクトを指します。  
スコープを抜けるとデストラクターで `nullptr` に戻ります。

同じ `Mock_<lib>` クラスのオブジェクトを同時に複数生成してはいけません。  
mock 関数は `_mock_<lib>` が指す一つのオブジェクトへ委譲するため、複数生成すると期待値を設定したオブジェクトと実際の委譲先が一致しなくなります。  
コンストラクターとデストラクターでは、登録ポインターを直接代入せず、testfw の登録マクロを使用します。

```cpp
Mock_sample::Mock_sample()
{
    TESTFW_REGISTER_MOCK_INSTANCE(_mock_sample);
}

Mock_sample::~Mock_sample()
{
    TESTFW_UNREGISTER_MOCK_INSTANCE(_mock_sample);
}
```

`TESTFW_REGISTER_MOCK_INSTANCE` はクラスごとの生成数を検査し、同じクラスの 2 個目が存在する場合は Google Test の非致命的失敗を記録します。  
多重生成を検出した場合も、先に生成されたオブジェクトの登録を維持します。  
テストから `_mock_<lib>` を直接設定または解除してはいけません。

```cpp
TEST_F(MyTest, example)
{
    Mock_sample mock_sample;

    EXPECT_CALL(mock_sample, sample_func(_, _)).Times(1);

    /* テスト対象コード */
}
```

この構造により、mock の注入と解放はオブジェクトの生存期間に従います。

## 呼び出し口のガードと破棄の待ち

mock 関数本体では、`_mock_<lib>` を直接比較して参照せず、`framework/testfw/include/mock_instance.h` が提供するガード (`TESTFW_MOCK_ACQUIRE` または `TESTFW_MOCK_DISPATCH`) を使用します。

### ガードの役割と呼び出し口の形

`TESTFW_MOCK_ACQUIRE(slot)` は、`testfw::internal::MockCall` ガードを生成します。  
コンストラクターで実行中の呼び出し数を増やしてからスロットを 1 回だけ読み、デストラクターで数を戻します。  
mock が登録されていなければ数えません。  
コピーは禁止されています。

通常の `if` 分岐では、ガードを初期化子に持つ `if` 文を使用し、then 部では `_mock_<lib>->` の代わりに `mock_call->` を経由して呼び出します。

```cpp
if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_sample); mock_call)
{
    mock_ret = mock_call->sample_func(...);
}
else
{
    mock_ret = delegate_real_sample_func(...);
}
```

ガードは `if` と `else` の終わりで解放されます。  
後続のトレース出力はガードの外に配置し、実行中の数に含めません。

三項演算子のような式の形の呼び出し口では、`TESTFW_MOCK_DISPATCH(slot, mock_call, fallback_call)` を使用します。

```cpp
return TESTFW_MOCK_DISPATCH(_mock_sample, sample_func(file, line, func, arg),
                            delegate_real_sample_func(file, line, func, arg));
```

第 2 引数には mock のメンバー関数の呼び出し式 (`sample_func(...)`)、第 3 引数には mock が未登録のときの呼び出し式 (`delegate_real_sample_func(...)`) を渡します。  
関数名は、マクロを記述した関数の `__func__` をラムダの外で評価して渡されます。

### 破棄の待ちと上限

`TESTFW_UNREGISTER_MOCK_INSTANCE` は、先にスロットへ `nullptr` を書き込み、その後に実行中の呼び出しが 0 になるまで待ちます。  
実体ライブラリ内からの再入や mock のアクション内からの破棄に対応するため、自分のスレッドが呼び出し口の中にいる深さの分は待ちの対象から除外します。

待ちの上限は 10 秒です。  
上限を超えると、`ADD_FAILURE_AT` でテストを失敗にし、スロット名、実行中の数、実行中の関数名 (32 個まで、超えた分は数のみ) を出力してデストラクターを続行します。

```text
Mock _mock_sample still has 1 in-flight call(s) after 10 s: sample_func.
Stop the threads that call the mock before destroying it. The process may crash after this failure.
```

順序一貫 (`seq_cst`) の順序規則と待機アルゴリズムの詳細は、`framework/testfw/include/mock_instance.h` のコメントを参照してください。

### ガードが前提とするテストの書き方

ガードと破棄の待ちは、次の 2 点を前提にしています。

- mock の生成と破棄は、テストの本体のスレッドで行います。
- 失敗の注入 (`WillOnce` などで返す値を変える設定) を別のスレッドが消費するテストでは、そのスレッドを止めてから注入を変えます。

### 上限を超えたときの直し方

待ちの上限を超えるのは、別のスレッドが mock の既定の委譲経由で実体の長い待ち処理 (`poll`、`accept`、`pthread_cond_wait` など) に入ったまま mock を破棄する場合です。  
mock を破棄する前に、その mock を呼び出すスレッドを止めてください。

### 戻らない関数の形

`longjmp` などで戻らない関数は、mock の呼び出しの間だけガードで数え、実体の呼び出しはガードを解放した後に行います。  
mock の既定動作は、実体へ委譲せずに固定値 (`0` など) を返す設定にします。

```cpp
extern "C" int mock_sample_noreturn(const char *caller_file, int caller_line, const char *caller_function,
                                    sample_ctx *ctx)
{
    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_sample); mock_call)
    {
        (void)mock_call->sample_noreturn(caller_file, caller_line, caller_function, ctx);
    }

    // 実体は longjmp で戻らないため、ガードを解放してから呼び出す。
    return delegate_real_sample_noreturn(caller_file, caller_line, caller_function, ctx);
}
```

この形では、C++ のフレームを `longjmp` で飛び越えることがなく、呼び出し元の振る舞いは実体と変わりません。

## 呼び出しの記録

mock は、テストが `setTraceLevel()` で指定した関数の呼び出しを標準出力へ記録します。  
既定では何も出力しません。  
記録の処理は `framework/testfw/include/mock_trace.h` の `testfw::MockTrace` にまとめています。  
API 表から作る mock と、ライブラリの関数を 1 つずつ実装する mock は、独自の `printf` を書かずにこの処理を使用します。

```text
  > cplat_strcpy 0x7ffd1a20, 16, abc -> 0
```

`TRACE_INFO` では関数名と引数、`TRACE_DETAIL` では戻り値も出力します。  
呼び出し元を受け取る mock では、関数名の後に `(ファイル名:行番号 関数名)` を出力します。

Table: 引数と戻り値の表し方

| 型 | 表し方 | 例 |
| --- | --- | --- |
| `const char *` | 文字列。null は `(null)` | `abc` |
| ほかのポインター (`char *`、`wchar_t *`、関数を含む) | アドレス。null は `0x0` | `0x7ffd1a20` |
| 整数、列挙型、真偽値 | 10 進数 | `16` |
| 浮動小数点数 | `%g` の形 | `1.5` |
| 値で渡す構造体、参照で渡すオブジェクト | 中身を出さない | `{...}` |

`char *` は書き込み先のことが多く、呼び出しの前に中身が決まっていないため、アドレスだけを出力します。

次の `const char *` は、`testfw::mockTraceAddress()` で印を付けて、アドレスだけを出力します。

- 長さを別の引数で受け取り、終端の NUL がないことがある文字列
- パスワードなど、テストのログと結果の文書に残さない文字列

印を付けた値は `const char *` へ暗黙に変換されるため、記録と関数の呼び出しに同じ実引数の列を使えます。

```cpp
#define MOCK_SAMPLE_RET(type, name, params, args, matchers) \
    MOCK_WEAK_IMPL(type, name, MOCK_SAMPLE_EXPAND params) \
    { \
        const testfw::MockTrace trace = testfw::MockTraceFunction(#name) args; \
        type mock_ret; \
        /* mock または実関数を呼び出し、mock_ret に受ける。 */ \
        trace.finish(mock_ret); \
        return mock_ret; \
    }

MOCK_SAMPLE_RET(int, sample_find, (const char *text, size_t size), (testfw::mockTraceAddress(text), size), (_, _))
```

- 文字列は呼び出しの中で解放または変更されることがあるため、`MockTrace` は関数を呼ぶ前に作ります。
- 関数名は `#name` のように、テストが `setTraceLevel()` に渡す名前を指定します。`MOCK_WEAK_IMPL` で定義した関数の `__func__` は、Windows では `_mock_impl_` が付いた名前になります。
- 戻らない関数は、呼び出す前に `finish()` を呼び出します。

## 実装時の共通確認項目

- 置換対象の関数と `MOCK_METHOD` のシグネチャが一致していること
- `ON_CALL` の既定動作が追加されていること
- ヘッダーで定義する Mock クラスのデストラクターが `virtual` で、`mock_<lib>.cc` だけで定義されていること
- `_mock_<lib>` の設定と解除に `TESTFW_REGISTER_MOCK_INSTANCE` と `TESTFW_UNREGISTER_MOCK_INSTANCE` を使用していること
- 呼び出し口で `TESTFW_MOCK_ACQUIRE` または `TESTFW_MOCK_DISPATCH` のガードを使用し、then 部で `mock_call->` を経由して呼び出していること
- 記録の形が [呼び出しの記録](#呼び出しの記録) に従っていること。testfw の標準ライブラリ mock では、同じライブラリの既存の実装と揃っていること
- 新しい mock が既存のテスト ビルド経路で参照される配置に置かれていること
- モックごとの `makepart.mk` で変数追跡や `/bigobj` を個別に指定していないこと

## mock ライブラリの恒久テスト

mock ライブラリごとに、生成した呼び出し経路を確かめる恒久テストを 1 つ置きます。  
テスト ディレクトリ名は `mock<ライブラリ名>Test` (例: `mockZlibTest`、`mockLibcTest`) とします。  
この中に、未登録時、既定の `ON_CALL`、`EXPECT_CALL` による差し替えの各経路を検証する少数のケースをまとめます。

Table: 恒久テストと API 表の分担

| 確認の対象 | 確認する場所 |
| --- | --- |
| 全関数の名前と型 | API 表と、同じ表を展開する `exportTest` |
| 実関数への委譲と差し替えの代表的な経路 | `mock<ライブラリ名>Test` |
| 製品の動作 (mock による失敗の注入を含む) | 製品の各テスト |

表の全関数を同じ手順で確かめられる場合は、`mock<ライブラリ名>Test` でも表を展開し、全関数の委譲と差し替えを確認します。

特定の関数の mock だけを確かめる専用のテストは残しません。  
mock を追加または変更したときに関数ごとの動作を確かめた場合は、確認後に削除します。

API 表を持たない mock では、表からの生成はありません。  
恒久テストでは、未登録時、既定の `ON_CALL`、`EXPECT_CALL` による差し替えの各経路を、その mock の現在の実装どおりに確かめます。  
未登録時や既定の `ON_CALL` が実関数ではなく偽の実装や固定値を返す mock では、その値を期待値とします。

`framework/testfw` 配下のテストには `app/makepart.mk` が適用されません。  
テストの `makepart.mk` で `LINK_TEST = 1` と mock ライブラリの `LIBSDIR` を指定します。

## app mock の弱リンク

app の関数と同名のラッパーを提供する場合は、`testfw.h` の `MOCK_WEAK_IMPL` を使用します。  
関数へ `WEAK_ATR` を直接付けません。

`MOCK_WEAK_IMPL` は、Linux の弱定義と Windows の `/ALTERNATENAME` に必要な実装シンボルを生成します。  
MSVC でそのオブジェクトが静的ライブラリから取り込まれない場合は、mock の公開ヘッダーに `/INCLUDE:_mock_impl_<func>` を追加します。  
real delegate が同じオブジェクトを直接参照する構成では、追加の `/INCLUDE` は不要です。

ライブラリ固有の保持用マクロがある場合は、そのマクロを公開ヘッダーへ集約します。  
同じ pragma を各関数の `.cc` へ重複して記載しません。  
テスト翻訳単位が mock ヘッダーをインクルードすることで、ヘッダーが指定する `/INCLUDE` と `/ALTERNATENAME` がリンカーへ渡され、Windows で実装オブジェクトが取り込まれます。テスト側でのインクルード要件は [how-to-test.md](how-to-test.md) を参照してください。

## 既存のテストへ影響する変更

新しい関数を置換対象へ追加すると、既存のテストが影響を受ける場合があります。追加後は全体のビルドとテストで確認してください。

### mock_libc をリンクしていないテストが未解決シンボルで失敗する

`include_override` は `mock_libc` のリンク有無に関係なく、`TEST_SRCS` に指定したすべてのソースへ適用されます。  
そのため、新しく置換対象にした関数を呼び出すソースを持つテストは、`mock_<lib>` をリンクしていないと `mock_<func>` が未解決になります。

追加前に、対象関数を呼び出すソースを持ち、かつ `mock_<lib>` をリンクしていないテストを洗い出してください。該当したテストには `LIBS += mock_<lib>` と、必要になった理由をコメントで追加します。

### 新設した override ヘッダーは既存の依存ファイルに反映されない

`.d` ファイルには、その時点で実際に取り込まれたヘッダーのパスが記録されます。  
`include_override/` へ新しいヘッダーを追加しても、既存の `.d` には差し替え前のヘッダー (`/usr/include/...` など) しか記録されていないため、対象のソースは再コンパイルされません。

この状態ではテストは成功しますが、置換が効かないまま古いオブジェクトが使われ、狙った分岐に到達しません。override ヘッダーを新設したときは、影響範囲の `obj/` を削除してから再ビルドしてください。

> [!NOTE]
> カバレッジが上がらない、`EXPECT_CALL` が「呼び出されなかった」で失敗する、という形で現れます。
> モックの実装を疑う前に、対象のオブジェクトが再コンパイルされているかを確認してください。

### 複数の override ヘッダーで 1 つのモック ヘッダーを共有する場合

`<lib>/a.h` と `<lib>/b.h` のように、複数の override ヘッダーが同じモック ヘッダーを参照する構成では、`_IN_OVERRIDE_HEADER_*` フラグの扱いに注意が必要です。

モック ヘッダーの先頭で対象ライブラリのヘッダーを無条件に取り込むと、もう一方の override ヘッダーが同じフラグを `#undef` して、置換マクロが定義されないまま処理が進みます。

```c
/* override 経由の場合、対象ライブラリのヘッダーは include_override 側で取り込み済みである */
#ifndef _IN_OVERRIDE_HEADER_LIB_H
    #include <lib/a.h>
    #include <lib/b.h>
#endif
```

> [!NOTE]
> 置換が無効になると、C のソースをコンパイルしているのに Mock クラス側の分岐が選ばれ、`algorithm が見つかりません` のような C++ 標準ライブラリのエラーになります。
> 症状から原因が読み取りにくいため、この構成を採るときは最初からガードを入れてください。

### Windows SDK のヘッダーを取り込むモック ヘッダー

`bcrypt.h` のように `windows.h` の型を前提とするヘッダーのモックでは、テスト コード側から取り込む場合に限り、`winsock2.h`、`ws2tcpip.h`、`windows.h` の順に取り込んでから対象のヘッダーを取り込みます。  
override ヘッダー経由の場合は何も取り込みません。製品のソースは、openssl のヘッダーから `windows.h` を経て対象のヘッダーへ至るなど、`winsock.h` を取り込み済みのことがあり、ここで `winsock2.h` を取り込むと型の再定義で失敗するためです。

```c
#ifndef _IN_OVERRIDE_HEADER_BCRYPT_H
    #ifndef WIN32_LEAN_AND_MEAN
        #define WIN32_LEAN_AND_MEAN
    #endif
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #include <windows.h>
    #include <bcrypt.h>
#endif
```

## Windows の時計 mock

Windows の時計関数は、`include_override/windows.h` から `include/mock_windows.h` を取り込み、呼び出し元のファイル名、行番号、関数名を付けて置換します。

Table: Windows の時計 mock と fake delegate の動作

| OS 関数 | mock 関数 | fake delegate の動作 |
|---|---|---|
| `GetTickCount64()` | `mock_GetTickCount64()` | 0 を返す |
| `GetSystemTimeAsFileTime()` | `mock_GetSystemTimeAsFileTime()` | 出力をゼロにする |
| `GetSystemTimePreciseAsFileTime()` | `mock_GetSystemTimePreciseAsFileTime()` | 出力をゼロにする |
| `QueryUnbiasedInterruptTimePrecise()` | `mock_QueryUnbiasedInterruptTimePrecise()` | 出力をゼロにする |
| `QueryPerformanceCounter()` | `mock_QueryPerformanceCounter()` | カウンターを 0 にして成功を返す |
| `QueryPerformanceFrequency()` | `mock_QueryPerformanceFrequency()` | 周波数を 1,000,000,000 [Hz] にして成功を返す |

`Mock_windows` の既定動作と mock 未注入時の呼び出しは、実関数へ委譲します。  
`switch_to_mock_time()` は表の fake delegate へ、`switch_to_real_time()` は real delegate へ切り替えます。  
高分解能の時計の fake delegate は時刻を進めません。経過時間を制御する場合は、呼び出しごとのカウンター値を設定します。

## 参照例

- Mock クラス
    - `../include/mock_stdio.h`
    - `../include/mock_unistd.h`
    - `../include/mock_systemd.h` (Linux 専用、`libmock_systemd.a`、`SKIP_BUILD = WINDOWS`)
- override ヘッダー
    - `../include_override/stdio.h`
    - `../include_override/unistd.h`
    - `../include_override/io.h` (Windows の `_close` / `_read` など。`mock_unistd.h` と共用)
    - `../include_override/systemd/` (`sd-bus.h`、`sd-daemon.h`、`sd-event.h`)
- 関数実装
    - `../libsrc/mock_libc/`
    - `../libsrc/mock_systemd/` (独立静的ライブラリ、`SKIP_BUILD = WINDOWS`)
