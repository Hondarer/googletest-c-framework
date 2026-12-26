<!--
生成元: agree-before-implement スキル
文書種別: 全体管理文書 (overview)
最終更新日時: 2026-12-26 15:31:30 JST
最終更新エージェント: claude code / セッション ID: session_01KJc53T1R1GDcwNHSVt5a4a
稼働 OS: Linux (WSL)
上流文書: `../../../../../app/cplat/docs/prompts/current/261215-cplat-line-buffer-backlog.md` (BL-001)
下流文書: `261217-testfw-mock-teardown-race-discussion.md`、`261217-testfw-mock-teardown-race-lightadr.md`、`261217-testfw-mock-teardown-race-design.md`、`261217-testfw-mock-teardown-race-backlog.md` (未作成・削除あり)
再開手順: 作業前に agree-before-implement スキル (`SKILL.md`) を読み込んでください (正規のスキル配置先に見つからない場合は、ワークスペースや環境内のパスから探索してください)。この文書と最新の検討用 Markdown、対象成果物の実態を照合し、作業 WBS の `← **CURRENT**` (並行待機時は `🔁️`) から再開します。
-->

# 261217 mock の破棄の競合 全体管理

## 案件の識別

検討 ID: 261217-testfw-mock-teardown-race

検討用 Markdown の版: 4

状態: 完了

## 作業 WBS と進捗管理

凡例: ⏸️ 未着手、🔁️ 実施中、🚫 ブロック中、⚠️ 要注意、✅ 完了。現在取り組んでいる末端項目の末尾に `← **CURRENT**` を付けます。

- ✅ 1. 検討用 Markdown のための情報収集と質問の実施
    - ✅ 1.1. 前提条件と要求事項の調査 (対策元の BL-001 の原因の調査結果、mock の呼び出し口の件数、`mock_instance.h` の登録と解除)
    - ✅ 1.2. 課題・論点の抽出と確認項目 ([Q-001](261217-testfw-mock-teardown-race-discussion.md#q-001-対策の方式) から [Q-007](261217-testfw-mock-teardown-race-discussion.md#q-007-ほかの案件との順序)) の作成
    - ✅ 1.3. ユーザー回答の受付と記録 (版 1 の Q-001 から Q-007)
    - ✅ 1.4. 回答検証、簡易 ADR (`lightadr.md`) 反映 (LADR-001 から LADR-007)、WBS 見直し (版 2)
    - ✅ 1.5. ユーザー回答の受付と記録 (版 3。呼び出し口の調査で分かった事実による [Q-008](261217-testfw-mock-teardown-race-discussion.md#q-008-既存のテストで待ちが起きた場合の進め方) から [Q-011](261217-testfw-mock-teardown-race-discussion.md#q-011-テストの中の独自の呼び出し口))
    - ✅ 1.6. 回答検証、簡易 ADR 反映、WBS 見直し (版 4)
- ✅ 2. 前提合意と残懸念の解消 (第 1 ゲート: 自動通過)
    - ✅ 2.1. 全論点の未解決事項・質問の解消確認
    - ✅ 2.2. 方針確定・簡易 ADR 一致確認・合意版記録
    - ✅ 2.3. Q-008 から Q-011 の解決後の残懸念の再確認と合意版の記録
- ✅ 3. 最終仕様 (`design.md`) の作成と承認の受付 (第 2 ゲート)
    - ✅ 3.1. 最終仕様 (`261217-testfw-mock-teardown-race-design.md`) の作成 (呼び出し口の変種の調査は kiro-cli で完了。手書き 1,269 か所、マクロの展開を含め 2,073 か所。Q-008 から Q-011 の回答を反映して作成)
    - ✅ 3.2. 受入条件と整合性の確認 (A-1 から A-7。簡易 ADR の LADR-001 から LADR-011 と一致)
    - ✅ 3.3. 最終仕様の承認の受付 (第 2 ゲート)
- ✅ 4. 承認された最終仕様に従った作業の実施
    - ✅ 4.1. 共通の仕組みの実装と単体テスト (移行の間だけの切り替えを含む。framework/testfw) (kiro-cli に委譲。`--trust-all-tools` で起動)。`mockInstanceTest` は WSL と Windows で 10 件成功
    - ✅ 4.2. testfw の mock の呼び出し口の移行と、生成マクロのヘッダーの削除 (GPT-6.3-Astra に委譲。`--dangerously-bypass-approvals-and-sandbox` で起動)。testfw の `make` と `make test` は WSL と Windows で成功
    - ✅ 4.3. cplat の mock とテストの移行 (`endpointTest`、`ipcClientTest` の 6 つのテストを含む) (GPT-6.3-Astra に委譲。`--dangerously-bypass-approvals-and-sandbox` で起動)。移行はコミット済み。Windows でのビルドとテストは成功。受入条件 A-1 (16 並列、各 4,000 回) は異常終了 0 件
    - ✅ 4.4. porter と、calc、cjson、lua、sqlite、zlib、openssl の mock の移行 (戻らない関数を含む) (GPT-6.3-Astra に委譲。`--dangerously-bypass-approvals-and-sandbox` で起動)。WSL の局所テストは成功。Windows でのビルドとテストも成功
    - ✅ 4.5. 全体のテストによる待ちの洗い出しと、該当するテストの修正 (WSL と Windows) (WSL と Windows の全体のテストで、待ちの報告は 0 件。Windows の 1 回目で負荷により失敗した cplat の時間の判定のテスト 2 件は [BL-001](261217-testfw-mock-teardown-race-backlog.md#bl-001-cplat-の時間の判定のテストが全体テストの負荷の下で失敗する)。再実行では、未実行だった 11 の app を含めて最後まで実行し、mock の変更と関係のない porter のテスト 1 件の不具合 (初期化されないスロットの読み出し) を別の案件で修正)
    - ✅ 4.6. 移行の間だけの切り替えの除去と、局所テストの再実行 (`include/mock_instance.h` の切り替えの節と分岐、`mockInstanceTest` の環境変数の補助と report_only のテスト 1 件を削除。mockInstanceTest は 9 件成功、`.warn` なし。`git grep TESTFW_MOCK_DRAIN_REPORT_ONLY` は、作業の記録 (`docs/prompts/`) を除いて 0 件。環境変数がないときの経路は変わらないため、ほかのテストは CI 51829058256 などで成功)
    - ✅ 4.7. 文書とスキルの更新 (agy に委譲。`docs/how-to-mock.md` に「呼び出し口のガードと破棄の待ち」の節を新設し正本とした。`docs/mock-injection-technique.md`、`app/general/docs/testing-tutorial.md` の例を規則 A の形に改め、mock を作る 4 つのスキルの正本にガードの使用と正本の参照を追記。`include/mock_instance.h` のコメントは要件を満たしていたため変更なし。text_style_jp.py の指摘なし)
    - ✅ 4.8. 再現の条件での確認と、受入条件との照合、簡易 ADR の最終確認 (A-1: `ipcClientTest` を 16 並列、各 4,000 回で異常終了 0 件。A-2: Windows の `mockInstanceTest` は 4.6 の後に 9 件成功。A-3、A-5、A-6 は `git grep` で確認。A-4 は 4.5 の全体のテスト、A-7 は 4.7 で確認。簡易 ADR は LADR-005 に 7 つのテストを直した事実を追記し、ほかの決定は実施と一致)
    - ✅ 4.9. 残課題一覧の整理と、対策元 (cplat の行バッファーの案件の BL-001) の最終状態の記録 (残課題は BL-001 の 1 件で整理済み。対策元の BL-001 は対応済み)
- ✅ 5. 成果物の承認の受付 (第 3 ゲート)
    - ✅ 5.1. 成果物・検証結果・残課題の提示 (ほかの案件と一緒に一覧で提示するため待機)
    - ✅ 5.2. 成果物の承認の受付 (第 3 ゲート・終了処理)

## 対象と参照資料

対象成果物: 確定 (`framework/testfw/include/mock_instance.h`、各 mock の呼び出し口のソース、`app/cplat/test/` の `ipcClientTest.cc`、mock を作るスキル)

今回の対象範囲: 対策元の BL-001 (mock の破棄と、別のスレッドからの mock の呼び出しの競合)。すべての mock の呼び出し口と `ipcClientTest` の 6 つのテストを含みます (LADR-001、LADR-003、LADR-005)。

書き込み可能な検討文書: この文書、検討用 Markdown (`discussion.md`)、簡易 ADR (`lightadr.md`)、残課題一覧 (`backlog.md`)、対策元の `app/cplat/docs/prompts/current/261215-cplat-line-buffer-backlog.md`

参照資料と版:

- 対策元: `app/cplat/docs/prompts/current/261215-cplat-line-buffer-backlog.md` の BL-001 (2026-12-17 の原因の調査結果を含む)
- `framework/testfw/include/mock_instance.h` (testfw の 2026-12-17 時点)
- `app/cplat/test/libsrc/mock_cplat/mock_cplat.cc` (登録の側の競合の対策のコメント)

## 観点別の確認

| 観点 | 状態 | 根拠・関連 Q |
| --- | --- | --- |
| 目的・利用者 | 確認済み | CI の不定期な異常終了をなくし、テストを書く人が競合を意識せずに済むこと (対策元の BL-001) |
| 範囲・境界 | 確認済み | [Q-001](261217-testfw-mock-teardown-race-discussion.md#q-001-対策の方式)、[Q-003](261217-testfw-mock-teardown-race-discussion.md#q-003-対象にする-mock)、[Q-005](261217-testfw-mock-teardown-race-discussion.md#q-005-ipcclienttest-のテストの扱い) |
| 入力・根拠 | 確認済み | 対策元の BL-001 の再現と gdb の記録 |
| 整合性・依存関係 | 確認済み | [Q-007](261217-testfw-mock-teardown-race-discussion.md#q-007-ほかの案件との順序) |
| 実現性・例外 | 確認済み | [Q-002](261217-testfw-mock-teardown-race-discussion.md#q-002-待ちの上限と失敗のさせ方)、[Q-004](261217-testfw-mock-teardown-race-discussion.md#q-004-呼び出し口の移し方) |
| 受入条件・検証 | 確認済み | [Q-006](261217-testfw-mock-teardown-race-discussion.md#q-006-受入の確認の方法) |

## 質問一覧

| Q-ID | 論点 | 状態 | 依存・関連 | 反映先の決定 |
| --- | --- | --- | --- | --- |
| [Q-001](261217-testfw-mock-teardown-race-discussion.md#q-001-対策の方式) | 対策の方式 | 解決済み | なし | [LADR-001](261217-testfw-mock-teardown-race-lightadr.md#ladr-001-対策の方式) |
| [Q-002](261217-testfw-mock-teardown-race-discussion.md#q-002-待ちの上限と失敗のさせ方) | 待ちの上限と失敗のさせ方 | 解決済み | Q-001 | [LADR-002](261217-testfw-mock-teardown-race-lightadr.md#ladr-002-待ちの上限と失敗のさせ方) |
| [Q-003](261217-testfw-mock-teardown-race-discussion.md#q-003-対象にする-mock) | 対象にする mock | 解決済み | Q-001 | [LADR-003](261217-testfw-mock-teardown-race-lightadr.md#ladr-003-対象にする-mock) |
| [Q-004](261217-testfw-mock-teardown-race-discussion.md#q-004-呼び出し口の移し方) | 呼び出し口の移し方 | 解決済み | Q-001、Q-003 | [LADR-004](261217-testfw-mock-teardown-race-lightadr.md#ladr-004-呼び出し口の移し方) |
| [Q-005](261217-testfw-mock-teardown-race-discussion.md#q-005-ipcclienttest-のテストの扱い) | ipcClientTest のテストの扱い | 解決済み | Q-001 | [LADR-005](261217-testfw-mock-teardown-race-lightadr.md#ladr-005-ipcclienttest-のテストの扱い) |
| [Q-006](261217-testfw-mock-teardown-race-discussion.md#q-006-受入の確認の方法) | 受入の確認の方法 | 解決済み | Q-001 | [LADR-006](261217-testfw-mock-teardown-race-lightadr.md#ladr-006-受入の確認の方法) |
| [Q-007](261217-testfw-mock-teardown-race-discussion.md#q-007-ほかの案件との順序) | ほかの案件との順序 | 解決済み | なし | [LADR-007](261217-testfw-mock-teardown-race-lightadr.md#ladr-007-ほかの案件との順序) |
| [Q-008](261217-testfw-mock-teardown-race-discussion.md#q-008-既存のテストで待ちが起きた場合の進め方) | 既存のテストで待ちが起きた場合の進め方 | 解決済み | Q-002、Q-005、Q-006 | [LADR-008](261217-testfw-mock-teardown-race-lightadr.md#ladr-008-既存のテストで待ちが起きた場合の進め方) |
| [Q-009](261217-testfw-mock-teardown-race-discussion.md#q-009-戻らない関数の呼び出し口) | 戻らない関数の呼び出し口 | 解決済み | Q-004 | [LADR-009](261217-testfw-mock-teardown-race-lightadr.md#ladr-009-戻らない関数の呼び出し口) |
| [Q-010](261217-testfw-mock-teardown-race-discussion.md#q-010-未使用の-mock-の生成マクロ) | 未使用の mock の生成マクロ | 解決済み | Q-003 | [LADR-010](261217-testfw-mock-teardown-race-lightadr.md#ladr-010-未使用の-mock-の生成マクロ) |
| [Q-011](261217-testfw-mock-teardown-race-discussion.md#q-011-テストの中の独自の呼び出し口) | テストの中の独自の呼び出し口 | 解決済み | Q-003 | [LADR-011](261217-testfw-mock-teardown-race-lightadr.md#ladr-011-テストの中の独自の呼び出し口) |

## 対象成果物と合意版

最終仕様の設計書: `261217-testfw-mock-teardown-race-design.md`

検討用 Markdown の合意版 (第 1 ゲート): 版 4 (2026-12-17。Q-001 から Q-011 がすべて解決済み)

最終仕様の合意版 (第 2 ゲート): 2026-12-17 承認 (Q-001 から Q-011 を反映した版)

更新予定の成果物: `framework/testfw/include/mock_instance.h` ほかの共通の仕組みと単体テスト、testfw、cplat、porter、calc、cjson、lua、sqlite、zlib の mock の呼び出し口、`app/cplat/test/` の `ipcClientTest.cc`、mock を作る 4 つのスキル

受入条件: 最終仕様の A-1 から A-7 (再現の条件での異常終了 0 件、共通の仕組みの単体テスト、すべての呼び出し口のガードの形、Linux と Windows の全体のテスト、移行の間だけの切り替えの除去、生成マクロのヘッダーの削除、文書とスキルの更新)

## 経緯

| 日時 (JST) | 出来事 | 内容・参照先 |
| --- | --- | --- |
| 2026-12-17 21:12 | 案件の開始 | 全体管理文書と検討用 Markdown (版 1、Q-001 から Q-007) を作成。対策元の BL-001 の下流文書にこの案件を記録 |
| 2026-12-17 21:27 | 版 1 の回答の反映と第 1 ゲートの通過 | Q-001 から Q-007 の回答を反映し (版 2)、簡易 ADR (LADR-001 から LADR-007) を作成しました。6 観点を確認済みとし、第 1 ゲートを自動通過しました |
| 2026-12-17 21:47 | 呼び出し口の調査の完了と Q-008 から Q-011 の追加 | kiro-cli の調査で、呼び出し口は手書き 1,269 か所、マクロの展開を含め 2,073 か所と分かりました。2 つの書き換えの規則 (if の初期化のガードと、三項演算子の置き換え) で 14 か所を除いて移せます。調査で出た論点を Q-008 から Q-011 として追加しました (版 3) |
| 2026-12-17 21:50 | 版 3 の回答の反映と第 1 ゲートの再通過 | Q-008 から Q-011 の回答 (すべて A) を反映し (版 4)、簡易 ADR に LADR-008 から LADR-011 を追加しました。第 1 ゲートを再通過し、最終仕様の作成に着手しました |
| 2026-12-17 21:53 | 最終仕様の作成と第 2 ゲートの提示 | 最終仕様 (`261217-testfw-mock-teardown-race-design.md`) を作成し、承認を依頼しました。対策元の BL-001 を対応中にしました |
| 2026-12-17 21:55 | 第 2 ゲートの通過 | ユーザーが対話で最終仕様を承認しました。実装は、testfw と cplat を変えるほかの案件 (char 配列の容量の全体の検証、cplat 便利マクロ) と並行させず、その完了後に着手します |
| 2026-12-19 14:42 | 4.1 の着手 | cplat 便利マクロの案件の 4.8 (同じ testfw の mock を変更) の完了を受け、共通の仕組みの実装と単体テスト (4.1) を kiro-cli に委譲しました (`--trust-all-tools` で起動) |
| 2026-12-19 14:48 | 4.1 の実装の受領と 4.2 の着手 | kiro-cli が `mock_instance.h` に共通の仕組み (`MockSlotState`、`mockThreadDepth`、`loadSlot`、`storeSlot`、`MockCall`、`drainMockCalls`、`TESTFW_MOCK_ACQUIRE`、`TESTFW_MOCK_DISPATCH`、移行の間だけの切り替え) を実装し、`mockInstanceTest` に 8 件のテストを足しました (計 10 件、WSL で成功、`.warn` なし)。仕様にない細目として、テストで待ちの上限を短くする `mockDrainLimitMs()`、スロットが自分を指す場合だけ nullptr を書いて待つこと (既存の多重生成の拒否と整合)、`TESTFW_MOCK_DISPATCH` の戻り値の型を `decltype(fallback_call)` にすることを確かめ、仕様と矛盾しないと判断しました。Windows の確認を Windows 側のセッションに依頼し、4.2 に着手しました |
| 2026-12-19 14:58 | 4.1 の Windows の確認 | Windows 側のセッションが、ルート 66a613e5 で framework/testfw の `make` (397 秒) と `mockInstanceTest` の `make` と `make test` を実行しました (cl 19.50 x64)。10 件すべて成功し、コンパイルの警告と内容のある `.warn` はありませんでした。受入条件 A-2 を満たしたため、4.1 を完了にしました |
| 2026-12-19 15:05 | 4.2 の移行の受領 | GPT-6.3-Astra が testfw の呼び出し口を移行しました (規則 A が 248 ファイル 395 か所、規則 B が 23 ファイル 42 か所)。`mock_pthread_extra.cc` のマクロの中の 3 か所の置換の漏れを手で直し、libc の `else if` の 5 か所を目で確かめました。`mock_factory_head.h` と `mock_factory_tail.h` を削除しました。スロットの比較 (`!= nullptr`) の残りは 0 件です。WSL で testfw の `make` と `make test` が成功し、`.warn` はありません。Windows でだけコンパイルされる 148 ファイルの確認を Windows 側のセッションに依頼しました |
| 2026-12-19 15:06 | 4.3 の着手 | cplat の mock とテストの移行 (4.3) を GPT-6.3-Astra に委譲しました (`--dangerously-bypass-approvals-and-sandbox` で起動)。4.2 の Windows の確認と並行して進めます |
| 2026-12-19 16:17 | 4.2 の Windows の確認 | Windows 側のセッションが、ルート 8c6ccc35 で framework/testfw の `make` (3,045 秒) と `make test` (1,174 秒) を実行しました (cl 19.50 x64)。Windows でだけコンパイルされる 148 ファイルを含めてビルドが成功し、テストは 14 件すべて成功しました (`mockInstanceTest` は依存の変更がないため省略され、4.1 の確認で 10 件成功済み)。コンパイルの警告と内容のある `.warn` はありませんでした。受入条件 A-3 (testfw の範囲) と A-6 を満たしたため、4.2 を完了にしました |
| 2026-12-19 16:19 | 4.3 の移行の受領 | GPT-6.3-Astra が cplat の mock の呼び出し口を移行しました (600 ファイル、ソース上で 621 か所、マクロの展開後で 720 か所)。`mock_cplat_vsnprintf.cc` と `cplat_abort_at` を目で確かめ、スロットの比較 (`!= nullptr`) の残りが 0 件であることを確かめました。`endpointTest` の独自の mock を登録と解除のマクロの形に改めました。`ipcClientTest` は、最終仕様では 6 つのテストとしていましたが、サーバーの稼働中に mock を作るテストは 7 つありました。最終仕様の意図 (サーバーの稼働中に mock を作るテストを、mock を作る前にサーバーを止める形に改める) に従い、7 つすべてを直しました。WSL の `endpointTest` (16 件)、`ipcClientTest` (26 件)、sync (154 件) が成功し、`.warn` はありません。cplat 2 件のコミット (ルート 640e67f9) の後、受入条件 A-1 の確認 (16 並列、`--gtest_repeat=4000`) を WSL で始め、Windows でのビルドとテストを Windows 側のセッションに依頼しました |
| 2026-12-19 16:43 | 4.3 の Windows の確認 | Windows 側のセッションが、ルート 44248d38 で framework/testfw (105 秒)、app/cplat/test/libsrc (920 秒)、`endpointTest`、`ipcClientTest` の `make` と `make test` を直列に実行しました (cl 19.50 x64)。Windows でだけコンパイルされる 41 ファイルを含めてビルドが成功し、`endpointTest` 18 件と `ipcClientTest` 23 件がすべて成功しました。コンパイルの警告と内容のある `.warn` はありませんでした。WSL の A-1 の確認は継続中です (16:43 の時点で、各プロセスが約 1,500 回まで失敗なしで進行) |
| 2026-12-19 16:49 | 4.4 の着手 | porter サービス再編成の案件の U-01 (porter のライブラリを使う確認) が終わったため、porter と、calc、cjson、lua、sqlite、zlib、openssl の mock の移行 (4.4) を GPT-6.3-Astra に委譲しました (`--dangerously-bypass-approvals-and-sandbox` で起動)。4.3 の A-1 の確認は継続中です |
| 2026-12-19 17:17 | 4.4 の移行の受領 | GPT-6.3-Astra が 7 つの app の 212 ファイル 225 か所 (マクロの展開後で Linux 911 か所、Windows 915 か所) を移行し、lua の `lua_error` と `luaL_error` を戻らない関数の形にしました。スロットの比較の残りは 0 件です。lua の関数一覧のヘッダーで、置換ヘッダーの生成器 (`framework/testfw/bin_internal/generate_shared_lib_mock_overrides.py`) が `_RET` と `_VOID` しか読まないため、`MOCK_LUA_NORETURN_RET` を経由する回避策が入っていました。回避策をやめ、生成器が `_NORETURN` の行を戻り値のある行として読むように直し、`bin_test` にテストを足しました (8 件成功)。関数一覧のヘッダーは `MOCK_LUA_NORETURN` を直接使い、インクルード元が定義しない場合は `MOCK_LUA_RET` と同じに扱います。再生成した置換ヘッダーは変わらず、lua のテストが成功しました。WSL の局所テストは計 156 件成功し、`.warn` はありません |
| 2026-12-19 17:23 | 4.3 の完了 | 受入条件 A-1 の確認 (WSL で `ipcClientTest` を 16 並列、各 `--gtest_repeat=4000`、16:18 から 17:23) が終わりました。16 プロセスすべてが終了コード 0 で、計 64,000 回の実行で失敗と異常終了は 0 件でした。Windows の確認とあわせて、4.3 を完了にしました |
| 2026-12-19 17:38 | 4.5 の許可の受領 | ユーザーから、4.5 の全体のテスト (`TESTFW_MOCK_DRAIN_REPORT_ONLY=1` を付けたルートの `make` と `make test`) を WSL と Windows で進める許可を受けました。Windows 側のセッションから、WSL の重いビルドを Windows のビルドと重ねないよう依頼を受けているため、WSL の全体のテストは Windows の 4.4 の確認の完了後に始めます |
| 2026-12-19 17:38 | 4.5 の順番の決定 | Windows 側のセッションから、4.4 の確認は 18:05 から 18:15 に終わる見込みとの連絡を受けました。全体のテストの順番は、Windows 側の記録 (WSL の重いビルドと重なり、空きコミットが減って MSVC の C3859、C1076、LNK2001 で失敗した例) を根拠に、WSL の全体のテスト、WSL のページ キャッシュの解放 (sync と drop_caches)、Windows の全体のテスト (約 7.5 時間) の順に直列で行います。Windows の全体のテストの間は、WSL の重いビルドを控えます |
| 2026-12-19 17:58 | 4.4 の完了 | Windows 側のセッションが MSVC (cl 19.50 x64) で、testfw と 7 つの app の mock のライブラリを作り直し、calc 50 件、cjson 36 件、lua 12 件、sqlite 13 件、zlib 22 件、openssl 3 件、porter の 3 つのディレクトリの 20 件のテストを実行しました。すべて成功し、MSVC の警告とエラー、内容のある `.warn` はありません (17:18 から 17:57)。Windows でだけ生成される呼び出し口 (sqlite の `sqlite3_win32_set_directory` 系、zlib の `gzopen_w`) もビルドできました。4.4 を完了にしました |
| 2026-12-19 17:58 | 4.5 の着手 | WSL で `TESTFW_MOCK_DRAIN_REPORT_ONLY=1` を付けて、ルートの `make` と `make test` を始めました |
| 2026-12-19 20:05 | 4.5 の WSL の結果と Windows への依頼 | WSL の全体のテスト (`TESTFW_MOCK_DRAIN_REPORT_ONLY=1`) が終わりました。ルートの `make` は 17:58 から 18:48、`make test` は 18:48 から 20:04 で、どちらも終了コード 0 です。257 件の集計でテストの失敗は 0 件で、内容のある `.warn` はありません。待ちが上限を超えた報告 (行頭が `[TESTFW_MOCK_DRAIN_REPORT_ONLY]` の行) は、ログとテストの結果のファイルのどちらにも 0 件でした。sync と drop_caches で WSL のページ キャッシュ (56 GB) を解放してから、Windows 側のセッションに全体のテストを依頼しました |
| 2026-12-20 00:12 | Windows の全体のテストの結果の受領と再実行の依頼 | 待ちの報告は 0 件でした。cplat の時間の判定のテスト 2 件が負荷で失敗し (単独では成功)、依存する 11 の app が未実行のため、最新の main でルートの make test の再実行を依頼しました。2 件は [BL-001](261217-testfw-mock-teardown-race-backlog.md#bl-001-cplat-の時間の判定のテストが全体テストの負荷の下で失敗する) に記録しました |
| 2026-12-20 02:05 | 4.5 の完了と 4.6 の着手 | Windows の再実行でも待ちの報告は 0 件で、依存する app も最後まで実行されたため 4.5 を完了とし、`include/mock_instance.h` と `mockInstanceTest` から移行の間だけの切り替えを取り除く作業に着手しました |
| 2026-12-20 03:14 | 4.8 の A-1 の結果 | WSL で `ipcClientTest` を 16 並列 (12/19 19:00 のビルド。移行の間だけの切り替えの環境変数を付けないため、4.6 で残した経路と同じ)、各 `--gtest_repeat=4000` で実行しました。16 プロセスすべてが終了コード 0 で、計 64,000 回の実行で失敗と異常終了は 0 件でした。A-3、A-5、A-6 は `git grep` で確かめ、該当は作業の記録とガードのマクロの定義だけでした |
| 2026-12-20 04:20 | 4.8 の完了と 4.9 の着手 | Windows 側のセッションが、ルート d4e15fe1 で framework/testfw の `make` (3,110 秒) と `mockInstanceTest` の `make` と `make test` を、環境変数を付けずに実行しました (cl 19.50 x64)。9 件すべて成功し、警告と内容のある `.warn` はありませんでした。受入条件 A-1 から A-7 を満たしたため 4.8 を完了にし、残課題の整理に着手しました |
| 2026-12-20 04:22 | 4.9 の完了 | 残課題一覧を整理済みにし (BL-001 の 1 件)、対策元の cplat の行バッファーの案件の BL-001 を対応済みにしました。第 3 ゲートは、ほかの案件と一緒に最後に一覧で提示します |
| 2026-12-26 10:10 | 4.6 の CI での確認 | 切り替えを除いた後の版で、CI が両 OS とも成功している (直近は 51829058256)。4.6 を完了とし、第 3 ゲート待ちとした |
| 2026-12-26 15:31 | 成果物の承認 (第 3 ゲート) | ユーザーが対話で「成果を承認します。」と回答し、24 件をまとめて承認した。案件を完了とした |

## 反映と検証の記録

未着手。作業後の対応箇所、検証結果、未完了項目を記録します。
