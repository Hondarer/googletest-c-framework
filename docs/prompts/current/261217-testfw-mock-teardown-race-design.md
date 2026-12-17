<!--
生成元: agree-before-implement スキル
文書種別: 最終仕様 (design)
最終更新日時: 2026-12-17 21:53:27 JST
最終更新エージェント: claude code / セッション ID: session_01KJc53T1R1GDcwNHSVt5a4a
稼働 OS: Linux (WSL)
上流文書: `261217-testfw-mock-teardown-race-overview.md`、`261217-testfw-mock-teardown-race-discussion.md`、`261217-testfw-mock-teardown-race-lightadr.md` (削除あり)
再開手順: 作業前に agree-before-implement スキル (`SKILL.md`) を読み込んでください (正規のスキル配置先に見つからない場合は、ワークスペースや環境内のパスから探索してください)。上流の `overview.md` がある場合はそこから進行位置を確認し、なければ単体の最終仕様として扱います。
-->

# 261217 mock の破棄の競合 最終仕様

## 目的と範囲

### 目的

mock の破棄と、別のスレッドからの mock の呼び出しが重ならないようにします。mock を破棄する側は、登録を解除した後に、実行中の呼び出しが終わるのを待ちます。テストを書く人が、スレッドと mock の寿命の関係を意識せずに済むことを目的とします。

> [!NOTE]
> 対策の前は、mock のデストラクターの途中に別のスレッドが呼び出し口を通ると、`ON_CALL` の消えた mock が既定値を返していました。cplat の `ipcClientTest` では、`cplat_local_lock_lock` が何もせずに 0 を返し、ロックを取らないまま実体の unlock が呼ばれて mutex の利用数がずれ、`TearDown` の mutex の破棄が `CPLAT_ABORT` になりました。

### 適用範囲

- testfw の共通の仕組み (`framework/testfw/include/mock_instance.h`) と、その単体テスト
- すべての mock の呼び出し口。手書きで 1,269 か所、マクロの展開を含めて 2,073 か所です。

Table: 移行の対象の mock

| 場所 | mock | 手書き | マクロの展開 |
| --- | --- | ---: | ---: |
| framework/testfw | `mock_libc` (Linux の libc、Windows API、winsock)、`mock_libssh`、`mock_systemd` | 437 | 0 |
| app/cplat | `mock_cplat`、`mock_cplat_ipc` | 616 | 103 |
| app/porter | `mock_porter` | 183 | 0 |
| app/calc、cjson、lua、sqlite、zlib、openssl | 各 mock | 33 | 701 |

- テストの中の独自の呼び出し口 (`app/cplat/test/src/libcplatTest/net/endpointTest/endpointTest.cc` の `s_mock_socket_internal`)
- cplat の `ipcClientTest.cc` の、サーバーの稼働中に mock を作る 6 つのテスト
- 共通の仕組みの導入で、破棄の待ちが起きる既存のテスト
- mock の作り方の文書と、mock を作る 4 つのスキル

### 対象外

- `framework/testfw/libsrc/mock_syslog` (呼び出し口を持たず、`LD_PRELOAD` で `syslog()` を置き換えます)
- `mockInstanceCount` のアトミック化 (mock の生成と破棄は、テストの本体のスレッドだけが行う前提を変えません)
- 負荷の試験の CI の定期のジョブ

## 共通の仕組み

### 構成

`framework/testfw/include/mock_instance.h` に、次の要素を置きます。名前空間は既存の `testfw::internal` です。

Table: 共通の仕組みの要素

| 要素 | 役割 |
| --- | --- |
| `MockSlotState<MockType>` | mock の型ごとの状態。実行中の呼び出しの数 (`std::atomic<std::size_t>`) と、実行中の関数名の記録 (`std::atomic<const char *>` の 32 個の配列) を持ちます。関数内の静的変数で、静的記憶域のゼロ初期化だけで初期化し、動的な初期化を持ちません。 |
| `mockThreadDepth<MockType>()` | 自分のスレッドが、その型の呼び出し口の中にいる深さ (`thread_local`)。Linux で実体のライブラリの中から同じ mock の呼び出し口へ再入する場合と、mock のアクションの中から mock を破棄する場合に、自分のスレッドの分を待ちの対象から除くために使います。 |
| `loadSlot`、`storeSlot` | `_mock_X` の読み書きを、順序一貫 (`seq_cst`) のアトミックな操作で行います。`_mock_X` の型は普通のポインターのままです。GCC では `__atomic_load_n` と `__atomic_store_n`、MSVC では `_InterlockedCompareExchangePointer` と `_InterlockedExchangePointer` を使います。 |
| `MockCall<MockType>` | 呼び出し口のガード。コンストラクターで数えを増やしてから `_mock_X` を 1 回だけ読み、デストラクターで数えを減らします。mock が登録されていなければ数えません。コピーを禁止します。`explicit operator bool` と `operator->` を持ちます。 |
| `drainMockCalls<MockType>()` | 実行中の呼び出しが、自分のスレッドの深さの分を除いて 0 になるまで待ちます。待ちは、`yield` を 64 回、その後は 200 マイクロ秒の `sleep_for` の繰り返しで、`steady_clock` で上限を見ます。mutex と条件変数は使いません。 |
| `TESTFW_MOCK_ACQUIRE(slot)` | 呼び出し口の関数の `__func__` を関数名として、`MockCall` を作ります。 |
| `TESTFW_MOCK_DISPATCH(slot, mock_call, fallback_call)` | 式の形の呼び出し口 (三項演算子の置き換え) のためのマクロ。関数名は、マクロを書いた関数の `__func__` を、ラムダの外で評価して渡します。 |

### 順序の規則

呼び出し側と解除側は、次の順序で操作します。4 つの操作をすべて順序一貫にします。片側だけを取得と解放の順序にすると、この組の順序が保証されません。

```mermaid
sequenceDiagram
    participant C as 呼び出し側のスレッド
    participant S as スロット _mock_X と数え
    participant D as mock を破棄するスレッド
    C->>S: 1. 数えを増やす
    C->>S: 2. _mock_X を読む (nullptr なら数えを戻して実体へ)
    D->>S: 3. _mock_X に nullptr を書く
    D->>S: 4. 数えが 0 (自分の深さの分を除く) になるまで待つ
    C->>S: 5. mock の呼び出しが終わったら数えを減らす
    D->>D: 6. mock のオブジェクトを破棄する
```

Figure: 呼び出しと破棄の順序

呼び出し側が `nullptr` でないポインターを読んだなら、その数えは解除側の待ちに見えます。呼び出し側が `nullptr` を読んだなら、mock を使わずに実体へ委譲します。

### 解除と待ち

`unregisterMockInstance` は、既存の処理に続けて次を行います。

1. `storeSlot` で、スロットに `nullptr` を書きます。
2. `drainMockCalls` で、上限 10 秒まで待ちます。
3. 上限を超えたら、`ADD_FAILURE_AT(file, line)` でテストを失敗にし、待たずにデストラクターを続けます。

失敗のメッセージには、スロットの名前、実行中の関数名、実行中の数、以後に破棄済みの mock を参照して異常終了するおそれがあることを含めます。関数名の記録が 32 個を超えた分は、名前を出さずに数だけを示します。

```text
Mock _mock_cplat still has 1 in-flight call(s) after 10 s: cplat_local_lock_lock.
Stop the threads that call the mock before destroying it. The process may crash after this failure.
```

> [!NOTE]
> 待ちの上限は、CI の負荷で通常の呼び出しが遅れても誤検出しない大きさとして 10 秒にしています。上限を超えるのは、別のスレッドが mock の既定の委譲で実体の長い待ち (`poll`、`accept`、`pthread_cond_wait`、`cplat_sleep` など) に入ったまま mock を破棄するテストです。直し方は、mock を破棄する前に、そのスレッドを止めることです。

### 移行の間だけの切り替え

既存のテストで待ちが起きる箇所を 1 回の全体のテストで洗い出すため、実装の途中だけ、上限を超えても失敗にせず、待った時間と関数名を標準エラー出力に出す切り替えを置きます。切り替えは環境変数 `TESTFW_MOCK_DRAIN_REPORT_ONLY` が `1` のときに有効にします。該当するテストを直した後、切り替えと環境変数の扱いをコードから取り除きます。最終形には残しません。

## 呼び出し口の形

### 規則 A: if の判定のガード

`if (_mock_X != nullptr)` の判定を、ガードを初期化に持つ `if` に置き換え、then 部の `_mock_X->` を `mock_call->` に置き換えます。`if` と `else` の骨格、後処理、トレースの出力は変えません。

```cpp
MOCK_WEAK_IMPL(void, cplat_call_once, cplat_once_flag *flag, cplat_once_fn func)
{
    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_cplat); mock_call)
    {
        mock_call->cplat_call_once(flag, func);
    }
    else
    {
        delegate_real_cplat_call_once(flag, func);
    }
    ...
}
```

ガードは `if` と `else` の終わりで解放されます。後ろのトレースの出力は数えに含めません。トレースは、戻り値と引数だけを使い、mock のオブジェクトを使いません。

対象の形は、`else` のあるものとないもの、then 部で `return` するもの、`else if` の連鎖の一部のもの、マクロの継続行 (`\`) の中のものを含みます。マクロの中では、行末の `\` を保ちます。

### 規則 B: 三項演算子

`(_mock_X != nullptr) ? _mock_X->f(args) : delegate_real_f(args)` を、`TESTFW_MOCK_DISPATCH(_mock_X, f(args), delegate_real_f(args))` に置き換えます。

```cpp
return TESTFW_MOCK_DISPATCH(_mock_unistd, execve(file, line, func, path, argv, envp),
                            delegate_real_execve(file, line, func, path, argv, envp));
```

### 戻らない関数

`lua_error` と `luaL_error` (app/lua) は、C でビルドした Lua の実体が `longjmp` で戻ります。この 2 つの呼び出し口は、mock の呼び出しの間だけ数え、実体の呼び出しはガードを解放した後に行います。mock の既定の動作は、実体へ委譲せずに 0 を返す動作にします。

```cpp
extern "C" int mock_lua_app_lua_error(const char *caller_file, int caller_line, const char *caller_function,
                                      lua_State *L)
{
    if (auto mock_call = TESTFW_MOCK_ACQUIRE(_mock_lua); mock_call)
    {
        (void)mock_call->lua_app_lua_error(caller_file, caller_line, caller_function, L);
    }

    // 実体は longjmp で戻らないため、ガードを解放してから呼ぶ。
    return delegate_real_lua_app_lua_error(caller_file, caller_line, caller_function, L);
}
```

`lua_error` は、Lua の関数一覧のヘッダー (`app/lua/test/include/mock_lua_api_table.h`) の中で、戻らない関数のための別のマクロ (`MOCK_LUA_NORETURN`) で定義します。`luaL_error` は、手書きの `invoke_luaL_error` (`mock_lua_variadic.cc`) を同じ形にします。

> [!NOTE]
> この形では、mock に期待を設定しても、実体が必ず呼ばれます。2 つの関数は実体でも戻らないため、呼び出し元から見た振る舞いは変わりません。gmock の C++ のフレームを `longjmp` で飛び越えることもなくなります。

### 個別に確かめる箇所

機械的な書き換えの後に、次を個別に確かめます。

- `else if` の連鎖の 8 か所 (`mock_printf.cc` などの libc の 5 か所、porter の 3 か所)
- then 部の内側に前処理を持つ 2 か所 (`mock_cplat_vsnprintf.cc`、`mock_potr_internal_trace_socket_failure_at.cc`)
- スロットの名前が `_mock_` で始まらない app/zlib の `mock_zlib_instance`
- `cplat_abort_at` (戻らずにプロセスを終了するため、数えが残っても影響がないことを確かめます)

### テストの中の独自の呼び出し口

`endpointTest.cc` の `s_mock_socket_internal` は、`SetUp` と `TearDown` の直接の代入をやめ、`TESTFW_REGISTER_MOCK_INSTANCE` と `TESTFW_UNREGISTER_MOCK_INSTANCE` を使う形にします。呼び出し口 (`cplat_internal_socket_startup`) は規則 A の形にします。

### 削除するヘッダー

どの mock からも使われていない `framework/testfw/include/mock_factory_head.h` と `mock_factory_tail.h` を削除します。

## 移行の方法

移行用のスクリプトで、規則 A と規則 B を機械的に適用します。スクリプトはリポジトリの外 (作業用の一時ディレクトリ) に置き、移行の後に削除します。

1. 対象は `framework/testfw/libsrc` と `app/*/test/libsrc` の `.c`、`.cc`、`.h`、`app/*/test/include` の関数一覧のヘッダーです。`obj/` と生成物を除きます。
2. `if (<スロット> != nullptr)` の行を規則 A で置き換え、then 部の範囲 (波括弧の対応、または波括弧のない次の 1 文) の `<スロット>->` を `mock_call->` に置き換えます。
3. 三項演算子を規則 B で置き換えます。
4. 置き換えの後に、スロットの参照が、ガードの引数、登録と解除、`extern` の宣言、スロットの定義、testfw の自己テストのほかに残らないことを確かめます。残った箇所は一覧にして、手で確かめます。

## ipcClientTest のテスト

`app/cplat/test/` の `ipcClientTest.cc` で、サーバーの稼働中に `NiceMock<Mock_cplat>` を作る 6 つのテスト (`ClientOpenLockCreateFailure` と、ほかの 5 つ) を、mock を作る前にサーバーを止める形 (`stop_server()`) に改めます。テストが注入した失敗を、サーバーのスレッドが消費しないようにするためです。

## 既存のテストの洗い出しと修正

1. 移行の間だけの切り替えを有効にして、WSL で全体のテストを 1 回実行します。Windows 側のセッションでも同じく 1 回実行します。
2. 待ちを報告したテストを一覧にし、mock を破棄する前に、mock を呼ぶスレッドを止める形に直します。
3. 切り替えを取り除いた後、直したテストを含む局所テストを実行します。

## 文書とスキル

Table: 文書とスキルの更新

| 対象 | 更新の内容 |
| --- | --- |
| `framework/testfw/docs/how-to-mock.md` | 呼び出し口の例を規則 A の形に改めます。ガードの役割、破棄の待ちと上限、上限を超えたときの直し方、戻らない関数の形を記載します。 |
| `framework/testfw/docs/mock-injection-technique.md` | 呼び出し口の例を規則 A の形に改めます。 |
| `app/general/docs/testing-tutorial.md` | 呼び出し口の例と説明を規則 A の形に改めます。 |
| スキル `create-mock`、`create-mock-cplat-mock`、`create-mock-shared-lib`、`create-testfw-mock` | 呼び出し口は `TESTFW_MOCK_ACQUIRE` のガードを使う形にすることと、詳細は `how-to-mock.md` を参照することを記載します。 |

## ABI と互換性への影響

製品のコードと公開 API は変わりません。testfw のヘッダーに新しい要素が増え、mock の呼び出し口の形が変わります。mock の関数名とシグネチャ、`_mock_X` の型、登録と解除のマクロは変わりません。MSVC の `/INCLUDE` で列挙する関数名も変わりません。

## 受入条件と検証方法

Table: 受入条件

| ID | 受入条件 | 検証方法 |
| --- | --- | --- |
| A-1 | 再現の条件で、`ipcClientTest` の異常終了が 0 件 | WSL で、`ipcClientTest` を 16 並列で `--gtest_repeat=4000` ずつ実行する |
| A-2 | 共通の仕組みの単体テストが成功する (呼び出し中の破棄の待ち、上限を超えたときの失敗と関数名の報告、mock のない呼び出しを数えないこと、同じスレッドの再入の分を待たないこと) | testfw の `mockInstanceTest` に追加し、Linux と Windows で `make test` |
| A-3 | すべての呼び出し口がガードの形で、スロットの直接の参照が残らない | 移行の後の検査 (移行の方法の手順 4) |
| A-4 | 変更した mock を使うすべての局所テストが、Linux と Windows で成功し、`.warn` に新しい警告がない | WSL と Windows 側のセッションで、testfw、cplat、porter、calc、cjson、lua、sqlite、zlib、openssl のテストを含む全体のテスト |
| A-5 | 移行の間だけの切り替えと環境変数の扱いが、コードに残らない | `git grep TESTFW_MOCK_DRAIN_REPORT_ONLY` が 0 件 |
| A-6 | `mock_factory_head.h` と `mock_factory_tail.h` が削除され、参照が残らない | `git grep mock_factory_` が文書の経緯の記録のほかに 0 件 |
| A-7 | 文書とスキルの例が新しい形になっている | 文書とスキルの目視と `text_style_jp.py` |

## 作業 WBS の案

Table: 作業の分け方

| WBS | 作業 | 対象 | 受入条件 |
| --- | --- | --- | --- |
| 4.1 | 共通の仕組みの実装と単体テスト (移行の間だけの切り替えを含む) | framework/testfw | A-2 |
| 4.2 | testfw の mock の呼び出し口の移行と、生成マクロのヘッダーの削除 | framework/testfw | A-3、A-6 |
| 4.3 | cplat の mock とテストの移行 (`endpointTest`、`ipcClientTest` の 6 つのテストを含む) | app/cplat | A-1、A-3 |
| 4.4 | porter と、calc、cjson、lua、sqlite、zlib、openssl の mock の移行 (戻らない関数を含む) | app/porter、ルート | A-3 |
| 4.5 | 全体のテストによる待ちの洗い出しと、該当するテストの修正 (WSL と Windows) | 該当する app | A-4 |
| 4.6 | 移行の間だけの切り替えの除去と、局所テストの再実行 | framework/testfw ほか | A-5 |
| 4.7 | 文書とスキルの更新 | framework/testfw、app/general、app/cplat | A-7 |
| 4.8 | 再現の条件での確認と、受入条件との照合、簡易 ADR の最終確認 | 全体 | すべて |
| 4.9 | 残課題一覧の整理と、対策元 (cplat の行バッファーの案件の BL-001) の最終状態の記録 | 案件の文書 | なし |

> [!IMPORTANT]
> testfw の変更は、すべてのテストのビルドと実行に影響します。mock のヘッダーを変えた後は、提供元の app を make してから利用側の app をテストします。実装は、同じ testfw と cplat を変えるほかの案件と並行させません。

## 永続的な知見の反映計画

- `framework/testfw/docs/how-to-mock.md`: 呼び出し口のガードの形、破棄の待ちと上限、上限を超えたときの直し方、戻らない関数の形 (正本)
- `framework/testfw/include/mock_instance.h` のコメント: 順序の規則 (先に数えてから読む、先に nullptr を書いてから待つ) と、4 つの操作を順序一貫にする理由
- mock を作る 4 つのスキル: ガードの形を使うことと、正本の参照先
