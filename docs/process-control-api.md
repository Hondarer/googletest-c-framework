# プロセス制御 API

## 概要

`framework/testfw/include/processController.h` が提供するプロセス制御 API です。  
テスト対象バイナリをサブプロセスとして起動し、stdin / stdout / stderr をパイプ経由で制御できます。

2 つのモードがあります。

Table: プロセス制御 API の実行モードと対象関数

| モード | API | 用途 |
|---|---|---|
| 同期 | `startProcess()` | 短命プロセス (起動 → 終了まで待機) |
| 非同期 | `startProcessAsync()` + 各操作関数 | 常駐プロセス・対話プロセスの制御 |

`startProcess()` は `startProcessAsync()` のラッパーとして実装されており、実質的な処理はすべて非同期 API 側に集約されています。

## 型・構造体

### AsyncProcessHandle

```cpp
struct AsyncProcess;
using AsyncProcessHandle = shared_ptr<AsyncProcess>;
```

非同期プロセスのハンドルです。内部実装は非公開です。  
`shared_ptr` であるため、スコープ アウト時にデストラクターで自動的にリソースが解放されます。

### ProcessOptions

```cpp
struct ProcessOptions {
    map<string, string> env_set;

#ifndef _WIN32
    string preload_lib;
#endif

#ifdef _WIN32
    bool capture_debug_output = true;
#endif
};
```

Table: ProcessOptions 構造体の設定フィールド一覧

| フィールド | 説明 |
|---|---|
| `env_set` | 追加または上書きする環境変数 |
| `preload_lib` | LD_PRELOAD に追加するライブラリの絶対パス **(Linux のみ)**。`framework/testfw/lib/$(TARGET_ARCH)/libmock_syslog.so` を指定すると syslog 出力を `getDebugLog()` でキャプチャできます。 |
| `capture_debug_output` | OutputDebugString 出力をキャプチャする **(Windows のみ)**。`true` にすると `getDebugLog()` でキャプチャできます。Linux の `preload_lib` に相当します。**既定 `true`** |

### ProcessResult

`startProcess()` の返値です。

```cpp
struct ProcessResult {
    int    exit_code;     // 終了コード (-1 = 起動失敗またはタイムアウト)
    string stdout_out;    // 標準出力
    string stderr_out;    // 標準エラー出力
    string debug_log;     // デバッグ ログ出力 (preload_lib / capture_debug_output 指定時のみ)
};
```

`debug_log` は次の場合に内容が入ります。

- Linux: `preload_lib` を指定した場合 (syslog モック出力)
- Windows: `capture_debug_output = true` を指定した場合 (OutputDebugString 出力)

## API リファレンス

### 同期 API

#### startProcess

```cpp
inline ProcessResult startProcess(
    const string& binary,
    const vector<string>& args        = {},
    const ProcessOptions& opts        = ProcessOptions{},
    const vector<string>& stdin_lines = {},
    int timeout_ms                    = 30000)
```

プロセスを起動し、終了まで待機して `ProcessResult` を返します。

Table: startProcess の引数一覧

| 引数 | 説明 |
|---|---|
| `binary` | 実行するバイナリの絶対パス |
| `args` | コマンド ライン引数 (argv[1] 以降) |
| `opts` | 実行オプション |
| `stdin_lines` | stdin に渡す行リスト。各要素末尾に `\n` を付加して順次書き込む |
| `timeout_ms` | タイムアウト (ms)。既定 30000 |

処理フロー:

1. `startProcessAsync()` でプロセスを起動
2. `stdin_lines` を `writeLineStdin()` で順次書き込み
3. `closeStdin()` で EOF を通知
4. `waitForExit(handle, timeout_ms)` で終了待機
5. `getStdout()` / `getStderr()` / `getDebugLog()` で結果を収集して返す

### 非同期 API

#### startProcessAsync

```cpp
extern AsyncProcessHandle startProcessAsync(
    const string& path,
    const vector<string>& args = {},
    const ProcessOptions& opts = ProcessOptions{})
```

プロセスを非同期で起動します。  
stdin / stdout / stderr はすべてパイプ経由で制御されます。  
起動失敗時は `nullptr` を返します。

#### writeStdin / writeLineStdin

```cpp
extern bool writeStdin    (AsyncProcessHandle& handle, const string& data)
extern bool writeLineStdin(AsyncProcessHandle& handle, const string& line)
```

プロセスの stdin に書き込みます。  
`writeStdin` は改行を付加しません。`writeLineStdin` は末尾に `\n` を付加します。  
プロセスが終了済みの場合は `false` を返します。

#### waitForOutput

```cpp
extern string waitForOutput(AsyncProcessHandle& handle,
                             const string& pattern,
                             int timeout_ms = 10000)
```

stdout に指定パターン (部分一致) が出現するまで待機します。  
パターン出現位置までの stdout を返します。  
タイムアウトした場合、またはプロセスが予期せず終了した場合は `std::runtime_error` を送出します。

stdout の読み取りはバックグラウンド スレッドが常時行っているため、`writeLineStdin()` と同時に呼び出してもデッドロックは発生しません。

Linux / Windows いずれも reader_thread がリアルタイムで収集するため、`waitForOutput()` 完了後にはその時点までの全ログが利用可能です。

#### tryWaitForOutput

```cpp
extern bool tryWaitForOutput(AsyncProcessHandle& handle,
                             const string& pattern,
                             int timeout_ms = 10000,
                             string* output = nullptr)
```

`waitForOutput()` と同じく、stdout に指定パターン (部分一致) が出現するまで待機します。  
パターンが出現した場合は `true` を返し、`output` が `nullptr` 以外であれば、パターン出現位置までの stdout を格納します。  
タイムアウトした場合、プロセスが予期せず終了した場合、ハンドルが空の場合は、例外を送出せずに `false` を返します。

テストで待機の成否を判定する場合は、`tryWaitForOutput()` の戻り値を判定します。  
`ASSERT_NO_THROW(waitForOutput(...))` は呼び出しと判定が 1 つのマクロに入るため、Act フェーズで呼び出しと判定を分けられません ([テスト フェーズ](about-test-phase.md) の「Act の中の判定」)。

> [!IMPORTANT]
> **テスト対象側の要件**: stdout / stderr はパイプ経由で受け渡されるため、
> テストが待機するパターンを出力した直後にテスト対象側で `fflush(stdout)` を呼び出す必要があります。
> 呼び出されていない場合、出力が stdio の内部バッファーに滞留し、タイムアウトまでパターンが検出されません。

#### closeStdin

```cpp
extern void closeStdin(AsyncProcessHandle& handle)
```

stdin パイプを閉じます。`fgets()` でブロックしているプロセスに EOF を通知します。

#### interruptProcess

```cpp
extern void interruptProcess(AsyncProcessHandle& handle)
```

プロセスに Ctrl+C 相当のシグナルを送ります。

- Linux: `kill(pid, SIGINT)`
- Windows: `GenerateConsoleCtrlEvent(CTRL_BREAK_EVENT, pid)`

#### killProcess

```cpp
extern void killProcess(AsyncProcessHandle& handle)
```

プロセスを強制終了します。

- Linux: `kill(pid, SIGKILL)`
- Windows: `TerminateProcess`

#### waitForExit

```cpp
extern int waitForExit(AsyncProcessHandle& handle, int timeout_ms = 10000)
```

プロセス終了を待機し、終了コードを返します。  
タイムアウト時は `-1` を返します。

Linux / Windows いずれも reader_thread がリアルタイムで収集するため、`waitForExit()` 完了後には全ログが利用可能です。

#### getStdout / getStderr

```cpp
extern string getStdout(AsyncProcessHandle& handle)
extern string getStderr(AsyncProcessHandle& handle)
```

これまでに受信した stdout / stderr 全体を返します (非破壊)。

#### getDebugLogCount / getDebugLog

```cpp
extern size_t          getDebugLogCount(AsyncProcessHandle& handle)
extern vector<string>  getDebugLog     (AsyncProcessHandle& handle, size_t from_index = 0)
```

デバッグ ログを行単位で返します (非破壊)。

- **Linux**: `preload_lib` を指定した場合に有効。syslog モック出力が対象。
- **Windows**: `capture_debug_output = true` を指定した場合に有効。OutputDebugString 出力が対象。
- `from_index` に `getDebugLogCount()` で記録したインデックスを渡すと、  
  その時点以降のログのみを取得できます。

## 使い方

### 同期 (startProcess)

```cpp
// 最小呼び出し
ProcessResult res = startProcess(binary_path);

// 引数・環境変数・入力行を指定
ProcessOptions opts;
opts.env_set["LD_LIBRARY_PATH"] = lib_path;

ProcessResult res = startProcess(
    binary_path,
    {"config.conf", "10"},  // args
    opts,
    {"Hello", "N", "N"},    // stdin_lines
    10000);                 // timeout_ms

EXPECT_EQ(0, res.exit_code);
EXPECT_NE(string::npos, res.stdout_out.find("送信完了"));
```

### 非同期 (startProcessAsync)

```cpp
// 常駐プロセスを起動して対話する例
ProcessOptions opts;
opts.env_set["LD_LIBRARY_PATH"] = lib_path;

AsyncProcessHandle recv_h = startProcessAsync(recv_path, {config_path, "10"}, opts);
ASSERT_NE(nullptr, recv_h);

// リスニング開始を確認してから次のステップへ
ASSERT_TRUE(tryWaitForOutput(recv_h, "受信待機中", 10000));

// 別プロセスを起動して対話する
AsyncProcessHandle send_h = startProcessAsync(send_path, {config_path, "10"}, opts);
ASSERT_TRUE(tryWaitForOutput(send_h, "メッセージ>", 10000));

ASSERT_TRUE(writeLineStdin(send_h, "Hello Porter"));
bool actual_ret_wait_compress = tryWaitForOutput(send_h, "圧縮送信しますか", 10000);
ASSERT_TRUE(actual_ret_wait_compress);
ASSERT_TRUE(writeLineStdin(send_h, "N"));
bool actual_ret_wait_continue = tryWaitForOutput(send_h, "続けて送信しますか", 10000);
ASSERT_TRUE(actual_ret_wait_continue);
ASSERT_TRUE(writeLineStdin(send_h, "N"));
EXPECT_EQ(0, waitForExit(send_h, 10000));

// 常駐プロセスを SIGINT で停止する
interruptProcess(recv_h);
waitForExit(recv_h, 10000);

EXPECT_NE(string::npos, getStdout(recv_h).find("Hello Porter"));
```

### テスト失敗時のプロセス リーク防止

`ASSERT_*` マクロでテストが中断された場合でもプロセスを確実に終了させるため、`TearDown()` に終了処理を実装します。

```cpp
void TearDown() override {
    if (send_h_) { killProcess(send_h_); waitForExit(send_h_, 10000); }
    if (recv_h_) { killProcess(recv_h_); waitForExit(recv_h_, 10000); }
}
```

### デバッグ ログのキャプチャ

```cpp
// TARGET_ARCH は識別子として定義される。文字列化には TOSTRING を使う
// TARGET_ARCH is defined as an identifier token; use TOSTRING to stringify it
#define _STRINGIFY(x) #x
#define TOSTRING(x) _STRINGIFY(x)

ProcessOptions opts = makeOpts();
#ifndef _WIN32
opts.preload_lib = ws + "/framework/testfw/lib/" TOSTRING(TARGET_ARCH) "/libmock_syslog.so";
#endif
/* Windows は capture_debug_output が既定 true のため追加設定不要 */

AsyncProcessHandle h = startProcessAsync(binary, args, opts);
ASSERT_TRUE(tryWaitForOutput(h, "起動完了", 10000));

interruptProcess(h);
waitForExit(h, 10000); // ← Linux はここでログが一括収集される

// waitForExit() 後にログを検証
auto logs = getDebugLog(h);
EXPECT_TRUE(any_of(logs.begin(), logs.end(),
    [](const string& l) { return l.find("received message") != string::npos; }));
```

> [!NOTE]
> Linux の `getDebugLogCount()` は `waitForExit()` 後にのみ意味のある値を返します。
> ステップ別のログ分割は `waitForExit()` 後に `from_index` で行ってください。

## 旧 API (runProcess) からの移行

Table: 旧 API と新 API の対応

| 旧 | 新 |
|---|---|
| `runProcess()` | `startProcess()` |

`ProcessOptions` から `args`・`timeout_ms`・`stdin_lines` フィールドが削除されました。  
それぞれ `startProcess()` の独立した引数として渡します。

```cpp
// 旧 API
ProcessOptions opts;
opts.args         = {"config.conf", "10"};
opts.stdin_lines  = {"Hello", "N"};
opts.timeout_ms   = 10000;
opts.env_set["LD_LIBRARY_PATH"] = lib_path;
auto res = runProcess(binary, opts);

// 新 API
ProcessOptions opts;
opts.env_set["LD_LIBRARY_PATH"] = lib_path;
auto res = startProcess(binary, {"config.conf", "10"}, opts, {"Hello", "N"}, 10000);
```
