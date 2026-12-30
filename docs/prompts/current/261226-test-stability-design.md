<!--
生成元: agree-before-implement スキル
文書種別: 最終仕様 (design)
最終更新日時: 2026-12-27 13:36:26 JST
最終更新エージェント: claude code / セッション ID: session_01KJc53UCcynRuFpvpHwADCx
稼働 OS: Linux (WSL)
上流文書: `261226-test-stability-overview.md`、`261226-test-stability-discussion.md`、`261226-test-stability-lightadr.md` (削除あり)
再開手順: 作業前に agree-before-implement スキル (`SKILL.md`) を読み込んでください (正規のスキル配置先に見つからない場合は、ワークスペースや環境内のパスから探索してください)。上流の `overview.md` がある場合はそこから進行位置を確認し、なければ単体の最終仕様として扱います。
-->

# 261226 テストの安定と実行の負荷 最終仕様

## 目的

テストが、製品の不具合のときだけ失敗するようにします。あわせて、`make test` の待ち時間を短くします。

- 大きなライブラリの MD5 の計算を、内容が変わったときだけにします。
- 実行の遅れや処理の順番で失敗しうるテストを直し、書き方の決まりを文書に加えます。
- Windows の Firewall の確認画面が出るテストを減らします。
- Linux だけで動いている TCP の結合テストを、Windows でも動かします。

> [!NOTE]
> 「設計の案」と書いた項目は、実装する側が選んだ細部です。

## 利用者から見た動作

Table: 変更前と変更後

| 場面 | 変更前 | 変更後 |
| --- | --- | --- |
| 何も変えずに `make test` を繰り返す | リンクするライブラリの全体を、テストのディレクトリごとに 3 回読む | ライブラリを読まない。大きさや更新時刻だけを確かめる |
| `mock_cplat` を作り直した後の `make test` | 同上 | 作り直したライブラリを読んで計算し、次からは記録を使う |
| 実行が遅い環境で `make test` | 正しい製品でも、まれに失敗する | 全 app と testfw のテストが、書き方の決まりに合う。数秒の遅れでは失敗しない |
| Windows で `porterSendRecvTest` を初めて動かす | `porter-test.exe` の確認画面が出る | `porter-test.exe` の画面は出ない。マルチキャストのテストの画面は残る |
| Windows で、2 経路の TCP の結合テスト | ビルドされないか、省略される | Linux と同じテストが動く |

`make`、`make test`、`make quicktest` の使い方、テストの結果の形式、表示する文言は変えません。製品のコードと公開の関数も変えません。

## ライブラリの MD5 の記録

### 記録を使う条件

`compute_test_signature.sh` は、リンクするライブラリ (`MAKEFW_TEST_LIBS`) の MD5 を求めるときに、前回の記録と次の情報を比べます。すべて同じなら、ファイルを読まずに、記録した MD5 を使います。

Table: 比べる情報

| 情報 | Linux | Windows |
| --- | --- | --- |
| 大きさ | 比べる | 比べる |
| 更新時刻 (ナノ秒の値) | 比べる | 比べる |
| デバイス番号とファイル番号 | 比べる | 比べる |
| 状態の変更時刻 (`st_ctime`) (**設計の案**) | 比べる | 比べない (作成時刻のため) |

- 対象はライブラリだけです。テストのソース、`makepart.mk`、スクリプトは、これまでどおり毎回読みます。
- 出力する一覧の値と形式は変えません。`obj/build_input.signature` と `test.stamp` による判定も変わりません。

### 見つけられない変更

Windows では、大きさ、更新時刻、ファイル番号が同じまま、中身だけが変わったライブラリを見つけられません。古い MD5 を使うため、テストが省略されることがあります。

- 例: ライブラリを直接書き換えた後に、更新時刻を元の値に戻した場合。
- `make` でライブラリを作り直した場合は更新時刻が変わるため、この問題は起きません。
- 疑わしい場合は、`framework/testfw` で `make clean` を実行するか、記録のディレクトリを削除します。次の `make test` が、ライブラリを読み直します。

Linux では、更新時刻を元に戻しても `st_ctime` が変わるため、見つけられます。

### 記録の保存

次の細部は、すべて **設計の案** です。

- 場所は `framework/testfw/obj/library_digests/` とします。ライブラリ 1 個につき 1 ファイルで、名前は、ライブラリの実際のパスの MD5 に `.json` を付けたものです。`obj/` は `.gitignore` で除外済みです。
- 内容は、形式の版、実際のパス、比べる情報、MD5 です。文字コードは UTF-8、改行は LF です。
- ライブラリの横には置きません。`lib/` は CI のジョブの間で受け渡す対象で、書き込めない場所にあることもあるためです。

Table: 境界での扱い

| 場面 | 扱い |
| --- | --- |
| 複数の make が同時に読み書きする | 同じディレクトリの一時ファイルに書いてから、`os.replace()` で置き換える。ロックは使わない。書きかけの内容は読まれず、後から置き換えた記録が残る |
| 記録がないまま、複数のディレクトリが同時に計算する | それぞれが計算する。結果は同じになる |
| 記録が読めない、JSON として壊れている、形式の版やパスが違う | 記録がないものとして計算し、書き直す |
| 記録を書けない (権限、空き容量、Windows で置き換えに失敗) | 一時ファイルを消し、計算した値で続ける。`make test` は失敗しない |
| 計算の間にライブラリが変わった (前後の情報が違う) | 計算した値を使い、記録しない |
| 更新時刻または `st_ctime` が、計算を始めた時刻の 2 秒前より新しい | 計算した値を使い、記録しない。時刻の精度より短い間の書き換えを見逃さないため |
| ライブラリを読めない | これまでどおり、署名の計算を失敗とし、テストを必ず実行する |

これらの場面では、メッセージを出しません。テストの結果に影響しないためです。

### 消す時期

- `framework/testfw` の `make clean` が、記録のディレクトリを消します。
- app の `make clean` では消しません。ライブラリを作り直すと情報が変わり、計算し直すためです。
- なくなったライブラリの記録は残りますが、大きさは 1 個につき数百バイトです。

### CI での動作

CI では、ライブラリの受け渡しの後にファイル番号と `st_ctime` が変わります。記録も渡さないため、ジョブごとに 1 回は計算します。同じジョブの 2 回目からは、記録を使います。

### 差分ビルドの変更との関係

差分ビルドの実装は、`framework/makefw` の make ファイルとスクリプトを変えます。この変更は `framework/testfw` のスクリプトの中だけで行うため、同じコードは変えません。  
重なるのは文書 `framework/makefw/docs/build-configurations.md` だけです。差分ビルドの変更が入った後に、署名の説明を直します。

## 実行の遅れで結果が変わらないテスト

### 文書に加える決まり

`framework/testfw/docs/how-to-test.md` の「待ち受けのポートは allocateTestPort() で払い出す」の後に、次の節を加えます。文面は **設計の案** です。

```markdown
## 実行の遅れで結果が変わらないように書く

テストは、ほかのテストやビルドと並列に動きます。処理の途中で、数百ミリ秒以上止まることがあります。
どこで止まっても、正しい製品なら成功するように書いてください。

- 早く戻ることを、経過時間の上限で確かめないでください。戻り値、待機の関数を呼んだ回数、渡した待ち時間で確かめます。
- ほかのスレッドやプロセスの進み具合を、一定時間の休止で待たないでください。条件が成り立つまで、繰り返し確かめます。
- 条件を待つ上限は、止まったことを検出するためのものです。10 秒以上を目安とし、確かめたい時間と兼ねないでください。
- 期限の前と後で動作が変わる処理は、時計を mock (`cplat_monotonic_time_now()` など) で決めます。待つ前に期限を過ぎると、確かめたい経路を通らないためです。
- 実際の時計が必要な結合テストでは、区別したい 2 つの時間の差を十分に大きくします。10 秒を目安とします。
- 製品の仕様が失敗を認めている境界では、その失敗を合格に含めます。含める結果コードを 1 つに限り、続けて送る要求の成功など、正しい状態に戻ることを確かめます。

次の書き方は問題ありません。遅れても、正しい製品なら失敗しないためです。

- 起きてはいけないことを、短い時間だけ待って確かめる。
- 指定した時間より早く戻らないことを、経過時間の下限で確かめる。
- 条件を確かめる間隔や、負荷を調整するために休止する。
```

テストの作成のスキル (`app/general/.agents/skills/create-unit-test/SKILL.md`) には決まりを写さず、この節への参照を 1 行加えます (**設計の案**)。

### 範囲

対象は、全 app と testfw の C/C++ のテスト、テスト用の共通ヘッダー、testfw の待機の関数です。決まりを文書に加えるときに、既存のテストもすべて決まりに合わせます。

- .NET のテストには、待ち時間の指定がありません。
- 表にない app (calc、lua、openssl、sqlite、zlib など) のテストには、直す箇所がありません。
- 待つための共通の関数は加えません。いまある各ファイルの関数を使います (**設計の案**)。

直す箇所は、次の 3 つに分けます。

Table: 直す箇所の分類

| 分類 | 内容 | 件数 |
| --- | --- | --- |
| 上限を延ばすだけ | 起きることを待つ上限を、10 秒以上にする | 57 ファイルの 522 か所 |
| 疎通確認の期限を延ばすだけ | 過ぎないことを前提とする期限を、10 秒にする | 20 ファイルの 37 か所 |
| 個別に直す | 確かめる方法や、2 つの時間の関係を変える | 「個別に直すテスト」の 2 つの表 |

件数は、時間を指定している行の数です。1 行に同じ値が 2 つある場合は、1 か所と数えます。定数、既定値、補助の関数は、定義の 1 か所だけを数えます。

### 上限を延ばすだけの箇所

条件が成り立つと、すぐに先へ進む待機です。上限を延ばしても、テストが成功する場合の時間は変わりません。延びるのは、条件が成り立たずに失敗する場合だけです。

直し方は、次のとおりです (**設計の案**)。

- 10 秒未満の上限を 10 秒にします。回数で決まる繰り返しは、合計が 10 秒以上になる回数にします。
- 引数の誤りや接続先がない場合など、結果がすぐに決まる呼び出しの期限も 10 秒にそろえます。残る短い値を、理由のあるものだけにするためです。
- `porter-test` の終了を待つ `waitForExit()` は 20 秒にします。`tcp_close_timeout` の 10 秒を含むためです。
- 上限の値を書いたコメントと、名前に時間を含む関数 (`deadline_after_2s()`) も直します。

cplat のパスは `app/cplat/test/src/`、porter のパスは `app/porter/test/src/` からの相対です。

Table: 上限を延ばすだけの箇所 (cplat とその他、278 か所)

| ファイル | 件数 | いまの値 | 対象 |
| --- | --- | --- | --- |
| testfw `include/processController.h` | 2 | 5 秒 | `waitForOutput()` と `tryWaitForOutput()` の既定値。いまの呼び出しは、すべて上限を明示している |
| testfw `libsrc/test_com/processController_windows.cc` | 2 | 5 秒 | 強制終了の後に、プロセスの終了を待つ上限 |
| `app/cjson/test/src/cmd/cjsonJsoncTest/cjsonJsoncTest.cc` | 2 | 3 秒 | 相手のスレッドを待つ `wait_for()` |
| `app/process-orchestration-sample/` の `orchestrationE2ETest.cc` | 22 | 2〜8 秒 | `wait_child_state()` と、要求の期限 |
| 同 `orchestratorClientTest.cc` | 30 | 2 秒 | 要求の期限 |
| `integration/ipc/ipcIntegrationTest/ipcIntegrationBackendTest.cc` | 27 | 0.5〜5 秒 | 接続、要求、停止の期限 |
| `integration/ipc/ipcIntegrationTest/ipcIntegrationLinuxRawTest.cc` | 1 | 2 秒 | 要求の期限 |
| `integration/ipc/ipcIntegrationTest/ipcIntegrationTest.cc` | 3 | 0.1 秒 | 接続先がない要求の期限 |
| `integration/ipc/ipcIntegrationTest/ipcIntegrationWindowsRawTest.cc` | 1 | 2 秒 | `kRawIoTimeoutMs` |
| `libcplat_ipcTest/ipcClientTest/ipcClientTest.cc` | 41 | 2 秒、5 秒 | 接続と要求の期限、合図を待つ処理関数、補助のサーバーの `poll()` と受信 |
| `libcplat_ipcTest/ipcServerTest/ipcServerApiTest.cc` | 8 | 0.1 秒、2 秒 | 要求と停止の期限 |
| `libcplat_ipcTest/ipcServerTest/ipcServerEventTest.cc` | 8 | 2〜5 秒 | `kWaitLimitMs`、処理関数の待ち、停止の期限 |
| `libcplat_ipcTest/ipcServerTest/ipcServerTest.cc` | 17 | 2 秒、3 秒 | `call_until_ok()`、要求と停止の期限 |
| `libcplat_ipcTest/ipcTransportPipeTest/ipcTransportPipeTest.cc` | 29 | 1 秒、2 秒 | 接続、送受信、`reactor_wait()`、`reactor_drain()` の期限 |
| `libcplat_ipcTest/ipcTransportPipeTest/ipcTransportPipeProtectionTest.cc` | 3 | 1 秒、2 秒 | 同上 |
| `libcplat_ipcTest/ipcTransportUnixLinuxTest/ipcTransportUnixLinuxTest.cc` | 16 | 1 秒 | `reactor_wait()` の期限。mock が期待する `poll()` の引数も合わせる |
| 同じディレクトリの `ipcTransportUnixLinuxReventsTest.cc` | 1 | 1 秒 | 同上 |
| 同じディレクトリの `ipcTransportUnixLinuxTestSupport.h` | 2 | 1 秒、2 秒 | `deadline_after_2s()` と `reactor_wait()` の期限 |
| `libcplatTest/net/socketTest/socketTest.cc` | 3 | 1 秒 | 待機と送受信の期限 |
| `libcplatTest/net/socketWatchTest/socketWatchTest.cc` | 19 | 1 秒、5 秒 | 待機と送受信の期限、`kSynchronizationLimit` |
| `libcplatTest/prompt/promptLinuxTest/promptLinuxTest.cc` | 1 | 2 秒 | `wait_for_stdin_pipe_drained()` |
| `libcplatTest/prompt/promptWindowsTest/promptWindowsTest.cc` | 4 | 2 秒、3 秒 | `wait_until_ms()` |
| `libcplatTest/runtime/elevatedProcessTest/elevatedProcessTest.cc` | 1 | 5 秒 | 出力を待つ上限 |
| `libcplatTest/runtime/processTest/processTest.cc` | 15 | 0.1〜5 秒 | 起動と待機の期限、PID のファイル、プロセスの終了、コンソールのイベント、終了要求コールバックを待つ上限、中継のテストの猶予 |
| `libcplatTest/runtime/shutdownTest/shutdownTest.cc` | 1 | 5 秒 | 停止を検出する `alarm()` |
| `libcplatTest/service/serviceLinuxTest/serviceLinuxRunTest.cc` | 4 | 5 秒 | 通知と合図を待つ上限 |
| `libcplatTest/service/serviceLinuxEventsTest/serviceLinuxRunTest.cc` | 1 | 5 秒 | 再読み込みを待つ繰り返し |
| `libcplatTest/sync/syncTest/syncAdditionalFailureTest.cc` | 1 | 1 秒 | 再試行の後に成功する待機の期限 |
| `libcplatTest/sync/syncTest/syncTimedLockTest.cc` | 3 | 1 秒 | タイマーの失敗を確かめる待機の期限 |
| `libcplatTest/sync/syncTest/syncFailureInjectionTest.cc` | 1 | 5 秒 | 相手のスレッドを待つ繰り返し |
| `libcplatTest/sync/syncTest/syncHoldingModuleWindowsTest.cc` | 1 | 5 秒 | 同上 |
| `libcplatTest/trace/traceEtwSessionTest/traceEtwSessionTest.cc` | 8 | 5 秒 | 条件変数で合図を待つ上限 |

Table: 上限を延ばすだけの箇所 (porter、244 か所)

| ファイル | 件数 | いまの値 | 対象 |
| --- | --- | --- | --- |
| `app/porter/test/include/porter_test_helper.h` | 1 | 5 秒 | 設定ファイルの `tcp_close_timeout` の既定値 |
| `integration/porterSendRecvTest/porterSendRecvTest.cc` | 175 | 1〜5 秒 | 出力と終了を待つ上限 172 か所と、出力を数える繰り返し 3 か所。「切断検知」を待つ 2 か所は、個別に直すテストに合わせて 30 秒にする |
| `integration/porterSendRecvTest/porterSendRecvLongTempDirTest.cc` | 11 | 1 秒、5 秒 | 出力と終了を待つ上限 |
| `integration/porterSendRecvTest/porterSendRecvTcpMultipathTest.cc` | 4 | 5 秒 | 条件を待つ上限 |
| `integration/porterSendRecvTest/porterSendRecvStoppedResendTest.cc` | 3 | 5 秒 | 送出上限、抑制、再送を待つ繰り返し |
| `integration/porterSendRecvTest/porterSendRecvHandleConcurrencyTest.cc` | 1 | 5 秒 | `close_waits_for_running_callback_and_rejects_callback_send` の上限 |
| `integration/porterSendRecvTest/porterSendRecvNonblockingStopIntegrationTest.cc` | 1 | 2 秒 | `multicast_send_recv_with_ttl` で届くのを待つ上限 |
| `integration/porterSendRecvTest/porterSendRecvTcpCloseTest.cc` | 1 | 5 秒 | 閉じ終わるのを待つ上限 |
| `integration/porterSendRecvTest/porterSendRecvTraceTest.cc` | 1 | 3 秒 | `tcp_close_timeout` |
| `integration/certificateTest/certificateRateLimitTest.cc` | 1 | 5 秒 | 接続を待つ繰り返し。毎秒 10 バイトの制限なら、鍵の確立に数分かかるため、10 秒でも区別できる |
| `integration/certificateTest/certificate_test_support.cc` | 1 | 1 秒 | `tcp_close_timeout` |
| `integration/payloadLimitTest/payloadLimitTest.cc` | 1 | 2 秒 | 同上 |
| `integration/porterSendRateLimitTest/porterSendRateLimitControlTest.cc` | 1 | 2 秒 | 同上 |
| `integration/porterSendRateLimitTest/porterSendRateLimitDisconnectTest.cc` | 1 | 1 秒 | 同上 |
| `integration/porterSendRateLimitTest/porterSendRateLimitTest.cc` | 2 | 2 秒、5 秒 | `tcp_close_timeout` と、送り直す繰り返し |
| `integration/porterTraceSuppressTest/porterTraceSuppressTest.cc` | 3 | 1 秒、2 秒 | `tcp_close_timeout`、`POTR_ERR_FULL` を待つ繰り返し、再送が届くのを待つ上限 |
| `integration/tcpServerPreforkTest/tcpServerPreforkObservationTest.cc` | 2 | 3 秒 | 応答の受信の期限。応答がないことを確かめる 0.2 秒は変えない |
| `libporter/potrFlowControlTest/potrFlowControlTest.cc` | 2 | 2 秒 | 相手のスレッドを待つ上限 |
| `libporter/potrHandleTest/potrHandleTest.cc` | 2 | 5 秒 | 同上 |
| `libporter/potrHealthThreadTest/potrHealthThreadTest.cc` | 6 | 2 秒、5 秒 | 同上 |
| `libporter/potrNotifyTest/potrNotifyTest.cc` | 2 | 5 秒 | 同上 |
| `libporter/potrServiceSendTest/potrServiceSendTest.cc` | 1 | 2 秒 | 同上 |
| `libporter/potrTraceTest/potrTraceTest.cc` | 4 | 5 秒 | 同上 |
| `libporter/unicastRawGroupTest/unicastRawGroupTest.cc` | 15 | 1〜5 秒 | `waitForEvent()` と `waitForData()` の上限 |
| `libporter/unicastRawGroupTest/unicast_raw_group_test_support.h` | 2 | 3 秒 | 同じ 2 つの関数の既定値 |

### 疎通確認の期限を延ばすだけの箇所

`udp_health_timeout` と `tcp_health_timeout` は、相手から届かない時間がこの値に達すると、切断と判定する期限です。期限が過ぎないことを前提とするテストでは、処理が期限より長く止まると、正しい製品でも切断になります。この期限を 10 秒にします。疎通確認の間隔は変えません (**設計の案**)。

テストの記録では、対象のテストは期限より短い時間で終わっています (Linux)。期限が過ぎるのを待っていないため、延ばしても、成功する場合の時間は変わらない見込みです。

パスは `app/porter/test/` からの相対です。

Table: 疎通確認の期限を延ばすだけの箇所 (37 か所)

| ファイル | 件数 | いまの値 |
| --- | --- | --- |
| `include/porter_test_helper.h` (設定ファイルの既定値) | 2 | 3 秒 |
| `include/porter_test_tcp_pair.h` | 1 | 5 秒 |
| `src/integration/payloadLimitTest/payloadLimitTest.cc` (期限切れを使う `follows_replaced_peer` の 1 秒は変えない) | 2 | 3 秒 |
| `src/integration/porterSendRateLimitTest/porterSendRateLimitCloseTest.cc` (`waiting_time_is_included_in_close_timeout`) | 1 | 0.5 秒 |
| `src/integration/porterSendRateLimitTest/porterSendRateLimitDisconnectTest.cc` | 2 | 2 秒 |
| `src/integration/porterSendRateLimitTest/porterSendRateLimitSlowPeerTest.cc` | 1 | 5 秒 |
| `src/integration/porterSendRateLimitTest/porterSendRateLimitTest.cc` | 2 | 5 秒 |
| `src/integration/porterSendRecvTest/porterSendRecvBidirLossTest.cc` | 1 | 3 秒 |
| `src/integration/porterSendRecvTest/porterSendRecvHandleConcurrencyTest.cc` | 2 | 3 秒 |
| `src/integration/porterSendRecvTest/porterSendRecvPathGroupReportTest.cc` | 1 | 1 秒 |
| `src/integration/porterSendRecvTest/porterSendRecvResourceLifetimeTest.cc` | 2 | 5 秒 |
| `src/integration/porterSendRecvTest/porterSendRecvStoppedResendTest.cc` | 1 | 5 秒 |
| `src/integration/porterSendRecvTest/porterSendRecvTest.cc` (初回の DATA での接続と、DATA の送信中の PING の 2 件) | 2 | 1.2 秒、5 秒 |
| `src/integration/porterSendRecvTest/porterSendRecvTraceTest.cc` | 2 | 3 秒 |
| `src/integration/porterTraceSuppressTest/porterTraceSuppressTest.cc` | 2 | 5 秒 |
| `src/libporter/unicastRawGroupTest/unicast_raw_group_test_support.h` (`makeGlobal()` の既定値) | 1 | 0.6 秒 |
| `src/libporter/unicastRawGroupTest/unicastRawGroupTest.cc` (`ac04`、`ac05`、`ac06`、`ac07_rawPacketFilteringAndDedup`、`ac08`、`ac12`、`ac16`、`ac20`) | 8 | 0.8 秒、1 秒 |
| `src/libporter/unicastRawGroupTest/unicastRawGroupDeliveryTest.cc` | 2 | 5 秒 |
| 同じディレクトリの `unicastRawGroupKeyTest.cc` と `unicastRawGroupConfigTest.cc` | 2 | 5 秒 |

### 個別に直すテスト (cplat とその他)

確かめる方法や、2 つの時間の関係を変えるテストです。ここに書いた上限は、「上限を延ばすだけの箇所」の件数に含めていません。パスは `app/cplat/test/src/` からの相対です。直し方の値は **設計の案** です。

Table: cplat などで個別に直すテスト

| ファイル | テスト | 失敗しうる理由 | 直し方 |
| --- | --- | --- | --- |
| `integration/ipc/ipcIntegrationTest/ipcIntegrationBackendTest.cc` | `RepeatedIdleDisconnectsAreSafe` | 切断の直前に送ると `CPLAT_ERR_EOF` になる | 「IPC の切断の境界」のとおり |
| 同上 | `IdleTimeoutDisconnectsAndClientReconnects` | 同じ境界に当たりうる | 同じ判定にする |
| 同上 | `PersistentCallAfterTimeoutGetsOwnResponse` | 400 ms の休止で、前の要求の処理が終わると見なしている | 合図があるまで戻らない処理関数を使う。期限切れの後に合図し、処理が終わったことを確かめてから次を呼ぶ |
| 同上 | `TimeoutCoversWholeCall` | 経過時間が 250 ms 未満であることを求めている | 合図があるまで戻らない処理関数を使い、`CPLAT_ERR_TIMEOUT` で戻ることを確かめる。時間の上限は消す |
| 同上 | `ServerStopTimesOutWhileHandlerBlocks` | 200 ms の休止で、処理関数に入ったと見なしている | 処理関数に入った印を待つ |
| `integration/ipc/ipcIntegrationTest/ipcIntegrationLinuxRawTest.cc` | `StalledPartialFramesDoNotStarveWorkers` | 経過時間が 1 秒未満であることを求めている | サーバーの `io_timeout` を 60 秒、要求の期限を 10 秒にし、要求の成功だけで確かめる |
| `libcplat_ipcTest/ipcServerTest/ipcServerTest.cc` | `IdleSweepKeepsConnectionWhileTimeDifferenceFails`、`IdleSweepKeepsConnectionWhileTimespanCompareFails` | 接続してから計算を失敗させるまでに 200 ms 遅れると、先に接続が閉じる | `idle_timeout` を 10 秒にし、期限が過ぎ、計算の失敗が 1 回以上記録されるまで待つ |
| 同上 | `VersionMismatchDiscardReleasesSlotWhenPeerCloses` | 解放を待つ上限が 2 秒 | サーバーの `io_timeout` を 60 秒にし、上限を 10 秒にする。既定の 5 秒の期限で解放された場合と区別するため |
| 同上 | `ResponseIsNotSentWhenDeadlineFails` | 応答を送る期限が 1.7 秒。この値で、失敗させる期限を見分けている | ほかの期限と異なる 17 秒にする |
| `libcplat_ipcTest/ipcClientTest/ipcClientTest.cc` | `CallDoesNotSendToUnverifiedServer` | 解放を待つ上限が 3 秒 | サーバーの `io_timeout` を 60 秒にし、上限を 10 秒にする |
| `libcplat_ipcTest/ipcTransportPipeTest/ipcTransportPipeTest.cc` | `DrainDoesNotResumeStalledAccept` | 経過時間が 2 秒未満であることを求めている | `CPLAT_OK` で戻ることで足りるため、時間の上限を消す。`reactor_drain()` の期限は 10 秒にする |
| `libcplat_ipcTest/ipcTransportUnixLinuxTest/ipcTransportUnixLinuxTest.cc` | `ReactorWaitKeepsWaitingAfterEintr` | 最初の `poll()` までに 200 ms 遅れると、残り時間が 0 になる | 残り時間を `mock_cplat` で決め、2 回目の `poll()` に渡る値を確かめる。実際の待機の下限は消す |
| `libcplatTest/net/socketWatchTest/socketWatchTest.cc` | `watch_wait_uses_bounded_event_arrays` | 待つ前に 60 ms 遅れると、一度も待たない | 時計を `wait_timer_clock()` で決め、待機の後に期限を過ぎた時刻を返す |
| 同上 | `watch_read_wait_ignores_write_only_notification` | 待つ前に 80 ms 遅れると、期待する関数を呼ばない | 同上 |
| 同上 | `watch_write_wait_ignores_read_only_notification` | 待つ前に 120 ms 遅れると、一度も待たない | 同上 |
| 同上 | `watch_cancel_is_persistent_resettable_and_interrupts_waiters` | 経過時間が 1 秒未満であることを求めている | 時間の上限を消し、30 秒の待機を無期限にする。取り消しに気付かなければ戻らないため、`CPLAT_ERR_CANCELED` で戻ることで足りる |
| 同上 | `watch_transfer_all_preserves_partial_counts_on_cancel` | 経過時間が 1 秒未満であることを求めている | 無期限の待機が `CPLAT_ERR_CANCELED` で戻ることで足りるため、時間の上限を消す |
| `libcplatTest/runtime/processTest/processTest.cc` | `managed_run_sync_requests_termination_and_lets_child_clean_up` | 300 ms の間に子の準備が終わらないと、後始末をしない。上限は 4 秒 | 期限を 3 秒、猶予を 30 秒、子の休止を 60 秒、上限を 20 秒にする |
| 同上 | `managed_run_sync_kills_child_ignoring_termination_request_after_grace` | 200 ms の間に子の準備が終わらないと、猶予を待たずに終わる | 期限を 3 秒にし、下限を 3,450 ms に合わせる。上限は消す。強制終了できなくても製品は別の期限で戻るため、子が書いた PID のプロセスが残っていないことを確かめる |
| 同上 | `output_callback_drain_is_bounded_when_descendant_holds_pipe` | 上限 5.5 秒と、孫の終了 6 秒の差が 0.5 秒しかない | 孫の休止を 30 秒、上限を 15 秒にする |
| 同上 | `ManagedRunSyncKillsChildIgnoringTerminationRequestAfterGrace` (Windows) | 2 秒の間に子の準備が終わらないと、猶予を待たずに終わる。上限は 6 秒 | 期限を 5 秒にし、下限を 5,950 ms に合わせる。子の休止を 60 秒にし、上限は消す。子が書いた PID のプロセスが残っていないことを確かめる |
| 同上 | `ManagedRunSyncRequestsTerminationAndLetsChildCleanUp` (Windows) | 期限 3 秒と猶予 10 秒を、8 秒の上限で区別している。3 秒の間に子の準備が終わらないと、後始末をしない | 期限を 5 秒、猶予を 60 秒、上限を 30 秒にする |
| 同上 | `managed_run_sync_leaves_no_grandchild_after_timeout`、`run_shell_sync_timeout_leaves_no_pipeline_process` (Linux) | 0.5 秒の期限までに、子が PID を書けないと失敗する | 期限を 3 秒にする |
| 同上 | `RunShellSyncCapturesOutputAndTerminatesJobOnTimeout` (Windows) | 期限切れの処理が約 3 秒遅れると、コマンドが先に終わり、目印を書く | 目印と 5 秒の休止を消し、`CPLAT_ERR_TIMEOUT` で戻ることだけを確かめる。プロセスが残らないことは、`RunShellSyncTimeoutLeavesNoPipelineProcess` が確かめている |
| 同上 | `ManagedRunSyncReturnsCanceledWhileParentTerminationIsPending` | 0.3 秒の休止で、終了の保留が始まったと見なしている。4 秒以内に 2 つの実行が終わらないと、親が先に終了する | 中継の対象の実行を、`CPLAT_ERR_CANCELED` が返るまで最長 10 秒繰り返す。子の後始末は、2 つの実行の後に親が書く目印のファイルができるまで (最長 30 秒) 続け、猶予は 60 秒にする |
| `libcplatTest/runtime/shutdownTest/shutdownTest.cc` | 保留を始めた後に 0.3 秒休止する 2 件 (Windows) | 休止の間に、別のスレッドの保留が始まったと見なしている | `cplat_internal_shutdown_relay_check()` が「通知なし」以外を返すまで、最長 10 秒繰り返す |
| `libcplatTest/service/serviceTest/serviceTest.cc` | `wait_for_stop_returns_error_when_wait_fails`、`on_run_progress_is_alive_while_waiting` | 待つ前に 1 秒遅れると、残り時間が 0 になる | 期限を 10 秒にし、mock が確かめる残り時間の範囲も 10 秒以内に合わせる |
| `libcplatTest/service/serviceLinuxEventsTest/serviceLinuxRunTest.cc` | `run_service_sends_watchdog_while_on_run_waits` | 2 秒の間に `WATCHDOG=1` が届くと見なしている | 届くまで、最長 10 秒待機を繰り返す |
| 同上 | `run_service_does_not_send_watchdog_while_on_run_is_blocked`、`sighup_without_on_reload_is_traced` | 1.5 秒または 0.3 秒の休止の間に、WARNING が出ると見なしている | WARNING が出るまで、待機の API を呼ばずに最長 10 秒待つ |
| 同上 | `watchdog_is_not_sent_after_stopping` | 5,000 回の `yield()` の間に、別のスレッドがロックを待つと見なしている | 回数ではなく、最長 10 秒の期限で待つ |
| `integration/trace/etwSessionIntegrationTest/etwSessionIntegrationSubscribeTest.cc` | 6 件すべて (Windows) | 0.2 秒の休止で、受信の準備ができたと見なしている | 準備の確認用のイベントを、受信するまで最長 10 秒繰り返して書き込む。その後に、確かめるイベントを書き込む |
| `framework/testfw/test/src/mockInstanceTest/mockInstanceTest.cc` | `destruction_does_not_wait_for_own_thread_call` | 待つ上限 5 秒と、待たないことを、2 秒の上限で区別している | 待つ上限を 60 秒、経過時間の上限を 30 秒にする |

### 個別に直すテスト (porter)

パスは `app/porter/test/src/` からの相対です。現在のコードで判定した一覧です。直す前に、種別の見直しと TCP の送達の結果の変更で、テストがなくなっていないか、書き直されていないかを確かめ、残っているものを同じ直し方で直します。直し方の値は **設計の案** です。

Table: porter で個別に直すテスト

| ファイル | テスト | 失敗しうる理由 | 直し方 |
| --- | --- | --- | --- |
| `integration/certificateTest/certificateStopTest.cc` | `tcp_stop_during_certificate_exchange_completes_quickly` | 1 秒未満で閉じることを求めている | 鍵の確立の期限になる `tcp_health_timeout` を 60 秒にし、上限を 10 秒にする |
| `integration/porterCancelFailureTest/porterCancelFailureTest.cc` | `indefinite_accept_wait_recovers_within_1s_when_os_signal_fails`、`indefinite_connect_wait_recovers_within_1s_when_os_signal_fails`、`pre_signaled_cancel_with_os_signal_failure_returns_canceled_immediately` | 1 秒または 0.5 秒未満で戻ることを求めている | 待機は無期限のため、戻ることで足りる。時間の上限を消し、テスト名から時間を除く。待機の開始を待つ上限は 10 秒にする |
| `integration/porterSendRateLimitTest/porterSendRateLimitCloseTest.cc` | `waiting_time_is_included_in_close_timeout` | 期限 0.5 秒と、送り終える 1.5 秒を、1.3 秒の上限で区別している | 期限を過ぎる例は、速さを毎秒 80 kbit にして送り終えるまでを約 30 秒とし、上限を 10 秒にする。期限の前に終わる例は、期限を 30 秒にする |
| 同上 | `close_delivers_queued_messages_beyond_health_timeout` | 0.5 秒止まると、疎通確認の期限で切断になる | 期限を 3 秒にし、送り終えるまでの時間が 6 秒になる速さにする |
| `integration/porterSendRateLimitTest/porterSendRateLimitControlTest.cc` | `control_packets_are_sent_while_budget_is_negative` | 0.5 秒止まると切断になる。閉じたことが 0.5 秒未満で伝わることも求めている | 疎通確認の期限を 3 秒、接続を保つ時間を 4.5 秒にする。終了の通知で伝わったことは、FIN または FIN_ACK を送ったことで確かめ、時間の上限を消す。`wait_for()` の上限は 10 秒にする |
| `integration/porterSendRateLimitTest/porterSendRateLimitSlowPeerTest.cc` | `slow_peer_is_disconnected_only_when_it_fills_queue` | 0.5 秒の休止で、断片が保留されたと見なしている | 保留の数 (`flow_deferred_entries`) が 1 以上になるまで、最長 10 秒待つ |
| `integration/porterSendRateLimitTest/porterSendRateLimitTest.cc` | `sent_data_stays_within_limit` の経路を切り替える例 | 0.3 秒の休止で、2 経路の疎通確認が済んだと見なしている。接続を待つ上限は 5 秒 | 送信側の経路の状態を読み、2 経路とも使える状態になるまで待つ。上限は 10 秒にする |
| `integration/porterSendRecvTest/porterSendRecvHandleConcurrencyTest.cc` | `tcp_bidir_consecutive_close_*` と `tcp_bidir_both_send_consecutive_close_*` の 4 件 | 3 秒の閉じる期限に、遅れで達しうる | 閉じる期限を 30 秒にし、`POTR_OK` で確かめる。時間の上限を消す |
| `integration/porterSendRecvTest/porterSendRecvNonblockingStopIntegrationTest.cc` | `udp_idle_multipath_bidir_n1_stop_quickly`、`tcp_accept_wait_and_partial_header_stop_within_1s` | 1 秒未満で閉じることを求めている | 疎通確認を無効にしているため、その期限で待機が終わることはない。閉じる期限を 30 秒、上限を 10 秒にし、テスト名から時間を除く |
| `integration/porterSendRecvTest/porterSendRecvPathGroupReportTest.cc` | `receiver_reports_select_reachable_group` | 0.1 秒の休止で、受信報告が戻ったと見なしている | 番号を変えた DATA を送り、下位の経路だけに届くまで、最長 10 秒繰り返す。その後の 1 件が最優先の経路に出ないことを確かめる。最初に届くまでの繰り返し (約 2 秒) と、その 1 件が届くのを待つ上限 (1 秒) も 10 秒にする |
| `integration/porterSendRecvTest/porterSendRecvStoppedResendTest.cc` | `lost_data_is_retransmitted_while_sender_is_stopped` | 0.4 秒の間、新しい DATA がないことで、送信が止まったと見なしている。0.05 秒の休止で、最初の送出上限が送信側に渡ったと見なしている | どちらも 2 秒に延ばす。このテストは porter の内部の状態を読めないため、状態での判定にはできない |
| `integration/porterSendRecvTest/porterSendRecvTraceConfigCommandTest.cc` | `config_is_replaced_while_being_validated` | コマンドの起動が 3 秒以上かかると、再試行したと見なす | 時間による判定を消す。開かれているファイルを 1 回で置き換えられることは、cplat の `stdioRenameTest` が確かめている |
| `integration/porterSendRecvTest/porterSendRecvTest.cc` | `unicast_data_resets_health_timeout_without_ping` | 期限 0.9 秒を、0.45 秒と 0.55 秒の休止で区別している | 期限を 10 秒、2 通の間隔を 2 秒にする。2 通目を送る直前から「切断検知」までが 10 秒以上であることを、下限で確かめる。途中で切断がないことの確認は消す |
| 同上 | `health_timeout_clears_pending_fin_before_new_session` | 期限 1 秒より前に、切断がないことを確かめている | 期限を 10 秒にし、1 通目を送る直前から「切断検知」までが 10 秒以上であることを、下限で確かめる |
| 同上 | `unicast_sender_open_does_not_trigger_immediate_ping` | 起動の後に 1 秒遅れると、周期の PING が出る | 周期を 60 秒、期限を 90 秒にする |
| 同上 | `unicast_raw_recent_data_defers_ping_until_last_data_interval` | 0.5 秒の周期より遅れると、抑止の記録より先に PING が出る | 周期を 10 秒、期限を 30 秒、抑止と PING の記録を待つ上限を 30 秒にする |
| `libporter/potrSendQueueTest/potrSendQueueTest.cc` | `wait_flow_returns_immediately_when_generation_differs` | 1 秒未満で戻ることを求めている | `cplat_condvar_wait()` を呼ばないことを `mock_cplat` で確かめ、時間の上限を消す |
| 同上 | `wait_flow_returns_when_wake_flow_is_called` | 3 秒未満で戻ることを求めている | 待機を無期限にし、戻ることと世代の値で確かめる |
| `libporter/traceRecorderTest/traceRecorderTest.cc` | `RecordToFile_EndToEndAndCloseJoins` | 1 秒未満で閉じることを求めている | 時計を止めて実行する。集計の理由が `CLOSED` であることで確かめ、時間の上限を消す |
| 同上 | `CloseDeadline_DiscardsRestAndWritesSummary`、`CloseDetach_FallsBackWhenHoldingThreadCannotBeCreated` | 0.1〜0.3 秒の休止で、閉じる処理の段階が進んだと見なしている | 時計を止める。閉じる処理が待機に入ったことを `cplat_condvar_wait()` の呼び出しで確かめてから、時計を 1 秒進める |
| 同上 | `CloseDetach_ThreadDiscardsAndFreesAfterWriteReturns` | 3 秒未満で戻ることを求めている | 同じ方法で時計を 1 秒ずつ 2 回進め、2 秒で戻ることを確かめる。経過時間の判定は消す |
| `libporter/unicastRawGroupTest/unicastRawGroupTest.cc` | `returnsOnlyWithLargerCounter`、`ac11_olderSessionIsAcceptedOnlyAfterTimeout` | 切断の通知から 1 秒以上遅れて送ると、期限の前に送るはずのパケットが受け入れられる | 時計を `mock_cplat` で進める。期限の前のパケットを受信スレッドが処理し終えたことを確かめてから、期限を過ぎた時刻にする |
| 同上 | `ac10_ac11_gapDisconnectFinUnsupportedDisconnectAndExpiredReplay`、`ac17_pskAuthReplayWindowAndExpiredReplay`、`heldDataIsDeliveredBeforeStateIsRebuilt` の期限切れの 2 例 | 疎通確認の期限 0.45 秒または 1 秒より長く止まると、確かめる途中で切断になる | 期限を 10 秒にする。期限切れを確かめる段階で、同じ方法で時計を進める |
| 同上 | `ac18_ac19_certModeInitiatorNamesAndPartialSend`、`ac18_certRangeInitiatorAndNameMismatch` | 接続の後に 0.8 秒止まると、切断になる | 期限を 10 秒、接続を待つ上限を 30 秒にする。この期限は、鍵の確立をやり直す間隔を兼ねる |
| 同上 | `keepsSendingAndRecovers` | 1 秒止まると、受信できている側も切断になる | 期限を 4 秒にする。2 局が同じ時計を使うため、時計を進める方法では、片方だけを期限切れにできない |

### 目安の 10 秒より短くする値

必ず期限まで待つか、静かな時間を待つため、延ばした分だけ毎回長くなる値です。テストの時間が延びすぎないように、次の値にとどめます (**設計の案**)。`ManagedRunSyncLeavesNoGrandchildAfterTimeout` と `RunShellSyncTimeoutLeavesNoPipelineProcess` の 5 秒は、いまの値のままです。

Table: 目安より短くする値

| 対象 | 値 | 理由 |
| --- | --- | --- |
| `processTest.cc` の、期限までに子の準備が要るテスト | Linux は 3 秒、Windows は 5 秒 | 必ず期限まで待つ。期限切れの前に要るのは、子の起動と準備だけである |
| `close_delivers_queued_messages_beyond_health_timeout`、`control_packets_are_sent_while_budget_is_negative` の疎通確認の期限 | 3 秒 | 期限より長い時間、送信を続ける必要がある |
| `keepsSendingAndRecovers` の疎通確認の期限 | 4 秒 | 必ず期限まで待つ |
| `lost_data_is_retransmitted_while_sender_is_stopped` の休止と静かな時間 | 2 秒 | 状態を読めないため、必ずこの時間を待つ |

### 直さないテスト

次の 2 つの表にあるものは、いまのままにします。2 つ目の表は、10 秒未満の時間を残す箇所と理由の一覧です。

Table: 休止や時計を使うファイルのうち、直さなくてよいもの

| ファイル | テストまたは箇所 | 理由 |
| --- | --- | --- |
| cplat `etw-viewerTest.cc`、`traceFileTest.cc` | 休止を使うすべての箇所 | 休止を mock で置き換えており、実際には待たない |
| cplat `socketTest.cc` | `accept_from_watched_listener_returns_blocking_unregistered_socket` | 0.12 秒の間、戻らないことを確かめている |
| cplat `socketWatchTest.cc` | 表にない休止 | 解除は記憶されるため、待機と解除の順番によらない。残りは、待ち続けることと下限の確認 |
| cplat `promptLinuxTest.cc` | 0.01 秒後に入力を止める箇所 | 停止と待機の順番によらない |
| cplat `serviceTest.cc` | 0.02 秒後に停止を求める箇所と、初期化の前に呼ぶ 0.01 秒の待機 | 順番によらない |
| cplat `syncAdditionalFailureTest.cc`、`syncSleepMsTest.cc` | 休止を使うすべての箇所 | 遅れても成功する。確かめるのは、下限か呼び出し回数 |
| cplat `syncWaitTimerWindowsTest.cc` | すべて | 時計を mock で決めている |
| testfw `mockInstanceTest.cc` | 0.1 秒の休止 | 破棄が終わらないことを確かめている |
| process-orchestration-sample `orchestrationE2ETest.cc` | 0.25 秒の休止 | 自動で再起動しないことを確かめている |
| porter `porter-trace-configTest.cc` | 再試行の 2 件 | 休止を mock で置き換えている |
| porter `certificateGenerationTest.cc`、`certificateTcpPathTest.cc`、`certificate_test_support.cc` | 条件を待つ箇所 | 10〜20 秒の上限で、条件が成り立つまで待つ |
| porter `payloadLimitTest.cc` | `sendMessage()`、`follows_replaced_peer`、`smaller_receiver_joins_while_streaming` | 10 秒の上限で繰り返す。0.3 秒の待ちは、届かなければ送り直す |
| porter `porterSendRateLimitDisconnectTest.cc` | `peer_disconnect_ends_wait` | 待機に入る前に相手を閉じても、同じ結果になる。上限は 10 秒 |
| porter `porterSendRecvHandleConcurrencyTest.cc` | `n1_disconnect_peers_while_sending` | 0.1 秒の休止は、送信と切断を重ねるためのもの |
| porter `porterSendRecvResourceLifetimeTest.cc` | 条件を待つ箇所 | 10 秒の上限で待つ。Windows への対応でディレクトリを移す |
| porter `porterSendRecvTcpCloseTest.cc` | `poll_until()`、`fill_send_queue()`、`close_or_give_up()` | 上限は 10 秒と 20 秒。0.1 秒の判定は、早まっても期待する結果が変わらない |
| porter `porterTraceSuppressTest.cc` | 表にない箇所 | 上限は 10〜20 秒。0.3 秒の静かな時間は、早まっても判定が変わらない |
| porter `tcpServerPreforkTest.cc` | 起動を待つ箇所 | 上限は 10 秒 |
| porter `potrAuthTest.cc` | `datagram_loss_retransmits_after_real_timeout` ほか | 期限を過ぎるまで待つだけで、遅れてもよい。ほかの時計は、一時ファイルの名前に使っている |
| porter `potrSendThreadTest.cc`、`potrSendThreadSplitTest.cc`、`potrSendThreadUdpBatchTest.cc` | すべて | 条件が成り立つまで待つ。上限がない箇所は、テスト 1 件の上限時間 (300 秒) で止まる |
| porter `potrServiceSendTest.cc`、`potrSendQueueTest.cc`、`unicastRawGroupTest.cc` | 表にない箇所 | 条件が成り立つまで待つか、起きないことを確かめている |

Table: 10 秒未満の時間を残す箇所と理由

| 理由 | 残す箇所 |
| --- | --- |
| 時計や待機の関数を mock で決めており、実際の時間は結果に影響しない | cplat `processTest.cc` (待機の期限 0.01〜0.5 秒)、`socketTest.cc` (0.005〜0.1 秒)、`socketWatchTest.cc` の `watch_wait_combines_deadline_timer_and_interval` など 3 件、`traceFileTest.cc`、`syncClockFailureTest.cc`、`syncBoundaryTest.cc`、`syncWaitTimerWindowsTest.cc`、`syncAdditionalFailureTest.cc` と `syncTimedLockTest.cc` (0.001〜0.005 秒)、`ipcTransportPipeTest.cc` の `WaitsReuseOneTimerUntilConnEndWaits`。porter `potrServiceCloseTest.cc`、`potrSocketIoTest.cc`、`traceRecorderTest.cc` |
| 計算の入力、または設定の読み取りの入力であり、待つ時間ではない | cplat `timespanTest.cc`、`processTest.cc` の不正な指定。porter `configFileLoadTest.cc`、`apiOpenPathsUdpTest.cc`、`apiOpenPathsUdpMtuTest.cc`、`certificatePacketTest.cc`、`pathGroupContextTest.cc`、`potrFlowControlTest/`、`potrHealthThreadEmissionTest.cc`、`potrRecvThread*`、`potrSendThread*`、`receiverReportTest/`、`threadRecv*` の各テスト |
| 期限が過ぎることを確かめる。遅れても、結果は期限切れのままである | testfw `mockInstanceTest.cc` の待ちの上限 0.1 秒。cplat `processTest.cc` の 0.02 秒と 0.05 秒、`syncLocalRwlockTest.cc`、`socketWatchTest.cc` の解除の後の 0.12 秒、`ipcIntegrationBackendTest.cc` の 0.05〜0.2 秒、`ipcServerTest.cc` と `ipcServerEventTest.cc` の停止の 0.1 秒と 0.2 秒、`ipcClientTest.cc` の 0.3 秒、`ipcTransportPipeTest.cc` の 0.01〜0.1 秒、`ipcTransportUnixLinuxTest.cc` の 0.01 秒と `deadline_after_100ms()`。porter `potrSendQueueTest.cc`、`potrHandleTest.cc` の 0.05 秒、`porterTestOutputTest.cc` の 0.2 秒、`porterSendRecvTcpCloseTest.cc` の 0.5 秒 |
| 期限切れを起こすための設定である。起きることを待つ側の上限は 10 秒以上にする | cplat `ipcIntegrationBackendTest.cc`、`ipcServerTest.cc`、`ipcServerEventTest.cc` の `idle_timeout` と `io_timeout` (0.1〜0.3 秒)。porter `follows_replaced_peer`、`ac11_silentRangePeerAfterGapIsReleased`、`ac17_replayAfterTimeoutDoesNotMoveReceiveBase` の疎通確認の期限 (1 秒)、`porterSendRateLimitSlowPeerTest.cc` の `flow_control_grace` |
| 過ぎると、すぐにやり直す。外側の上限は 10 秒以上である | cplat `call_until_ok()` の 1 回の要求 (0.5 秒)。process-orchestration-sample `wait_child_state()` の 1 回の要求 (0.5 秒)。porter `certificateGenerationTest.cc` (0.05 秒)、`payloadLimitTest.cc` (0.3 秒)、`unicastRawGroupTest.cc` と `unicastRawGroupKeyTest.cc` (0.1 秒)、`porterSendRecvPathGroupReportTest.cc` (0.02 秒)、`connect_timeout` と `reconnect_interval`、中継役の 0.001〜0.02 秒の待機 |
| 鍵の確立をやり直す間隔を兼ねる。延ばすと、やり直しが 10〜20 秒の上限に間に合わなくなる | porter `certificate_test_support.cc` の疎通確認の期限 (3 秒) |
| 起きないこと、または失敗することを、短い時間だけ確かめる | cplat `serviceLinuxRunTest.cc` の 0.3 秒と 1.5 秒 (個別に直すものを除く)、`ipcServerTest.cc` と `ipcClientTest.cc` の、失敗を期待する 0.5 秒の要求。process-orchestration-sample の、止まった子への 0.5 秒の要求。porter `certificateRejectionTest.cc` の 3 秒、`porterSendRecvTcpMultipathTest.cc` の 0.25 秒、`potrConnectedThreadsTest.cc` の 0.3 秒、`potrSendQueueResendTest.cc` の 0.05 秒、`porterTraceSuppressTest.cc` の 0.4 秒、`porterSendRecvTest.cc` の 0.15〜1.2 秒の休止、`tcp_bidir_without_periodic_health_ping_ignores_timeout` の、無視される期限 (0.5 秒) |
| 製品が呼び出す間隔や、送信の間隔をまねる | cplat `ipcServerEventTest.cc` の 0.1 秒。porter `porterSendRecvTest.cc` の 0.1 秒と 0.25 秒、疎通確認の間隔 (`*_health_interval`)、`porterTraceSuppressTest.cc` の 0.15 秒 |

### 残っていないことの確認方法

修正の後に、Git で管理しているテストのソース、`app/*/test/include/`、testfw の `include/` と `libsrc/` を、次の順に検索します。コメントと文字列は除きます。ただし、4 は設定ファイルに書く時間のため、文字列も調べます。ビルドが `obj/` の外に作る製品のソースのリンクは、Git の管理外のため対象になりません。

Table: 検索する内容

| 順番 | 内容 | 検索する語 |
| --- | --- | --- |
| 1 | 待つ関数に渡す、10000 未満の数値と既定値 | `waitForOutput`、`tryWaitForOutput`、`waitForChildOutput`、`waitForExit`、`waitForEvent`、`waitForData`、`wait_for*`、`wait_until*`、`wait_child_state`、`call_until_ok`、`timeout_ms =` |
| 2 | 10 秒未満の時間の値 | `chrono::seconds`、`chrono::milliseconds`、`cplat_timespan{`、`timespan_from_*`、`span_ms`、`SpanMs`、`deadline_after_*`、`porter_test_time_setting_ms`、`makeMs`、`makeGlobal` |
| 3 | OS の待機の関数と定数 | `poll(`、`WaitForSingleObject(`、`WaitForMultipleObjects(`、`WaitNamedPipe`、`alarm(`、`set_timeout(`、`Ms =` |
| 4 | 設定ファイルの時間 | `set*Timeout("`、`set*Interval("`、`_timeout_ = "` |
| 5 | 休止と、回数で決まる繰り返し | `sleep_for`、`sleep_until`、`sleep_ms`、`helper_sleep_ms`、`cplat_sleep`、`Sleep(`、`usleep(`、`nanosleep(`、`yield(` |
| 6 | 経過時間の上限 | `EXPECT_LT`、`EXPECT_LE`、`ASSERT_LT`、`ASSERT_LE` のうち、経過時間を比べるもの |

見つかった箇所は、「直さないテスト」と「目安の 10 秒より短くする値」のどちらかにあるものだけになります。

## IPC の切断の境界

`RepeatedIdleDisconnectsAreSafe` と `IdleTimeoutDisconnectsAndClientReconnects` の判定を、次のように変えます。

Table: 要求の結果と判定

| 最初の要求 | 同じハンドルで送る新しい要求 | 判定 |
| --- | --- | --- |
| `CPLAT_OK` | 送らない | 合格 |
| `CPLAT_ERR_EOF` | `CPLAT_OK` | 合格 |
| `CPLAT_ERR_EOF` | `CPLAT_ERR_EOF` を含む、`CPLAT_OK` 以外 | 失敗 |
| そのほか | 送らない | 失敗 |

- 新しい要求は 1 回だけ送ります。合格した場合も、応答の内容を確かめます。
- 失敗は、これまでと同じ形式で、周回、接続の番号、結果コードを出します。2 回目の失敗は、どちらの要求の失敗かが分かるようにします。
- 相手の切断は、Linux と Windows のどちらでも `CPLAT_ERR_EOF` になるため、判定は両方の OS で同じです。
- 送る前に切断を見つけてつなぎ直す動作は、`ipcClientTest` の単体テストが確かめています。この動作が壊れた場合は、そちらが失敗します。

## 全アドレスで待ち受けるテスト

### アドレスを変えるテスト

次の 5 件の待ち受けを `127.0.0.1` に変えます。`porter_test_helper.h` の `addUnicastBidirN1Service()` の既定値も、`"0.0.0.0"` から `"127.0.0.1"` に変えます。

- `n1_close_after_single_send_delivers_before_disconnect`
- `n1_pending_fin_completion_keeps_receiver_running`
- `encrypted_n1_bad_tag_does_not_consume_peer_slot`
- `n1_initial_plain_data_does_not_consume_peer_slot`
- `encrypted_n1_client_reaches_connected_before_send`

どれも `porterSendRecvTest.cc` にあります。種別の見直しで種別やテスト名が変わった場合は、置き換えた後のテストに同じ変更をします。

待ち受けのアドレスを省略すると、すべてのアドレスで待ち受けることは、単体テスト `apiOpenPathsUdpTest` で確かめます。`cplat_socket_bind()` の mock に渡ったアドレスが `CPLAT_IPV4_ADDR_ANY` であることを確認に加えます。

### 確認画面が残るテスト

マルチキャストとブロードキャストの受信では、製品が必ず `0.0.0.0` を使います。次の実行ファイルでは、最初の実行のときに画面が出る見込みです。

- `porterSendRecvTest`
- `certificateTest`
- `payloadLimitTest`
- `porterSendRateLimitTest`
- `porterTraceSuppressTest`

> [!NOTE]
> この一覧は、コードから求めたものです。検証機での確認で実際に画面が出たものに合わせて、文書の一覧を直します。

`app/porter/docs/maintenance.md` の「局所検証」に、次の内容を加えます (置く場所と文面は **設計の案**)。

```markdown
### Windows の Firewall の確認画面

マルチキャストとブロードキャストの受信は、すべてのアドレスで待ち受けます。Windows では、次のテストを初めて動かすと、Firewall の確認画面が出ます。

(実行ファイルの一覧)

「キャンセル」を選んでも、テストは成功します。同じパソコンの中の通信だけを使うためです。
新しいテストでは、マルチキャストとブロードキャストの受信のほかは、`127.0.0.1` で待ち受けてください。
```

「キャンセル」を選ぶと失敗するテストが見つかった場合は、この文面を使わず、結果を報告して仕様を改めます。

### 管理者が追加した除外範囲

テスト用ポートの払い出しは変えません。検証機の Windows 11 では、管理者が追加した除外範囲の番号でも、`127.0.0.1` と `0.0.0.0`、TCP と UDP の待ち受けがすべて成功したためです。  
`how-to-test.md` と、`testPort.h`、`testPort_windows.cc`、`testPort_impl.h` のコメントには、除外範囲をすべて避けるように読める記述があります。次の内容に直します。

- 「予約された除外範囲」は、OS や Hyper-V などが予約し、bind が失敗する範囲を指すこと。
- 管理者が `netsh` で追加した範囲は避けないこと。その範囲でも待ち受けられること (Windows 11 ビルド 26100 で確認)。

## TCP の結合テストの Windows への対応

### 割り込みの方法

処理の途中に割り込む仕組みを、Linux だけで使える `dlsym(RTLD_NEXT)` から `mock_cplat` に変えます。`porterSendRateLimitTest` と同じく、porter のソースをテストの実行ファイルに直接組み込み、porter のライブラリはリンクしません。Windows では、DLL の中の呼び出しを差し替えられないためです。

割り込みが要るテストを、新しいディレクトリ `app/porter/test/src/integration/porterSendRecvFaultTest/` に移します (名前は **設計の案**)。要らないテストは、いまの場所に残し、Windows でもビルドします。

Table: テストの移し先

| いまのファイル | テスト | 割り込む関数 | 移し先 |
| --- | --- | --- | --- |
| `porterSendRecvTcpMultipathTest.cc` | `interleaved_headers_preserve_packets`、`blocked_path_does_not_stop_other_path`、`callback_lifetime_across_paths` | `cplat_socket_recv()`、`cplat_decompress()` | 新しいディレクトリ |
| 同上 | 残りの 5 件 | なし | いまの場所 |
| `porterSendRecvTcpAllocationFailureTest.cc` | `releases_buffers_and_reopens_endpoints` | `cplat_malloc()`、`cplat_free()` | 新しいディレクトリ。Windows の省略 (`GTEST_SKIP`) は消す |
| `porterSendRecvResourceLifetimeTest.cc` | 4 件すべて | 排他、条件変数、スレッドの作成と破棄、`cplat_socket_watch_send()` | 新しいディレクトリ |
| `porterSendRecvTcpCloseTest.cc` | `close_reports_unsent_data_after_sending_is_aborted` | `cplat_monotonic_time_now()` | 新しいディレクトリ |
| 同上 | 残り | なし | いまの場所 |

- 移したファイルとスイートの名前は、ディレクトリの名前に合わせて `porterSendRecvFaultTest` で始めます。
- 割り込みは、porter から cplat への呼び出しだけに効きます。Linux のいまの方法は cplat の中の呼び出しにも効くため、回数や順番を数えるテストは、期待する値を確かめ直します。
- `porterSendRecvTcpMultipathTest.cc` が手で組み立てるパケットは、種別の見直しの後の版に合わせます。

## 再発していない 2 件の残課題

次の 2 つの残課題を閉じます。最終仕様の承認の後、ほかの作業を待たずに行います。

- testfw `261217-testfw-mock-teardown-race-backlog.md` の BL-001
- cplat `261220-cplat-timing-test-flakes-backlog.md` の BL-001

2 件とも、一覧の状態の欄を次の値にします。

```text
対策済み (継続案件 261226-test-stability)
```

「継続作業での経緯と対処」には、次の内容を書き足します。日付は、書いた日にします。

```markdown
- YYYY-MM-DD: 対策済みとして閉じました。判定を直した cplat 2a3bdfbd を含む CI で、Windows の cplat のテストが 37 回成功し、2 件の再発はありません。検証機の全体テストも 1 回成功しています。`RepeatedIdleDisconnectsAreSafe/0` の失敗の原因は特定できていませんが、失敗した Unix ドメイン ソケットの組み合わせは、cplat abc19e6d で Windows からなくなりました。再発した場合は、新しい残課題として調べます。
```

## 変えるファイル

Table: 変えるファイル

| リポジトリ | ファイル | 変更 |
| --- | --- | --- |
| testfw | `bin_internal/compute_test_signature.sh` | ライブラリの MD5 の記録と利用 |
| testfw | `makefile` | `clean` で記録のディレクトリを消す |
| testfw | `bin_test/test_library_digests.py` (新規) | 記録のテスト |
| testfw | `docs/how-to-test.md` | 記録の説明、書き方の決まり、除外範囲の説明 |
| testfw | `include/processController.h`、`libsrc/test_com/processController_windows.cc` | 待つ上限の既定値と、強制終了の後の上限 |
| testfw | `docs/process-control-api.md`、`docs/about-test-phase.md` | 既定値と、例の上限 |
| testfw | `test/src/mockInstanceTest/mockInstanceTest.cc` | 「個別に直すテスト」の修正 |
| testfw | `include/testPort.h`、`libsrc/test_com/testPort_windows.cc`、`libsrc/test_com/testPort_impl.h` | 除外範囲のコメント |
| makefw | `docs/build-configurations.md` | 署名の計算で記録を使うことの説明 |
| cjson | `cjsonJsoncTest.cc` | 上限の変更 |
| cplat | 3 つの分類の表にあるファイル、`docs/ipc-manual-verification.md` | テストの修正と、IPC の判定の説明 |
| process-orchestration-sample | `orchestrationE2ETest.cc`、`orchestratorClientTest.cc` | 上限の変更 |
| porter | 3 つの分類の表にあるファイル、`porter_test_helper.h`、`apiOpenPathsUdpTest.cc`、`porterSendRecvFaultTest/` (新規) | テストの修正と移動 |
| porter | `test/src/integration/porterSendRecvTest/README.md` | 例の上限 |
| porter | `docs/maintenance.md` | 確認画面の説明。「Linux の動的シンボル解決を使用します」と「Windows/MSVC での実行は未確認です」の削除 |
| ルート (app/general) | `.agents/skills/create-unit-test/SKILL.md` | 決まりへの参照 |

## 互換性への影響

- 製品の動作、公開の関数、設定ファイルへの影響はありません。
- 取り込んだ後の最初の `make test` では、すべてのテストが作り直され、もう一度動きます。署名に `compute_test_signature.sh` の内容が含まれるためです。
- `addUnicastBidirN1Service()` の待ち受けの既定値に頼るテストは、`127.0.0.1` で待ち受けます。ほかのアドレスで受けるテストを書く場合は、アドレスを明示します。
- テスト名を変えるものがあります。名前を `FILTER` などで指定している場合は、新しい名前にします。
- 上限と、過ぎないことを前提とする期限を延ばしても、成功する場合の時間は変わりません。失敗する場合は、失敗と分かるまでの時間が延びます。
- `waitForOutput()` と `tryWaitForOutput()` の上限を省略すると、5 秒ではなく 10 秒まで待ちます。
- 必ず期限まで待つテストは、成功する場合も長くなります。次の表は、設定する値から求めた見込みで、測った値ではありません。

Table: 成功する場合の時間が変わるテストの見込み

| テスト | 変化 |
| --- | --- |
| `processTest.cc` の、期限を 3 秒にする Linux の 4 件 | 1 件につき約 2.5〜3 秒長くなる |
| `processTest.cc` の、期限を 5 秒にする Windows の 2 件 | 1 件につき約 2〜3 秒長くなる |
| `unicast_data_resets_health_timeout_without_ping`、`health_timeout_clears_pending_fin_before_new_session` | それぞれ約 11 秒、約 9 秒長くなる |
| `unicast_raw_recent_data_defers_ping_until_last_data_interval` | 約 10〜20 秒長くなる |
| `ac18_ac19_certModeInitiatorNamesAndPartialSend` | 約 9 秒長くなる |
| `keepsSendingAndRecovers` (3 例) | 1 例につき、期限を 1 回待つごとに約 3 秒長くなる |
| `lost_data_is_retransmitted_while_sender_is_stopped` | 1 例につき約 4〜6 秒長くなる |
| `close_delivers_queued_messages_beyond_health_timeout`、`control_packets_are_sent_while_budget_is_negative` | 1 例につき約 3〜5 秒長くなる |
| `RunShellSyncCapturesOutputAndTerminatesJobOnTimeout` | 約 5 秒短くなる |
| `ManagedRunSyncReturnsCanceledWhileParentTerminationIsPending`、`run_service_sends_watchdog_while_on_run_waits` | 固定の待ちがなくなり、短くなる |

## テスト

Table: 確かめる内容

| 対象 | 確かめること | OS | 方法 |
| --- | --- | --- | --- |
| MD5 の記録 | 情報が同じなら、記録に書いた偽の MD5 を使うこと。大きさ、更新時刻、ファイル番号のどれかが違えば読み直すこと | 両方 | `test_library_digests.py` |
| MD5 の記録 | 更新時刻を元に戻した書き換えを見つけること | Linux | 同上 |
| MD5 の記録 | 壊れた記録、書けない場所、同時の実行、更新から 2 秒以内のファイル | 両方 | 同上 |
| MD5 の記録 | 記録がある場合とない場合で、出力の全体が同じこと | 両方 | 同上 |
| 署名の判定 | ライブラリを作り直すと、テストがもう一度動くこと | 両方 | 既存の `test_build_input_signature.py` |
| すべてのテスト | 「残っていないことの確認方法」の検索で、決まりに合わない箇所が残っていないこと | 不要 | 手動 |
| 期限を延ばしたテスト | 変更の前後の時間を比べ、延びたものが「互換性への影響」の表のテストだけであること | テストが動く OS | テストの結果の時間 |
| 個別に直したテスト | 待機や判定の直前に 1 秒の休止を一時的に入れても成功すること。休止はコミットしない (**設計の案**) | テストが動く OS | 手動 |
| 直したテスト | 確かめたい動作を一時的に壊すと、失敗すること。時間の上限を消したテストを対象とする (**設計の案**) | 同上 | 手動 |
| Windows に対応した TCP のテスト | Linux と同じ件数が動き、成功すること | 両方 | `make test` |
| Firewall の確認画面 | 画面が出る実行ファイルと、「キャンセル」を選んだ後の結果 | 検証機の Windows | 手動 |

## 受入条件

1. 何も変えずに `make test` を 2 回続けると、2 回目はライブラリを読みません。記録に偽の値を入れたテストで確かめます。
2. 大きさ、更新時刻、ファイル番号のどれかが変わったライブラリは読み直します。Linux では、更新時刻を元に戻した書き換えも読み直します。
3. 記録が壊れている場合、書けない場合、複数の make が同時に使う場合も、`compute_test_signature.sh` の出力は、記録がない場合と同じです。
4. `framework/testfw` の `make clean` で、記録のディレクトリがなくなります。
5. Windows で見つけられない変更と、その対処が、`how-to-test.md` に書かれています。
6. 「上限を延ばすだけの箇所」、「疎通確認の期限を延ばすだけの箇所」、「個別に直すテスト」の表にある箇所が、すべて表のとおりに直っています。ほかの案件でなくなったテストは、そのことを記録します。
7. 個別に直したテストが、待機や判定の直前に 1 秒の休止を入れても成功します。
8. 書き方の決まりが、`how-to-test.md` にあります。決まりに合わない既存のテストは残っていません。「残っていないことの確認方法」で検索し、残した箇所とその理由の一覧を、実装の記録に載せて確かめます。
9. `RepeatedIdleDisconnectsAreSafe` が、`CPLAT_ERR_EOF` の後の新しい要求の成功を合格とし、ほかのエラーを失敗とします。
10. `porter-test.exe` を使うテストで、Firewall の確認画面が出ません。検証機の Windows で確かめます。
11. 確認画面が残るテストで「キャンセル」を選んでも、テストが成功します。検証機の Windows で、画面が出た実行ファイルごとに確かめます。
12. 待ち受けのアドレスを省略すると `CPLAT_IPV4_ADDR_ANY` で bind することを、`apiOpenPathsUdpTest` が確かめています。
13. 「TCP の結合テストの Windows への対応」の表のテストが、Linux と Windows の両方で、省略されずに成功します。porter のテストに `dlsym(RTLD_NEXT)` が残っていません。
14. 管理者が追加した除外範囲の説明が、`how-to-test.md` とコメントに書かれています。
15. 2 つの残課題の状態が、同じ値で閉じています。
16. 変更を含む CI が、Linux と Windows で成功し、新しい警告がありません。

## 文書とコメントへの反映

Table: 正本の文書とコメントの変更

| 文書 | 変更 |
| --- | --- |
| `framework/testfw/docs/how-to-test.md` | 「再テストのスキップ」に、ライブラリは大きさ、更新時刻、ファイル番号が同じなら記録した MD5 を使うこと、記録の場所、Windows で見つけられない変更と対処を書く |
| 同上 | 書き方の決まりの節を加える。除外範囲の説明を直す |
| `framework/testfw/docs/process-control-api.md` | `waitForOutput()` と `tryWaitForOutput()` の既定値を 10000 にし、例の上限を 10 秒以上にする |
| `framework/testfw/docs/about-test-phase.md`、`porterSendRecvTest` の `README.md` | 例の上限を 10 秒以上にする |
| `framework/makefw/docs/build-configurations.md` | 署名の計算の説明に、ライブラリの MD5 の記録を使うことを加え、`how-to-test.md` を参照する |
| `app/cplat/docs/ipc-manual-verification.md` | `RepeatedIdleDisconnectsAreSafe` の判定を書く |
| `app/porter/docs/maintenance.md` | 確認画面の説明を加え、2 経路の TCP のテストの説明を、両方の OS で動く内容に直す |
| `compute_test_signature.sh` のコメント | 比べる情報、記録しない条件、Windows の制約を書く |
| `ipcIntegrationBackendTest.cc` のコメント | `CPLAT_ERR_EOF` を「調査中は失敗として記録する」という説明を、新しい判定に直す |

## 作業の順序

Table: 作業の順序

| 順番 | 作業 | 始める条件 |
| --- | --- | --- |
| 1 | 2 件の残課題を閉じる | 最終仕様の承認 |
| 2 | 除外範囲の説明 | 同上 |
| 3 | testfw の既定値と、testfw、cjson、cplat、process-orchestration-sample のテストの修正 | cplat は、休止への対応 (サービスとセッション) の変更が取り込まれた後。`serviceTest`、`serviceLinuxEventsTest`、`processTest` などの同じファイルを変えるため。ほかは、最終仕様の承認の後 |
| 4 | MD5 の記録 | CI の並列度を変えた後の、3 回の CI の時間の測定が終わっていること。途中で変えると、並列度の効果を比べられないため |
| 5 | `build-configurations.md` の説明 | 4 と、差分ビルドの変更の後 |
| 6 | porter の待ち受けのアドレスと、TCP の結合テストの Windows への対応 | 種別の見直しの後、TCP の送達の結果の実装の前。TCP の変更を、Windows の 2 経路でも確かめられるようにするため |
| 7 | 検証機の Windows での確認画面の確認と、`maintenance.md` の説明 | 6 の後 |
| 8 | porter の残りのテストの修正。全体を検索し、残っていないことを確かめてから、書き方の決まりを `how-to-test.md` に加える | 3 と 6、種別の見直し、TCP の送達の結果の実装の後 |

6 で変えるファイルのうち、`porterSendRecvTcpMultipathTest.cc`、`porterSendRecvTcpCloseTest.cc`、`porterSendRecvResourceLifetimeTest.cc` は、上限と疎通確認の期限も 6 で直します (**設計の案**)。`porterSendRecvTest.cc` は、6 で待ち受けのアドレスだけを変え、上限は 8 で直します。  
テストの規範と検査の案件も、cplat と porter のテストを一括で変えます。3、6、8 は、その一括の変更と同時には行いません。  
決まりを最後に加えるのは、文書に加えた時点で、既存のテストがすべて決まりに合っている状態にするためです (**設計の案**)。
