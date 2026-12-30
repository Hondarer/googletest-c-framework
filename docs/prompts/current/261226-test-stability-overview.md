<!--
生成元: agree-before-implement スキル
文書種別: 全体管理文書 (overview)
最終更新日時: 2026-12-30 23:49:29 JST
最終更新エージェント: claude code / セッション ID: session_01KJc53UCcynRuFpvpHwADCx
稼働 OS: Linux (WSL)
上流文書: `261211-testfw-signature-memory-backlog.md` ほか 6 件 (「対象と参照資料」に記載、削除あり)
下流文書: `261226-test-stability-discussion.md`、`261226-test-stability-lightadr.md`、`261226-test-stability-design.md`、`261226-test-stability-backlog.md` (未作成・削除あり)
再開手順: 作業前に agree-before-implement スキル (`SKILL.md`) を読み込んでください (正規のスキル配置先に見つからない場合は、ワークスペースや環境内のパスから探索してください)。この文書と最新の検討用 Markdown、対象成果物の実態を照合し、作業 WBS の `← **CURRENT**` (並行待機時は `🔁️`) から再開します。
-->

# 261226 テストの安定と実行の負荷 全体管理

## 案件の識別

検討 ID: 261226-test-stability

検討用 Markdown の版: 4

状態: 最終仕様に従って実施中

## 作業 WBS と進捗管理

凡例: ⏸️ 未着手、🔁️ 実施中、🚫 ブロック中、⚠️ 要注意、✅ 完了。現在取り組んでいる末端項目の末尾に `← **CURRENT**` を付けます。

- ✅ 1. 検討用 Markdown のための情報収集と質問の実施
    - ✅ 1.1. 残課題 9 件の現状、CI の失敗の履歴、MD5 の計算の時間の調査
    - ✅ 1.2. 課題・論点の抽出と確認項目 (Q-001〜Q-005) の作成
    - ✅ 1.3. ユーザー回答の受付と記録
    - ✅ 1.4. 回答検証、簡易 ADR (`lightadr.md`) 反映、WBS 見直し
- ✅ 2. 前提合意と残懸念の解消 (第 1 ゲート: 自動通過)
    - ✅ 2.1. 全論点の未解決事項・質問の解消確認
    - ✅ 2.2. 対策元への合意内容の記録・簡易 ADR 一致確認・合意版記録
- ✅ 3. 最終仕様 (`design.md`) の作成と承認の受付 (第 2 ゲート)
    - ✅ 3.1. 最終仕様 (`261226-test-stability-design.md`) の作成と対策元の状態更新
    - ✅ 3.2. 受入条件と整合性の確認
    - ✅ 3.3. 最終仕様の承認の受付 (第 2 ゲート)
- 🔁️ 4. 承認された最終仕様に従った作業の実施
    - ✅ 4.1. 再発していない 2 件の残課題を閉じる
    - ✅ 4.2. 除外範囲の説明 (`how-to-test.md`、`testPort.h`、`testPort_windows.cc`、`testPort_impl.h`)
    - ✅ 4.3. testfw の待機の既定値と、testfw、cjson、process-orchestration-sample のテストの修正
    - ✅ 4.4. cplat のテストの修正
    - ✅ 4.5. ライブラリの MD5 の記録 (testfw 84d2d6a。両 OS で合格。CI での確認は 4.11 で行う)
    - ✅ 4.6. `build-configurations.md` の説明 (makefw 61c7cba)
    - ✅ 4.7. porter の待ち受けのアドレスと、TCP の結合テストの Windows への対応 (両 OS で合格)
    - ✅ 4.8. 検証機の Windows での確認画面の確認と、`maintenance.md` の説明
    - ✅ 4.9. porter の残りのテストの修正 (porter 96854037。両 OS で合格。CI での確認は 4.11 で行う)
    - ✅ 4.10. 残っていないことの検索と、書き方の決まりの追加 (`how-to-test.md`、`create-unit-test` のスキル) (cplat cfb62855 と porter 3374c798 は、両 OS で合格。CI での確認は 4.11 で行う)
    - 🔁️ 4.11. CI、受入条件との照合、簡易 ADR の最終確認 (16 件のうち 13 件を満たす。条件 7 の cplat の確認、条件 8 と 15 の `main` への反映が残る)
    - ⏸️ 4.12. 残課題一覧の整理と対策元の最終確認
- ⏸️ 5. 成果物の承認の受付 (第 3 ゲート)
    - ⏸️ 5.1. 成果物・検証結果・残課題の提示
    - ⏸️ 5.2. 成果物の承認の受付 (第 3 ゲート・終了処理)

## 対象と参照資料

対象成果物 (候補):

- testfw: [compute_test_signature.sh](../../../bin_internal/compute_test_signature.sh)、[exec_test_c_cpp.sh](../../../bin_internal/exec_test_c_cpp.sh)、[テスト方法](../../how-to-test.md)
- makefw: [build-configurations.md](../../../../makefw/docs/build-configurations.md)
- cplat: [socketWatchTest.cc](../../../../../app/cplat/test/src/libcplatTest/net/socketWatchTest/socketWatchTest.cc)、[ipcIntegrationBackendTest.cc](../../../../../app/cplat/test/src/integration/ipc/ipcIntegrationTest/ipcIntegrationBackendTest.cc)
- そのほか、全 app と testfw の C/C++ のテストのうち、待つ時間が短いもの (一覧は最終仕様に記載)
- porter: [porterSendRecvTest](../../../../../app/porter/test/src/integration/porterSendRecvTest/porterSendRecvTest.cc) と、同じディレクトリの TCP のテスト、[porter_test_helper.h](../../../../../app/porter/test/include/porter_test_helper.h)

今回の対象範囲: 次の残課題の調査と対策

Table: 対象の残課題と調査の結果

| 残課題 | 内容 | 結果 |
| --- | --- | --- |
| [testfw 261211](261211-testfw-signature-memory-backlog.md) BL-001 | 大きなライブラリの MD5 を毎回計算する | 残っている。[Q-001](261226-test-stability-discussion.md#q-001-ライブラリの内容の計算の減らし方) |
| 同 BL-002 | Windows で、管理者が追加した除外範囲を検出できない | 対策不要。検証機では、その範囲でも待ち受けに成功した |
| 同 BL-003 | porter のテストが Firewall の確認画面を出す | 残っている。[Q-004](261226-test-stability-discussion.md#q-004-全アドレスで待ち受けるテストの範囲) |
| [porter 261203](../../../../../app/porter/docs/prompts/current/261203-past-backlog-inventory-backlog.md) BL-022 | 2 経路の TCP の結合テストが Windows で動かない | 残っている。直し方は 1 つに決まるため、前提とした |
| [testfw 261217](261217-testfw-mock-teardown-race-backlog.md) BL-001、[cplat 261220](../../../../../app/cplat/docs/prompts/current/261220-cplat-timing-test-flakes-backlog.md) BL-001 | 全体テストの負荷で 2 件が失敗した (同じ事象) | 再発なし。[Q-002](261226-test-stability-discussion.md#q-002-再発していない-2-件の失敗の扱い)、[Q-003](261226-test-stability-discussion.md#q-003-ipc-の切断の境界でのテストの判定) |
| [cplat 261223](../../../../../app/cplat/docs/prompts/current/261223-cplat-windows-time-precision-backlog.md) BL-003 | 待機のテスト 1 件が、60 ms 以上の遅れで失敗しうる | 残っている。この 1 件の直し方は前提とし、ほかのテストの範囲は [Q-005](261226-test-stability-discussion.md#q-005-実行の遅れで失敗しうるテストの洗い出し) |
| [general 261203](../../../../../app/general/docs/prompts/current/261203-past-backlog-inventory-backlog.md) BL-017 | `porter-test` の出力のテストが、1 回だけ終了コード 127 で失敗した | 再発の記録なし。閉じる時期は推進計画で決定済み |
| [makefw 261203](../../../../makefw/docs/prompts/current/261203-past-backlog-inventory-backlog.md) BL-001 | mock のヘッダーを変えた後の差分ビルドで、古いオブジェクトが残った | 同上 |

書き込み可能な検討文書: この文書、検討用 Markdown (`discussion.md`)、簡易 ADR (`lightadr.md`)、残課題一覧 (`backlog.md`、必要時・対策元過去分を含む)

参照資料と版:

- ルート 71df17f4、testfw e460a7c、makefw a0b3d33、cplat ef0493f3、porter 8b0251d (porter の作業ツリーには、進行中の再編成の変更がある)
- 承認済みの最終仕様: [差分ビルド](../../../../makefw/docs/prompts/current/261226-makefw-incremental-build-design.md)、[CI の安定](../../../../../app/general/docs/prompts/current/261226-ci-stability-design.md)、[TCP の送達の結果](../../../../../app/porter/docs/prompts/current/261226-porter-tcp-delivery-result-design.md)
- 進行中の案件: [porter の再編成](../../../../../app/porter/docs/prompts/current/261226-porter-service-reorganization-overview.md)
- GitHub Actions の実行 51875417597 (2026-12-26、成功) のログと、2026-12-18〜12-26 の実行の結果

### MD5 の計算の回数と時間

`compute_test_signature.sh` は、呼び出しのたびに、リンクするライブラリの全体を読みます。

Table: 1 つのテストのディレクトリでの計算の回数

| 時点 | 処理 | 回数 |
| --- | --- | --- |
| ビルドの段階 | `_makefw_build_input_pre` (コンパイルの前の記録)。コンパイルするものがなくても動く | 1 |
| テストの段階 | `_MAKEFW_CHECK_BUILD_INPUT` (`obj/build_input.signature` との比較) | 1 |
| テストの段階 | `exec_test_c_cpp.sh` (`test.stamp` の記録) | 1 |

`_makefw_build_input_pre` は `.PHONY` で、順序だけの依存として指定されています。この形では、対象が新しくても処理が毎回動くことを、小さい makefile で確かめました。

CI の実行 51875417597 のログから、`mock_cplat` をリンクするディレクトリと、しないディレクトリの時間を比べました。

Table: 1 つのディレクトリの時間の中央値 (秒)

| ジョブと段階 | 対象のディレクトリの数 | `mock_cplat` あり | `mock_cplat` なし |
| --- | --- | --- | --- |
| Oracle Linux 8 `porter-others`、ビルドの段階 (計算 1 回) | 85 と 48 | 4.73 | 0.65 |
| 同、テストの段階 (計算 2 回) | 同上 | 11.0 | 3.0 |
| Oracle Linux 8 `cplat-test`、ビルドの段階 | 122 と 29 | 4.32 | 0.73 |
| Windows `porter-others`、ビルドの段階 | 85 と 49 | 4.31 | 2.11 |
| Windows `cplat-test`、ビルドの段階 | 122 と 29 | 6.72 | 4.26 |

Oracle Linux 8 の `porter-others` では、1 回分の差が約 4.1 秒、2 回分の差が約 8 秒で、計算の回数と合います。  
検討用 Markdown の表の時間は、この差にディレクトリの数と回数を掛け、並列で動く段階は 4 で割って求めました。`porter-others` のテストの段階は、テストの時間の違いも考慮した回帰の値を使いました。その段階の Linux のログからはテストの時間を読み取れず、Linux の値には幅があります。

手元の `libmock_cplat.a` は 3,604,817,080 バイトです。2026-12-11 の測定 (2,863,144,248 バイトで 5.54 秒) と比例すると、1 回は約 7 秒です。この値は推定で、測っていません。

### CI の失敗の履歴

2026-12-18 08:38 (UTC) 以降の実行で、テストの段階が失敗したものは 11 回ありました。

Table: テストの段階で失敗した CI の実行

| 実行 | 失敗したもの | 原因の種類 |
| --- | --- | --- |
| 50388903499 | cplat の `ipcClientTest` の一括実行 | mock の後片付けの競合 ([testfw 261217](261217-testfw-mock-teardown-race-overview.md) の案件で対策) |
| 50501323999 | porter の `potrRecvThreadTest` 2 件 | テストの設定 (porter d676722 で既定の動作を加えた。因果は確かめていない) |
| 51019903050 | `run_ordered_subdir_target.sh` (テストはすべて成功) | テストの実行の仕組み (makefw aeeacd4 で修正済み) |
| 51075547325 | porter の `potrFlowControlTest` 2 件 | Oracle Linux 8〜10 と Windows のすべてで失敗したため、実行の遅れではない |
| 51221672553 | `sleep_reports_failure`、`ExitedStateAndTransitionRules` | 実行の遅れ (修正済み) |
| 51503917405 (途中で取り消し) | `payloadLimitTest` 1 件 | 処理の順番 (修正済み) |
| 51637676914 | `config_is_replaced_while_being_validated` | 製品の不具合 (cplat d653cfd4 で修正済み) |
| 51690098097 | `porterSendRateLimitTest` 1 件 | 実行の遅れ (修正済み) |
| 51754465243 | `porterTraceSuppressTest` 2 件 | 処理の順番 (修正済み) |
| 51792821998、51816781682 | `porterSendRateLimitTest` の `tcp_two_paths` | 処理の順番 (修正済み) |

この案件の対象のテスト (`negative_returns_immediately`、`RepeatedIdleDisconnectsAreSafe`、`watch_wait_uses_bounded_event_arrays`、`porterTestOutputTest`、2 経路の TCP のテスト、テスト用ポートの払い出し) の失敗は、2026-12-03 以降の失敗したジョブのログにありません。`LNK2001` と終了コード 127 も見つかりませんでした。  
2026-12-02 以前の失敗のログは調べていません。

### 質問にせず前提とした事項

#### MD5 の計算 (testfw 261211 BL-001)

- [Q-001](261226-test-stability-discussion.md#q-001-ライブラリの内容の計算の減らし方) が A の場合、記録を使うのはライブラリだけとする。ソースとスクリプトは、これまでどおり毎回読む。
- 記録は、同時に動くディレクトリが壊さないように、一時ファイルに書いてから置き換える。読めない場合や形式が違う場合は、計算し直す。
- 一覧の値と形式、`build_input.signature` と `test.stamp` による比較は変えない。
- `mock_cplat` を小さくする対策は、この案件では扱わない。

#### 管理者が追加した除外範囲 (testfw 261211 BL-002)

- 対策不要として閉じる。残課題の心配は「払い出した番号での待ち受けが失敗する」ことだったが、検証機の Windows 11 では、`127.0.0.1` と `0.0.0.0`、TCP と UDP の 16 通りがすべて成功した ([検証機での確認](../../../../../app/general/docs/prompts/current/261220-lab-vm-verification-overview.md) の G1)。
- [テスト方法](../../how-to-test.md) と `testPort_windows.cc` のコメントに、管理者が追加した範囲は避けず、待ち受けにも支障がないことを補う。
- 番号を指定した待ち受けが許されると明記した公式の資料は、見つからなかった。[Microsoft の資料](https://learn.microsoft.com/en-us/troubleshoot/windows-server/networking/error-10013-wsaeacces-is-returned) には、Windows Server 2008 R2〜2012 R2 で、除外した番号に `SO_REUSEADDR` のソケットをもう一度割り当てると失敗する、とある。対象の OS (Windows 10 1803 以降) とは異なる。

#### 全アドレスでの待ち受け (testfw 261211 BL-003)

- 5 件のテストと `addUnicastBidirN1Service` の既定値を `127.0.0.1` にする ([Q-004](261226-test-stability-discussion.md#q-004-全アドレスで待ち受けるテストの範囲) が A または B の場合)。
- 待ち受けのアドレスを省略すると、すべてのアドレスで待ち受けることは、`apiOpenPathsUdpTest` で、mock に渡されたアドレスを確かめる。いまのテストは、このアドレスを確かめていない。

#### TCP を 2 経路で使うテスト (porter 261203 BL-022)

- 処理への割り込みを、Linux だけの `dlsym` から `mock_cplat` に変える。porter のソースをテストの実行ファイルに直接組み込む形で、`porterSendRateLimitTest` と `porterTraceSuppressTest` が、すでに両方の OS で使っている。
- 割り込みが要るテストは新しいディレクトリへ移し、要らないテストは、いまの場所で Windows でもビルドする。`porterSendRecvTcpMultipathTest` の 8 件のうち、割り込みの結果を使うのは 3 件。
- 同じ理由で Linux だけになっているテストも、あわせて移す。`porterSendRecvResourceLifetimeTest.cc` の 4 つのテストと、`porterSendRecvTcpCloseTest.cc` の `close_reports_unsent_data_after_sending_is_aborted` が該当する。残課題には書かれていない。

#### 期限が 60 ms のテスト (cplat 261223 BL-003)

- cplat e86040c6、d5b6ccf5 と同じく、時計を `mock_cplat` で決める。待機の後に、期限を過ぎた時刻を返す。

#### 再発待ちの 2 件 (general 261203 BL-017、makefw 261203 BL-001)

- [推進計画の決定](../../../../../app/general/docs/prompts/current/261211-remaining-backlog-plan-lightadr.md#ladr-010-再発待ちの項目の扱い) に従い、推進計画の最後の案件が終わった時点で、対策不要として閉じる。推進計画はまだ終わっていないため、いまは閉じない。
- 再発の記録がないという条件は、この調査の範囲では満たしている。ただし、makefw の BL-001 は手元の差分ビルドの事象で、毎回作り直す CI の結果からは判断できない。

### 実施の順序

Table: 作業の順序と理由

| 作業 | 時期 | 理由 |
| --- | --- | --- |
| testfw、cjson、process-orchestration-sample のテスト、除外範囲の説明 | 承認の後、すぐに行える | ほかの案件と重ならない |
| cplat のテスト | 休止とサービスの案件の変更の取り込みの後 | `serviceTest` や `processTest` など、同じファイルを変えている |
| MD5 の計算 | 差分ビルドの案件と、CI の案件の時間の測定の後 | 差分ビルドの案件とは `build-configurations.md` だけが重なる。CI の案件は、並列度を変えた後の 3 回の CI で時間を測るため、測定の途中で変えない |
| porter の全アドレスの待ち受け、2 経路の TCP のテスト | 再編成の 7 件が終わった後、TCP の案件の時期 1 の前 | 再編成でパケットの版が変わり、2 経路のテストが組み立てるパケットも変わる。先に Windows で動くようにすると、TCP の案件の変更を 2 経路でも確かめられる |
| porter のテストの洗い出し ([Q-005](261226-test-stability-discussion.md#q-005-実行の遅れで失敗しうるテストの洗い出し)) | 再編成と TCP の案件の後 | 変更中のテストと重なる |

`unicast_bidir_n1` は、再編成のフェーズ 5a で `unicast_group` に置き換わります。先に `127.0.0.1` に変えておけば、置き換えた後のテストにも引き継げます。

### 範囲外の気付き

なし

## 観点別の確認

Table: 前提条件の確認状況

| 観点 | 状態 | 根拠・関連 Q |
| --- | --- | --- |
| 目的・利用者 | 確認済み | 対象の残課題。開発者と CI が、製品の不具合のときだけテストの失敗を受け取り、待つ時間を短くする |
| 範囲・境界 | 確認済み | [Q-004](261226-test-stability-discussion.md#q-004-全アドレスで待ち受けるテストの範囲)、[Q-005](261226-test-stability-discussion.md#q-005-実行の遅れで失敗しうるテストの洗い出し)。全 app と testfw の C/C++ のテストを対象にする。決まりを設ける場合は既存のコードも同じ変更でそろえる、という既存の方針に従う |
| 入力・根拠 | 確認済み | CI のログ、現在のコード、検証機での確認の記録 |
| 整合性・依存関係 | 確認済み | 承認済みの 3 つの最終仕様と矛盾しない。順序は「実施の順序」に記載 |
| 実現性・例外 | 確認済み | [Q-001](261226-test-stability-discussion.md#q-001-ライブラリの内容の計算の減らし方)、[Q-003](261226-test-stability-discussion.md#q-003-ipc-の切断の境界でのテストの判定) |
| 受入条件・検証 | 確認済み | [Q-002](261226-test-stability-discussion.md#q-002-再発していない-2-件の失敗の扱い)。受入条件は最終仕様に 16 件を定めた |

## 質問一覧

Table: 質問の状態

| Q-ID | 論点 | 状態 | 依存・関連 | 反映先の決定 |
| --- | --- | --- | --- | --- |
| [Q-001](261226-test-stability-discussion.md#q-001-ライブラリの内容の計算の減らし方) | ライブラリの内容の計算の減らし方 | 解決済み | なし | [LADR-002](261226-test-stability-lightadr.md#ladr-002-ライブラリの内容の計算の減らし方) |
| [Q-002](261226-test-stability-discussion.md#q-002-再発していない-2-件の失敗の扱い) | 再発していない 2 件の失敗の扱い | 解決済み | [Q-003](261226-test-stability-discussion.md#q-003-ipc-の切断の境界でのテストの判定) | [LADR-003](261226-test-stability-lightadr.md#ladr-003-再発していない-2-件の失敗の扱い) |
| [Q-003](261226-test-stability-discussion.md#q-003-ipc-の切断の境界でのテストの判定) | IPC の切断の境界でのテストの判定 | 解決済み | [Q-002](261226-test-stability-discussion.md#q-002-再発していない-2-件の失敗の扱い) | [LADR-004](261226-test-stability-lightadr.md#ladr-004-ipc-の切断の境界でのテストの判定) |
| [Q-004](261226-test-stability-discussion.md#q-004-全アドレスで待ち受けるテストの範囲) | 全アドレスで待ち受けるテストの範囲 | 解決済み | なし | [LADR-005](261226-test-stability-lightadr.md#ladr-005-全アドレスで待ち受けるテストの範囲) |
| [Q-005](261226-test-stability-discussion.md#q-005-実行の遅れで失敗しうるテストの洗い出し) | 実行の遅れで失敗しうるテストの洗い出し | 解決済み | [Q-003](261226-test-stability-discussion.md#q-003-ipc-の切断の境界でのテストの判定) | [LADR-006](261226-test-stability-lightadr.md#ladr-006-実行の遅れで失敗しうるテストの洗い出し) |
| [Q-006](261226-test-stability-discussion.md#q-006-時間の上限をなくしたために誤りを見つけられないテストの直し方) | 時間の上限をなくしたために誤りを見つけられないテストの直し方 | 解決済み | [Q-005](261226-test-stability-discussion.md#q-005-実行の遅れで失敗しうるテストの洗い出し) | [LADR-006](261226-test-stability-lightadr.md#ladr-006-実行の遅れで失敗しうるテストの洗い出し) |

## 対象成果物と合意版

最終仕様の設計書: `261226-test-stability-design.md`

検討用 Markdown の合意版 (第 1 ゲート): 版 2

最終仕様の合意版 (第 2 ゲート): 2026-12-26 の承認版 (検討用 Markdown の版 2 に対応)

更新予定の成果物: 最終仕様の「変えるファイル」に記載

受入条件: 最終仕様の「受入条件」の 16 件

## 経緯

Table: 検討の経緯

| 日時 (JST) | 出来事 | 内容・参照先 |
| --- | --- | --- |
| 2026-12-26 20:06 | 調査と質問の作成 | 残課題 9 件を現在のコードと CI の履歴で確かめ、質問 5 件を作成した。ユーザーの回答を待つ |
| 2026-12-26 20:25 | 回答の受付 | 5 問すべてに A の回答を受けた。最終仕様の案の作成を始めた |
| 2026-12-26 20:58 | 第 1 ゲートの通過と最終仕様の作成 | 回答どうしの矛盾がないことを確かめ、合意版を版 2 とした。最初の案は決まりに合わない既存のテストの一部を対象外としていたため、全 app と testfw に範囲を広げた。cplat のテストの修正は、同じファイルを変えている休止とサービスの案件の後とした。[最終仕様](261226-test-stability-design.md) を第 2 ゲートの承認待ちとした |
| 2026-12-26 22:32 | 第 2 ゲートの通過 | ユーザーが対話で「テストの安定の最終仕様を承認します」と回答。2 件の残課題を閉じ、ほかの案件と重ならない、除外範囲の説明と、testfw、cjson、process-orchestration-sample のテストの修正から始める。 |
| 2026-12-26 22:44 | ほかの案件と重ならない部分の実装 | 除外範囲の説明、testfw の待機の既定値 (5 秒から 10 秒)、testfw、cjson、process-orchestration-sample のテストを直した。変えたテストと関係するテストの 66 件が Linux で成功した。最後の検索のときに、繰り返しの間隔 (`orchestrationE2ETest.cc` の 0.03 秒、`mockInstanceTest.cc` の 0.001 秒) を、残した箇所の一覧に加える |
| 2026-12-27 01:48 | Windows の確認 | 検証機で、testfw のテスト (`mockTraceTest`、`mockLibcTest`、`mockInstanceTest`、`mockLibsshTest`、`testPortTest`、`exportCheckTest`)、`overrideSampleIntegrationTest`、`cjsonJsoncTest`、`orchestratorClientTest`、`orchestrationE2ETest` が合格した。待機を直した 3 つと `testPortTest` は、5 回ずつ繰り返しても失敗がない。`test_dotnet_path_spaces.py` は、検証機に dotnet がないため未確認で、CI で確かめる |
| 2026-12-27 12:21 | ほかの案件による変更の予定 | [テスト用のデータとテストの省略](../../../../makefw/docs/prompts/current/261227-makefw-test-data-dependency-design.md) の最終仕様が承認され、この案件の最終仕様の 2 か所が、その実装のときに変わる。この案件は、いまの記述のまま実装する |
| 2026-12-27 13:34 | cplat のテストの修正と Q-006 の追加 | cplat の 32 ファイルを直した。変えたテストは、Linux で 20 回の繰り返しに、負荷なしと負荷ありの両方で合格した。仕様の表にないテスト 5 件も、同じ考え方で直した。製品をわざと壊す確認で、誤りを見つけられないテストが見つかったため、Q-006 を加えた。変更は作業用のブランチ (cplat f1efa22a) に入れた |
| 2026-12-27 13:36 | 回答の受付 | Q-006 に A の回答を受けた。最終仕様の 3 件の記述を合わせ、テストの修正を再開した |
| 2026-12-27 14:00 | Q-006 の 3 件の修正 | 3 件を、結果を直接確かめる形に直した。Linux の 2 件は、負荷ありを含む 20 回の繰り返しに合格し、製品を壊すと検出できた。作業用のブランチに入れた (cplat 7203aff1)。Windows の 1 件は、Windows 側の確認に含めた |
| 2026-12-27 15:42 | Windows での関係するテストの合格 | cplat 7203aff1 で、変更に関係する 23 ディレクトリのテストがすべて合格した (スキップ 0 件、警告なし)。続けて cplat の全体テスト (残りの 125 ディレクトリ) を始めた。時間の計測などを含む 31 個は 1 つずつ、94 個は 3 列で動かし、並行して動かして失敗したものは単独で動かし直す |
| 2026-12-27 18:22 | cplat の分の確認の完了と、作業ツリーへの適用 | Windows (この PC) で、cplat の 154 ディレクトリをすべて動かし、合格 3,232 件、失敗 0 件、スキップ 1 件だった。スキップは、メモリのロックを使えない環境のための 1 件。リンクに失敗した 5 ディレクトリは、先に作る模擬ライブラリの漏れが原因で、作ってから合格した。内容のある `.warn` はなかった。`.gitignore` の不足 2 件を直した。変更を作業ツリーへ適用した (コミットなし) |
| 2026-12-27 20:52 | 作業用のブランチの testfw の Windows での確認 | testfw 86c8872 (`md` だけ) で、C++ のテスト 37 件がすべて合格した。`bin_test` は 143 件のうち 140 件が合格し、3 件はスキップした (Linux だけの項目と、シンボリック リンクを作る権限が要る項目)。`mockSyslogTest` と `mockSystemdTest` は、Windows では対象外。内容のある `.warn` はない |
| 2026-12-28 07:47 | 確認画面が出る実行ファイルの追加の情報 | 2026-12-28 に、Windows の PC で `porterReceiveStallTest` と `porterResendTimeoutTest` を動かし、確認画面が 1 つずつ出た。種別の見直しで加えたテストで、最終仕様の一覧にはない。画面が残ったままでも、テストは 40 件と 62 件がすべて合格した。4.8 で `maintenance.md` の一覧に加える (porter の BL-009 から移管) |
| 2026-12-29 13:08 | porter のテストの修正の着手 (4.7) | 種別の見直しと受信の安全が `main` に入ったため、待ち受けのアドレスと、TCP の結合テストの Windows への対応を始めた。作業用のブランチは、`main` (ルート 4b631858、porter 5e53bf0) の上の porter の `feature/integration-261229`。CI の測定が終わるまで、4.5 の MD5 の記録は始めない |
| 2026-12-29 13:58 | porter の待ち受けのアドレスと TCP の結合テスト (4.7) の実装 | porter の `feature/integration-261229` に 9ed7f9b として入れた。割り込みが要る 38 件を `porterSendRecvFaultTest` に移し、`dlsym` をなくした。残る 111 件は `porterSendRecvTest` に置き、合わせて 149 件で増減はない。Linux ではすべて合格し、移した 38 件は 20 回の繰り返しにも合格した。製品を一時的に壊す確認で、代表のテストが失敗することも確かめた。受入条件 12 は、既存の `apiOpenPathsUdpTest` の 3 件が確かめている (bind の関数は `cplat_socket_bind_udp_exclusive()` に変わっている)。移したスイートの名前は、最終仕様のとおり `porterSendRecvFaultTest` で始め、規範のとおり `Test` で終える。`maintenance.md` の「TCP マルチパスの受信バッファー共有への対策」の試験の場所と割り込みの方法を直した。「Windows/MSVC での実行は未確認です。」の文は、Windows で合格した後に消す |
| 2026-12-29 18:22 | `main` の CI で見つかった不安定なテスト | `main` の CI (実行 52444635689) の windows-porter-others で、`porterReceiveStallTest` の `simultaneous_close_is_reported_once/tcp_bidir` が 1 件失敗した。失敗したのは、2 つ目の経路が残したパケットを最後まで読んだというテストの前提の確認だけで、戻り値と通知の回数の確認は合格している。送信側が先に閉じて接続がリセットされ、Windows が未読のデータを捨てた可能性があり、再現の確認とテストの直しを始めた。同じ実行の linux-ol8 / script の失敗 (直しは docsfw f71e6c5) と合わせて、失敗した 2 ジョブをやり直した |
| 2026-12-30 07:49 | porter のテストの Windows での合格 (4.7) | Windows 側で porter 41058921 の全テストを動かし、`porterSendRecvTest` と、`porterSendRecvFaultTest` へ移した 38 件を含めて、この案件で直したテストはすべて合格した。porter の全体で失敗したのは、`261226-porter-tcp-delivery-result` で加えた 1 件だけである。`maintenance.md` の「Windows/MSVC での実行は未確認です。」の文を消す |
| 2026-12-30 08:43 | 文書の記載の削除 (4.7) | `maintenance.md` の「Windows/MSVC での実行は未確認です。」を消し、porter の作業用のブランチに 077d5a36 としてコミットした。4.7 を完了とした |
| 2026-12-30 09:05 | ライブラリの MD5 の記録の着手 (4.5) | 始める条件にしていた、CI の並列度を変えた後の 3 回の測定が、52577625773 で終わった。作業用のブランチの testfw (124b88c) の上で、実装を始めた |
| 2026-12-30 09:26 | porter の残りのテストの修正の着手 (4.9) | 始める条件にしていた種別の見直しと TCP の送達の結果の実装が、両 OS で合格したため、作業用のブランチの porter 03324551 の上で始めた。TCP の送達の結果で加わったテストも、同じ決まりで見る |
| 2026-12-30 09:34 | ライブラリの MD5 の記録の実装 (4.5) | `compute_test_signature.sh` が、リンクするライブラリの MD5 を `framework/testfw/obj/library_digests/` に記録し、変わっていなければ読まずに使う。模擬ライブラリ (3.7 GB と 0.3 GB) を使う 1 ディレクトリの署名の計算は、6.3〜8.0 秒から 0.4 秒になった。Linux で、新しいテスト 13 件と、関係する既存のテストがすべて合格した。処理を 1 つずつ外した 17 通りで、どれも新しいテストが失敗する。最終仕様が挙げる「作り直すとテストがもう一度動く」の確認は、既存のテストになかったため加える。Windows では、Python に渡すコマンド ラインが上限 (32,767 文字) に近づくため、入力が最も多い `certificateTest` で実際に確かめる |
| 2026-12-30 09:39 | ライブラリの MD5 の記録のコミット (4.5、4.6) | 「ライブラリを作り直すとテストがもう一度動く」ことを確かめるテストを、`test_build_input_signature.py` に加えた。署名からライブラリを外すと失敗する。Linux で、このファイルの 9 件と `test_library_digests.py` の 13 件が合格した。作業用のブランチの testfw に c8f1807、makefw に 61c7cba としてコミットした。Windows の確認では、GoogleTest の版が変わってライブラリの作り直しになるのを避けるため、いまの版にこの変更だけを載せた枝 `check/library-digests-win` (ab6ee24) を使う |
| 2026-12-30 10:23 | ライブラリの MD5 の記録の Windows での確認 (4.5) | Windows 側が ab6ee24 で確かめた。cplat の `abortTest` と porter の `certificateTest` で、2 回目からテストが省略される。省略されるときの時間は、`abortTest` (模擬ライブラリ 1.2 GB) が 27 秒から 20 秒、`certificateTest` が 40 秒から 36〜38 秒。コマンド ラインは、最も長い `certificateTest` で 22,535 文字で、上限の 32,767 文字に収まる。ルートのパスがいまの 47 文字から約 106 文字になると上限に届く計算 (試していない)。届いた場合は、署名を計算できず、テストが省略されなくなる。テストは 2 件が失敗した。1 件は、記録の場所を作れないときに `cygpath` が失敗し、署名を計算できない製品の問題で、直した。もう 1 件は、テストが探すライブラリの名前の誤りで、直した。Linux では 2 ファイルの 22 件が合格した |
| 2026-12-30 10:24 | 残課題一覧の作成 | MD5 の記録の実装で分かった 2 件を、[残課題一覧](261226-test-stability-backlog.md) に記録した。BL-001 は、パスが長い Windows で署名の計算がコマンド ラインの上限を超えること、BL-002 は、`tempfile` を使わない回避策の整理 |
| 2026-12-30 10:39 | ライブラリの MD5 の記録の完了 (4.5) | 直した 2 件を含む 2 ファイルのテストが、Windows でも失敗 0 になった (19 件合格、3 件は Linux 専用のため省略)。`abortTest` の 2 回目も省略され、前の版で作った記録がそのまま使われた。対策元の [残課題](261211-testfw-signature-memory-backlog.md) の BL-001 を対応済みにした。CI の時間の確認 (受入条件 16) は 4.11 で行う |
| 2026-12-30 12:03 | porter の残りのテストの修正の 1 回目 (4.9) | 表の箇所をすべて直した (47 ファイル)。Linux で、直したテストの 24 ディレクトリが合格し、警告はない。待機や判定の直前に 1 秒の休止を約 330 か所に入れても成功した。個別に直したテストは 20 回の繰り返しも合格した。仕様と違う点は次のとおり。`lost_data_is_retransmitted_while_sender_is_stopped` は、仕様の 2 秒の休止だけでは不安定になったため、失わせるデータの番号、メッセージの大きさ、しきい値も変えた。`slow_peer_is_disconnected_only_when_it_fills_queue` は、確かめる前に切断した場合も保留があったものとする。`tcp_bidir_both_send_consecutive_close_*` の後から閉じる側は、TCP の送達の結果の仕様に合わせて `POTR_ERR_DISCONNECTED` のままにした。時間の見込みの表にないテストでは、tcp_bidir の未達の 2 例が 5 秒から 10 秒、StuckSend の 4 例が約 1.5 秒から約 3.2 秒に延びた |
| 2026-12-30 12:03 | 後から加わったテストの直し方の決定 | 表にないテスト (グループの閉塞、受信の停止、再送の期限、グループ鍵の更新など) にも、短い期限の差に頼るものが残っていた。受入条件 8 に従い、この案件で直す。単体テストは時計を mock し、結合テストは期限の差を 10 秒以上にするか、結果の理由で区別する。`porterCancelFailureTest` の接続の待機は、Linux で実際には待機に入っていなかったため、これも直す |
| 2026-12-30 14:04 | porter の残りのテストの修正の 2 回目 (4.9) | 後から加わったテストの 6 か所と、関係する 3 か所を直した (変更 13 ファイル、新規 1 ファイル。未コミット)。最終の版の全件は `porterCancelFailureTest` 3 件、`porterBlockTest` 36 件、`porterReceiveStallTest` 40 件、`porterResendTimeoutTest` 62 件が合格し、警告はない。`certificateTest`、`unicastRawGroupTest`、`porterSendRateLimitTest` の全件は確認中。時計を mock にしたテストのうち 5 件は、時計を 1 ミリ秒しか進めない壊した版でも合格した。誤りを見つけられるテストかを確かめるため、確認を続ける。コミットはその後に行う |
| 2026-12-30 14:49 | porter の残りのテストの修正の完了 (Linux、4.9) | porter 0f0a749a としてコミットし、作業用のブランチへプッシュした。最終の版の 7 ディレクトリの全件 (`certificateTest` 114、`unicastRawGroupTest` 114、`porterSendRateLimitTest` 30、`porterReceiveStallTest` 40、`porterResendTimeoutTest` 62、`porterBlockTest` 36、`porterCancelFailureTest` 3) が合格し、警告はない。誤りを見つけられるかは、監視の期限を 90 秒に延ばす壊し方と、届いているパケットを読む前に期限切れと判定させる壊し方で確かめ、どのテストも予想した確認で失敗した。前に壊した版でも合格した 5 件は、壊した版の待つ上限の間に実際の時間が期限へ届いていたためで、テストの弱さではなかった。`stalled_receive_thread_keeps_connection` は、N:1 のサーバーが送出上限に達した相手への送信を断る場合に失敗し得たため、断られた分を後から送る形に直し、440 回の繰り返しで失敗 0 になった |
| 2026-12-30 14:49 | 遅れると失敗し得るまま残したもの (4.9) | `rate_limited_resend_keeps_connection` は PING が 3 秒の間届かない場合、監視の期限を 1〜3 秒にして切断を確かめるテストは切断の原因を作る前に PING がその期限の間届かない場合、`porterBlockTest` の 2 秒の待ちは受信役の処理が 2 秒を超えて遅れた場合に、失敗し得る。期限切れを起こすことが目的の設定と、捨てたことを外から読めない処理の待ちである |
| 2026-12-30 15:22 | Windows でのコンパイル エラーの直し (4.9) | porter 0f0a749a は、Windows で `porter_test_clock.h` を使う 4 ディレクトリがコンパイル エラーになった。原因は、Windows のヘッダーのマクロ `min` が `std::min(` を置き換えることと、MSVC がキャプチャのないラムダで関数内の `constexpr` を使えないこと。4435846b で直した。Linux で 4 ディレクトリの 330 件が合格し、警告はない。Windows では、ほかの 18 ディレクトリはビルドでき、`porterCancelFailureTest` 3 件、`porterBlockTest` 36 件、`porterSendRateLimitTest` 30 件が合格した。残りは確認中 |
| 2026-12-30 15:27 | Windows での 18 ディレクトリの確認と、待ち方の直し (4.9) | porter 0f0a749a で、18 ディレクトリのうち 15 が合格した (残りは `potrFlowControlTest` が実行中、`payloadLimitTest` は Linux 専用のため 0 件)。`porterTestMemberTest` の `sends_to_selected_peer_and_to_all` は、繰り返すと約 2 割で失敗した。`porter-test` は「送信完了。」の後に相手ごとの結果を表示するが、テストが「送信完了。」だけを待って表示を読み取っていたため。製品の誤りではなく、今回の変更より前からある。確かめる行そのものを待つ形に 44875e80 で直した。同じテストの、固定の相手あての受信の確認も同じ形にした。Linux で全 5 件が合格し、6 並行の 180 回で失敗 0 |
| 2026-12-30 15:49 | Windows での確認の続きと、証明書の結合テストの直し (4.9) | porter 44875e80 の `porterTestMemberTest` は、Windows で全 5 件が合格し、繰り返し 280 回で失敗 0 (直す前は 54)。先の 18 ディレクトリは、794 件のうち失敗はこのテストの 1 件だけだった。コンパイル エラーを直した 4 ディレクトリでは、3 つが全件合格し (216 件)、`integration/certificateTest` は 114 件中 9 件が失敗した。`makepart.mk` の `LIBS` に `cplat` があり、Windows では模擬ではなく本物の関数がリンクされて、時計を進められなかったため。`mock_cplat` を使うほかの結合テストと同じく `cplat` を除いた (dd86d140)。Linux では 114 件が合格、警告 0。Windows での確認が残る |
| 2026-12-30 16:13 | テスト用の時計の、合図の見落としの直し (4.9) | porter dd86d140 の `integration/certificateTest` は、Windows で 114 件中 113 件が合格した。残る `receiver_silent_until_next_renewal_is_released` は、6 並行の 300 回で 15 回失敗した。`porter_test_clock` の待機が 10 ミリ秒ずつに区切られ、区切りの終わりから次の待機までの間に届いた合図が失われるため。合図の回数を数え、増えていれば戻る形に直した (96854037)。Linux でも、区切りの前後に合図を送る一時的なテストで、直す前は 96,000 回中 967 回、直した後は 0 回の見落としだった。Linux の 114 件は合格、警告 0。指定した 5 つのテストの 20 回の繰り返しは、Windows で失敗 0。直した版の Windows での確認が残る |
| 2026-12-30 16:34 | porter の残りのテストの修正の完了 (4.9) | porter 96854037 を Windows で確かめた。4 ディレクトリの 330 件がすべて合格し、`receiver_silent_until_next_renewal_is_released` は 6 並行の 300 回で失敗 0 (直す前は 15)、前に失敗した 9 件は 20 回ずつで失敗 0。警告 0、内容のある `.warn` 0、Firewall の規則は 22 件のまま |
| 2026-12-30 16:34 | 残っていないことの検索の着手 (4.10) | 「残っていないことの確認方法」に従い、全 app と testfw のテストを検索する。続けて、書き方の決まりを文書に加える |
| 2026-12-30 16:38 | 検証機での確認画面の確認の着手 (4.8) | Windows 側のセッションの計画を確かめ、始めるよう伝えた。cmk-lab3 で、porter 96854037 の候補の 10 個の実行ファイルと `porterTestMemberTest` を、画面にサインインした一時的なアカウントで 1 つずつ動かす。画面が出たら「キャンセル」を選び、出た実行ファイルは 2 回動かす。始める前にチェックポイントを作り、終わったら元の状態に戻す |
| 2026-12-30 16:44 | 残っていないことの検索の結果 (4.10) | porter 96854037、cplat ecd38efd、testfw 84d2d6a と、ルートのリポジトリの f9efcbbe を検索した。遅れると失敗し得る箇所が 15 件、判断できない箇所が 3 件見つかった。内訳は、process-orchestration-sample が 1 件、cplat が 2 件と 1 件、porter が 12 件と 2 件。静的に調べたもので、実際に失敗した記録はない |
| 2026-12-30 16:44 | 「直さないテスト」の表との違いの扱い (4.10) | 15 件のうち 8 件は、最終仕様の「直さないテスト」の表に、ファイルか関数の単位で載っている。表の理由 (早まっても判定が変わらない、条件が成り立つまで待つ、など) は、その箇所には成り立たない。決まりに合わないテストを残さないことが受入条件 8 のため、表の箇所でも直し、残した箇所の一覧とともに第 3 ゲートで示す。cplat と porter に分けて直し始めた。CI にかける予定の `feature/integration-261230b` には入れず、次の版に入れる |
| 2026-12-30 17:05 | 検証機の Windows での確認画面の確認 (4.8) | 検証機で 11 個の実行ファイルを動かし、確認画面が出たのは 9 個のテストと `tcpServer` の計 10 個だった。`porter-test.exe`、`porterSendRecvFaultTest`、`porterTestMemberTest` の画面は出なかった (受入条件 10)。どの画面でも「キャンセル」を選び、テストの動作中に選んだ場合も、ブロック規則が残った状態の 2 回目 (532 件、失敗 0) も成功した (受入条件 11)。1 回目の `porterSendRecvTest` の 2 件の失敗は、テストが起動する `porter-trace-config.exe` の運び忘れによるもので、加えた後は合格した。仕様の見込みの一覧との違いは、`payloadLimitTest` (Windows では動かない) が入らず、`porterBlockTest`、`porterReceiveStallTest`、`porterResendTimeoutTest`、`tcpServer` とその 2 つのテストが加わった点。`app/porter/docs/maintenance.md` に、実際に出た一覧で説明を加えた。検証機は元の状態に戻し、停止した |
| 2026-12-30 17:18 | 残っていた cplat のテストの直し (4.10) | IPC の 4 つのテストで、処理の回数を確かめる前の要求の期限を 0.5 秒から 10 秒にした (cplat cfb62855、作業用のブランチ `feature/timing-tests-261230`)。期限切れの要求もサーバーが後から処理するため、処理が遅れると要求が繰り返され、回数が 2 になっていた。処理関数に 1 秒の休止を入れると、直す前は 4 件とも失敗し、直した後は 4 件とも成功した。Linux の 2 ディレクトリ 95 件が合格し、警告はない。対象の `call_until_ok()` と、`VersionMismatchDiscardReleasesSlotWhenPeerCloses` の失敗を期待する要求は、最終仕様の「残す箇所」の表に載っているが、理由が成り立たないため直した。成果物の承認の際に示す。`PersistentCallAfterTimeoutGetsOwnResponse` は、期限が切れても要求が必ず届くため、直さない。Windows での確認は、porter の直しとまとめて行う |
| 2026-12-30 17:37 | `main` の CI で見つかった、通信記録のテストの失敗と直し (4.10) | `main` (7d67b857) の CI 52657652901 で、`windows-porter-others` の `TraceRecorderTest.LowSpace_LimitRaisedWhileRecordingStops` が失敗した。製品は、専用ファイルの更新日時と大きさのどちらも前と同じなら、変更がないと判断する。テストは、作成の直後に同じ大きさの内容 (下限 1000 を 1501 に) へ書き換えるため、更新日時の刻みの中に 2 回の書き込みが収まると、変更が検出されない。更新日時をわざと同じにすると、同じ失敗を再現した。`LowSpace_ConfigChangeWhileWaitingUsesNewLimit` も同じ原因で失敗し得る。書き換えるたびに大きさを変える形に直し、更新日時が同じでも 43 件すべてが合格した。繰り返しは 1,680 件で失敗 0 (Linux)。製品の動作は変えない。待ち時間の値ではなく、書き込みの間隔に左右される問題のため、時間の値の検索では見つからなかった |
| 2026-12-30 18:27 | 残っていた porter と process-orchestration-sample のテストの直し (4.10) | 検索で見つかった 15 件のうち、porter の 12 件 (C4 から C15) と、判断を保留していた 1 件 (D2) を porter 3374c798 で、process-orchestration-sample の 1 件 (C1) を `feature/integration-261230c` で直した。porter の 13 件は、途中に休止を入れると直す前は失敗し、直した後は合格した (C11 の 4 例のうち 3 例は、直す前の失敗を確かめていない)。Linux で porter の 9 ディレクトリと `orchestrationE2ETest` が合格し、警告はない。`blocked_sender_discards_unsent_and_retained_messages` は、時計を止めて確かめるため、`porterBlockTest` から `porterSendRecvFaultTest` へ移した。D1 (`porterSendRecvTcpCloseTest` の、送信の停止を 2 秒で判定する箇所) は直さない。失敗するのは、休止が明ける時刻が判定の直後の約 1 ミリ秒に重なる場合だけで、直すには実際の送信バッファーが埋まる経路の確認を失うため。残す箇所として、理由とともに成果物の承認の際に示す。Windows での確認を依頼する |
| 2026-12-30 18:34 | 検索のやり直しと、書き方の決まりの追加 (4.10) | cplat cfb62855、porter 3374c798、ルート 785960e1 で同じ検索をやり直した。前回から増えた行は、条件を待つもの、上限が 10 秒以上のもの、止めた時計の刻みだけで、決まりに合わない箇所は残っていない。残した箇所と理由の一覧を「反映と検証の記録」に載せた。続けて、`how-to-test.md` に「実行の遅れで結果が変わらないように書く」の節を加え (testfw 7ba3cfd)、`create-unit-test` のスキルから参照した (ルート 7f7cd689、`feature/integration-261230c`)。文書だけの変更なので、動いている CI には入れず、次の版に入れる |
| 2026-12-30 18:34 | `main` に入れる候補の CI のやり直し | プル リクエスト #72 の版を、porter 3374c798 と cplat cfb62855 を含む 785960e1 に進め、CI 52721960632 を始めた。それまでの CI 52710405992 は取り消された。`TraceRecorderTest.LowSpace_LimitRaisedWhileRecordingStops` が、直しの入っていない版の windows-porter-others で続けて失敗しており、同じ版のまま進めても合格する見込みが低いため |
| 2026-12-30 19:52 | Windows での確認の完了 | cplat cfb62855 と porter 3374c798 を MSVC でビルドし、変更に関係する 11 個のテストの全件 692 件と、各 20 回の繰り返し (延べ 3,080 件) が、すべて合格した。警告、エラー、省略は 0 件。Windows 側のセッションが実施した。CPU やメモリに強い負荷をかけた状態では試していない |
| 2026-12-30 23:43 | CI の合格と `main` への取り込み (4.11) | PR #72 の CI 52721960632 が、3 つの Linux と Windows の全ジョブで合格した。時間に左右されるテストの失敗は 0 件だった。cplat cfb62855、porter 3374c798、testfw 84d2d6a が `main` に入った。受入条件との照合を始める |
| 2026-12-30 23:49 | 受入条件との照合 (4.11) | 16 件を成果物と記録に照らし、13 件を満たすことを確かめた。残りは 3 件である。条件 7 は、cplat と testfw の個別に直したテストに 1 秒の休止を入れた結果の記録がないため、両 OS で動かして確かめる。条件 8 は、書き方の決まりの節 (testfw 7ba3cfd) とスキルからの参照 (ルート 7f7cd689) が `main` に入っていない。条件 15 は、2 つの残課題一覧の状態が `main` に入っていない。次の取り込みに含める。個別に直すテストの 1 件は、`wait_flow_returns_without_waiting_when_generation_differs` に名前が変わっている。簡易 ADR の LADR-005 と LADR-006 に確かめた事実と判断を加え、遅れると失敗し得るまま残した箇所を BL-004 にした。対策元の 4 件の状態を更新した |

## 反映と検証の記録

### cplat のテストの修正 (4.4)

第 3 ゲートで示す、最終仕様の表にない変更は次のとおりです。

- **直したテスト 5 件**: `ErrorAndBoundaryCases`、`FirstDataDeadlineIsIoTimeoutInSystemScope`、`start_kills_child_when_result_cannot_be_read`、`test_relay_begin_is_relayed_when_console_event_arrives_after_registration` (Windows)、`stopping_during_reload_suppresses_ready`。最後の 1 件は、繰り返しの確認中に 1 回、異常終了したものです。原因は、テストの代役が、使用中のロックを破棄することでした。
- **延びた時間**: `IdleSweepKeepsConnectionWhile…Fails` の 2 件が、0.7 秒から 10.1 秒になりました。最終仕様の `idle_timeout` を 10 秒にする指定の結果です。
- **変えずに残した箇所**: `timed_run_sync_handles_terminate_failure_and_post_terminate_timeout` は、5 秒以上遅れると失敗する可能性があります。最終仕様が残すとしているため、変えていません。

Windows の部分は、コンパイルも実行もしていません。

### 書き方の決まりに合わないテストの検索 (4.10)

最終仕様の 6 つの検索を、Git で管理しているテストのソースに対して行い、見つかった箇所を読んで分類しました。  
直した後に同じ検索をやり直し、増えた行がすべて決まりに合うことを確かめました。直した後の版は、cplat cfb62855、porter 3374c798、testfw 84d2d6a、ルート 785960e1 です。  
次の一覧の行番号は、直す前の版 (cplat ecd38efd、porter 96854037) のものです。

#### 直した箇所

Table: 検索で見つかり、直した箇所

| 対象 | 直した内容 |
| --- | --- |
| process-orchestration-sample `orchestrationE2ETest.cc` の 4 か所 | 5 秒と 8 秒の上限を 10 秒にした |
| cplat `ipcServerTest.cc` の 3 テスト、`ipcClientTest.cc` の 1 テスト | 処理の回数を確かめる前の要求の期限を、0.5 秒から 10 秒にした |
| porter `unicastRawGroupTest.cc` の 2 件、`unicastRawGroupKeyTest.cc` の 1 件 | 欠番を待つ時間を 10 秒にした |
| porter `blocked_sender_discards_unsent_and_retained_messages` | 時計を止めて確かめるため、`porterBlockTest` から `porterSendRecvFaultTest` へ移した |
| porter `porterTraceSuppressTest.cc` の 3 か所 | 抑制の要求が届くまで待つか、時計と書き出しを止めて抑制を固定した |
| porter `certificateGroupKeyRenewTest.cc` の 3 か所 | 時計を進める回数を、失わせるパケットの数で決めた。送った数でも確かめるようにした |
| porter `potrSendThreadSplitTest.cc` の 2 件、`potrSendThreadUdpBatchTest.cc` の 1 件 | 時計を mock で固定した |

このうち `ipcServerTest.cc` と `ipcClientTest.cc` の期限、`porterTraceSuppressTest.cc`、`potrSendThreadSplitTest.cc`、`potrSendThreadUdpBatchTest.cc`、`unicastRawGroupTest.cc`、`unicastRawGroupKeyTest.cc` は、最終仕様の「直さないテスト」の表にファイルか関数の単位で載っています。表の理由が、見つかった箇所には成り立たないため直しました。この違いは、成果物の承認の際に示します。

#### 決まりどおりでないと分かっていて、残した箇所

Table: 残した箇所と理由

| 箇所 | 失敗する場合 | 残した理由 |
| --- | --- | --- |
| porter `porterSendRecvTcpCloseTest.cc:261` (送信の停止を 2 秒で判定する) | 送信のスレッドが 2 秒止まり、判定と close の開始の間の約 1 ミリ秒に再開した場合 | 起きる範囲がごく狭い。確実に判定するには関数を mock で包む必要があり、実際の送信バッファーが埋まる経路を確かめられなくなる |

cplat の `PersistentCallAfterTimeoutGetsOwnResponse` (期限は 0.05〜0.2 秒、Windows だけ) は、判断を保留して調べました。期限が切れても要求は必ず相手に届くため、遅れても失敗しません。

#### 最終仕様の表にある、残した箇所

表の「一覧」は、この後の「porter に残した短い待ちと期限」を指します。

Table: 最終仕様か一覧に理由がある箇所

| 番号 | 箇所 | 値 | 根拠 |
| --- | --- | --- | --- |
| A1 | cplat `processTest.cc` の、期限までに子の準備が要るテスト | 3 秒、5 秒 | 仕様「目安より短くする値」 |
| A2 | 同 `:3742` | 5 秒の子、20 ミリ秒 | この文書の経緯 |
| A3 | cplat `ipcIntegrationBackendTest.cc`、`ipcServerTest.cc`、`ipcServerEventTest.cc`、`ipcClientTest.cc` の期限切れと失敗を期待する要求 | 0.05〜0.5 秒 | 仕様「10 秒未満の時間を残す箇所」 |
| A4 | cplat `ipcServerTest.cc:891`、`:927` の `call_until_ok()` | 0.5 秒 | 同上。回数を確かめていないため、理由が成り立つ |
| A5 | cplat `ipcTransportPipeTest.cc`、`ipcTransportUnixLinuxTest.cc` | 0.01〜0.1 秒 | 同上 |
| A6 | cplat `socketTest.cc`、`socketWatchTest.cc` の休止、期限、mock の時計 | 0.005〜0.12 秒 | 仕様「直さないテスト」 |
| A7 | cplat `sync*Test.cc`、`promptLinuxTest.cc`、`serviceTest.cc`、`etw-viewerTest.cc`、`traceFileTest.cc`、`timespanTest.cc` | 0.001〜0.12 秒 | 同上 |
| A8 | cplat `serviceLinuxRunTest.cc:335`、`:336`、`:411` | 1.5 秒、0.3 秒 | 同上 |
| A9 | testfw `mockInstanceTest.cc` | 0.001 秒、0.1 秒、上限 30 秒 | 同上と、この文書の経緯 |
| A10 | process-orchestration-sample `orchestrationE2ETest.cc:103`、`:116`、`:312`、`:356`、`:387` | 0.03〜0.5 秒 | 同上と、この文書の経緯 |
| A11 | porter の、監視の期限 1〜3 秒と 500 ミリ秒の設定 | 0.5〜4 秒 | 一覧「期限切れや期限超過を起こすための設定」 |
| A12 | porter の、一覧にある起きないことの待ち | 50 ミリ秒〜3 秒 | 一覧「起きないことを短く確かめる待ち」 |
| A13 | porter の、一覧にある状態を読めない処理の休止 | 50 ミリ秒〜2 秒 | 一覧「状態を外から読めない処理を待つ休止」 |
| A14 | porter の、一覧にある下限の確認 | 90 ミリ秒〜10 秒 | 一覧「時間の下限の確認」。`certificateGroupKeyRenewalTest.cc` は、いまは `:486` |
| A15 | porter の `connect_timeout`、`reconnect_interval`、送り直しの間隔 | 10 ミリ秒〜1 秒 | 一覧「失敗してもやり直す期限」 |
| A16 | porter `threadRecv*`、`potrFlowControl*`、`receiverReport*`、`configFileLoad` などの値 | 10 秒未満 | 一覧「実際の時間に依存しない値」と仕様 |
| A17 | porter `potrSendQueue*`、`potrHandleTest.cc`、`potrAuthTest.cc`、`porterTestOutputTest.cc:681` | 0.01〜0.2 秒 | 仕様「直さないテスト」 |
| A18 | porter `porterSendRateLimitSlowPeerTest.cc:155` の `flow_control_grace` | 200 ミリ秒 | 仕様「10 秒未満の時間を残す箇所」 |
| A19 | porter `porterSendRecvFaultTestTcpMultipathTest.cc:252`、`porterTraceSuppressTest.cc:334`、`tcpServerPreforkObservationTest.cc:476` | 0.2〜0.4 秒 | 仕様と一覧 |
| A20 | porter `porter_test_tcp_close.h:90`、`:117`、`porterSendRecvTcpDeliveryTest.cc:257` 付近の、キューの満杯が続く時間 | 100 ミリ秒 | 仕様「直さないテスト」。早まっても期待する結果は同じ |
| A21 | porter `porterSendRecvPathGroupReportTest.cc`、`porterSendRecvTest.cc:1109`、中継役の待機 | 1〜250 ミリ秒 | 仕様「10 秒未満の時間を残す箇所」 |

#### 決まりの「問題ない書き方」に当たる箇所

Table: 問題ない書き方に当たる箇所

| 番号 | 箇所 | 値 | 根拠 |
| --- | --- | --- | --- |
| B1 | cplat `ipcIntegrationLinuxRawTest.cc:133` | 0.1 秒 | 遅れても成功する |
| B2 | cplat `ipcServerEventTest.cc:463`、`:1161`、`:1428`、`:1450`、`:1458` | 0.6 秒以下 | 起きないことの確認 |
| B3 | cplat `socketWatchTest.cc:2733`、`:2953`、`:3201`、`:3298` | 0.1 秒 | 起きないことの確認 |
| B4 | cplat `processTest.cc:4663`、`:4685`、`:6231`、`:8954` | 10 ミリ秒 | 確かめる間隔。上限は 10 秒 |
| B5 | cplat `processTest.cc:4792`、`:5120`、`:5510`、`:8892` の経過時間の上限 | 15〜30 秒 | 区別する時間との差が 10 秒以上 |
| B6 | cplat `serviceWindowsWatchdogTest.cc` | 期限 40 ミリ秒、下限 900 ミリ秒 | 製品は時刻でなく確認の回数で判定する。待つ上限は 20 秒 |
| B7 | porter の経過時間の上限 `certificateGroupKeyRenewTest.cc:1019`、`:1436`、`certificateStopTest.cc:76`、`porterReceiveStallTest.cc:1065`、`porterSendRateLimitCloseTest.cc:304`、`porterSendRateLimitDisconnectTest.cc:175`、`porterSendRecvNonblockingStopIntegrationTest.cc` の 6 か所 | 10 秒 | 区別する時間 (20〜50 秒) との差が 10 秒以上 |
| B8 | porter `porterBlockTest.cc:677`、`:690` | 0.5 秒 | 起きないことの確認 |
| B9 | porter `unicastRawGroupTest` の、欠けを埋めないテストの `reorder_timeout` | 40〜200 ミリ秒 | 欠落を起こすための値か、順に送るため期限が始まらない |
| B10 | porter `unicastRawGroupTest.cc:1496`、`:1875` | 5 ミリ秒、50 ミリ秒 | 確かめる間隔。上限は 10 秒 |
| B11 | porter `certificateGroupKeyRenewTest.cc:746` を使うほかの箇所 (`:909`、`:914`、`:1086`、`:1093`、`:1192`) | 50 ミリ秒 | 早く進んでも、確かめる結果は変わらない |
| B12 | porter `porterResendTimeoutTest.cc:853`、`:1140`、`porterReceiveStallTest.cc:846` | 30 秒 | テストが進める時計の下限 |
| B13 | cplat、porter、testfw の、1〜50 ミリ秒の休止と `yield` | 1〜50 ミリ秒 | 確かめる間隔。上限は 10 秒以上 |

#### porter に残した短い待ちと期限

`I/` は `app/porter/test/src/integration/`、`L/` は `app/porter/test/src/libporter/` を表します。

##### 期限切れや期限超過を起こすための設定

期限を延ばすと、テストの目的が失われるか、1 件の時間が延びるものです。期限を過ぎた後の通知を待つ上限は、期限より 10 秒以上長くしています。

| 箇所 | 値 | 残した理由 |
| --- | --- | --- |
| `I/porterResendTimeoutTest/porterResendTimeoutTest.cc:53` | 監視の期限 1 秒 | 再送を待つ期限が切れて切断することを確かめるための設定。切断の理由は、REJECT と FIN の数が 0 であることで区別する。 |
| 同 `:56` | 監視の期限 3 秒 | 送信の速さを抑え、送り終えるまでの時間を期限より長くするための設定。前回の 1 秒から延ばした。 |
| 同 `:57` | 監視の期限 3 秒 | 相手の期限を使わず、既定の 10 秒で切れることを区別するための設定。前回の 1 秒から延ばした。 |
| `I/porterReceiveStallTest/porterReceiveStallTest.cc:57` | 監視の期限 1 秒 | 止まった相手を、期限切れで切断することを確かめるための設定。 |
| `I/porterSendRateLimitTest/porterSendRateLimitCloseTest.cc:126` | 監視の期限 3 秒 | 送り終えるまでに、期限より長くかかる状態を作るための設定。 |
| `I/porterSendRateLimitTest/porterSendRateLimitControlTest.cc:231`、`:233`、`:288` | 監視の期限 3 秒、待ち 4.5 秒 | 期限の 1.5 倍の間、接続が保たれることを確かめる。待ちは、起きないことの確認。 |
| `I/certificateTest/certificateGroupKeyRenewTest.cc:1476` | 監視の期限 2 秒 | 全員が不合格になった後の切断を、期限切れで起こすための設定。 |
| `I/payloadLimitTest/payloadLimitTest.cc:686` | 監視の期限 1 秒 | 閉じたことを知らせずに相手を入れ替え、期限切れで切断を起こすための設定。 |
| `I/porterSendRecvTest/porterSendRecvTest.cc:1971`、`:1996` | 監視の期限 500 ミリ秒、待ち 1.2 秒 | 監視を無効にした場合に、期限の設定が使われないことの確認。待ちは、起きないことの確認。 |
| `L/unicastRawGroupTest/unicastRawGroupTest.cc:1836`、`:1994`、`:2424` | 監視の期限 1 秒、1 秒、4 秒 | 期限切れの切断を起こすための設定。 |

期限が、期限切れを起こす役と、過ぎてはならない役を兼ねるため、処理が大きく遅れると失敗する可能性が残るものは次のとおりです。

- `porterResendTimeoutTest` の `rate_limited_resend_keeps_connection` は、接続が続くことを確かめるため、相手の PING が 3 秒の間 1 個も届かないと失敗します。
- 監視の期限を 1〜3 秒にして切断を確かめるテストは、接続してから切断の原因を作るまでの短い間に、PING がその期限の間 1 個も届かないと失敗します。

##### 起きないことを短く確かめる待ち

待ちが短くても、誤って失敗することはありません。

| 箇所 | 値 |
| --- | --- |
| `I/porterResendTimeoutTest/porterResendTimeoutTest.cc:898`、`:1398` | 300 ミリ秒 (期限の前に切断しないこと) |
| 同 `:961` | 200 ミリ秒 (重ねて届かないこと) |
| `I/porterReceiveStallTest/porterReceiveStallTest.cc:839`、`:887`、`:941` | 300 ミリ秒、100 ミリ秒、300 ミリ秒 (切断や通知が重ならないこと) |
| `I/certificateTest/certificateGroupKeyRenewTest.cc:919`、`:1077`、`:1256`、`:1394`、`:1498`、`:1533` | 300 ミリ秒から 1 秒 (接続しない、切り替わらない、届かないこと) |
| `I/certificateTest/certificateRejectionTest.cc:60` | 3 秒 (認証を拒んだ相手に DATA が届かないこと) |
| `I/certificateTest/certificateRateLimitTest.cc:111` | 500 ミリ秒 (上限を超えて届かないこと) |
| `I/porterBlockTest/porterBlockTest.cc:470`、`:892`、`:958` | 2 秒、500 ミリ秒、2 秒 (閉塞中に届かないこと) |
| `I/porterSendRecvTest/porterSendRecvTest.cc:572`、`:813`、`:1053`、`:1257` | 150〜250 ミリ秒 (PING や切断が起きないこと) |
| `L/potrSendQueueTest/potrSendQueueTest.cc:234`、`:580`、`:707` | 50 ミリ秒 (待っているスレッドが戻らないこと) |
| `L/potrServiceSendTest/potrServiceSendTest.cc:1227` | 120 ミリ秒 (保留中に送信が戻らないこと) |
| `L/potrConnectedThreadsTest/potrConnectedThreadsTest.cc:505` | 300 ミリ秒 (2 つのスレッドが同時に入らないこと) |
| `L/traceRecorderTest/traceRecorderTest.cc:2413` | 100 ミリ秒 (解放を重ねないこと) |
| `L/unicastRawGroupTest/unicastRawGroupBlockTest.cc:381`、`:666`、`:737`、`:895`、`:1034`、`:1224`、`:1505` | 300 ミリ秒から 1 秒 (送らない、接続しないこと) |
| `L/unicastRawGroupTest/unicastRawGroupTest.cc:202`、`:365`、`:541`、`:687`、`:789`、`:846`、`:910`、`:1207` | 50〜400 ミリ秒 (通知がないこと) |

##### 状態を外から読めない処理を待つ休止

処理が遅れても期待する結果が変わらないものと、状態を読めないため 2 秒の休止にしたものです。

| 箇所 | 値 | 残した理由 |
| --- | --- | --- |
| `I/porterBlockTest/porterBlockTest.cc:470`、`:958` | 2 秒 | 受信役が捨てたことは通知されない。2 秒を超えて遅れた場合だけ、解除の後にデータが届いて失敗し得る。 |
| `I/porterSendRecvTest/porterSendRecvStoppedResendTest.cc:247`、`:275` | 2 秒 | 送信役の処理の終わりを読めないため。理由はコメントに記載した。 |
| `I/porterSendRecvTest/porterSendRecvTest.cc:1507`、`:1586`、`:1676` | 300 ミリ秒 | 不正なパケットは、後から処理しても捨てられる。 |
| `I/porterSendRecvTest/porterSendRecvTest.cc:622` | 2 秒 | 2 通の間隔を空けるための待ち。長くなっても結果は同じ。 |
| `I/porterSendRecvTest/porterSendRecvTcpCloseTest.cc:81`、`porterSendRecvTcpDeliveryTest.cc:137` | 100、200 ミリ秒 | 処理の前に閉じ始めても、期待する結果は同じ。 |
| `I/porterSendRecvTest/porterSendRecvNonblockingStopIntegrationTest.cc:84` ほか 5 か所、`I/certificateTest/certificateStopTest.cc:66` | 50 ミリ秒 | スレッドが待機に入る前に閉じても、期待する結果は同じ。 |
| `I/porterSendRecvTest/porterSendRecvHandleConcurrencyTest.cc:455`、`:459` | 100 ミリ秒 | 送信と切断を並行させるための間隔。 |
| `I/porterSendRateLimitTest/porterSendRateLimitDisconnectTest.cc:164` | 2 秒 | 送信が上限で待っていることを読めないため。送信の開始は状態で待つ。理由はコメントに記載した。 |
| `I/certificateTest/certificateGroupKeyRenewTest.cc:828`、`:1337`、`:1388` | 300、200、50 ミリ秒 | 送信を続ける時間と、要求の間隔。短くても長くても結果は同じ。 |
| `L/unicastRawGroupTest/unicastRawGroupBlockTest.cc:651`、`:821`、`:888`、`:1082`、`:1485`、`:1497`、`:1579` | 100〜300 ミリ秒 | 開いた直後の処理や、捨てる処理の終わりを読めないため。 |
| `L/potrSendQueueTest/potrSendQueueTest.cc:829` | 50 ミリ秒 | 待機に入る前に起こしても、世代の比較で戻る。 |
| `I/porterTraceSuppressTest/porterTraceSuppressTest.cc:1175` | 150 ミリ秒 × 50 回 | 送信を、猶予の 5 秒より長く続けるための間隔。 |
| `test/src/cmd/porter-testTest/porterTestMemberCommandTest.cc:838` | 200 ミリ秒 | 待たない実装の誤りを見つけやすくするための間隔。待つ実装の結果は変わらない。 |

##### 時間の下限の確認

早すぎないことの確認です。処理が遅れても失敗しません。

- `I/porterResendTimeoutTest/porterResendTimeoutTest.cc:725`、`:787`、`:1050`、`:1256`
- `I/porterReceiveStallTest/porterReceiveStallTest.cc:896`
- `I/porterSendRateLimitTest/porterSendRateLimitCloseTest.cc:302`
- `I/porterSendRecvTest/porterSendRecvTest.cc:646`、`:1062`
- `L/potrSendQueueTest/potrSendQueueTest.cc:808`
- `L/certificateTest/certificateGroupKeyRenewalTest.cc:469`

##### 条件を確かめる間隔と、失敗してもやり直す期限

- 1〜50 ミリ秒の休止と `yield` は、上限が 10 秒以上のループの中で条件を確かめる間隔です。
- `I/porterResendTimeoutTest/porterResendTimeoutTest.cc:1449` の 2 秒は、失わせた DATA の数が増えなくなったことの判定です。成り立たなければ、最長 10 秒までやり直します。
- `I/payloadLimitTest/payloadLimitTest.cc:725` の 300 ミリ秒と `I/certificateTest/certificateGenerationTest.cc:404` の 50 ミリ秒は、届かなければ 10 秒または 20 秒の期限まで送り直します。
- `test/include/porter_test_tcp_pair.h:93`、`porter_test_tcp_close.h:142`、`I/porterSendRecvFaultTest/porterSendRecvFaultTestResourceLifetimeTest.cc:478`、`I/certificateTest/certificate_test_support.h:78` の接続の期限 (200 ミリ秒、1 秒) は、失敗しても自動でつなぎ直します。

##### 実際の時間に依存しない値

`threadRecvHealthTest`、`threadRecvWindowTest`、`potrFlowControlTest`、`potrSendLimiterTest`、`traceRecorderTest` などの 10 秒未満の値は、テストが進める時計、または関数へ渡す時刻です。  
`unicastRawGroupBlockTest` の 4 件、`porterResendTimeoutTest` の 5 件、`porterReceiveStallTest` の 1 件、`certificateGroupKeyRenewTest` の 6 件も、テストが進める時計に変えました。

`I/tcpServerPreforkTest/tcpServerPreforkObservationTest.cc:476` の 200 ミリ秒は、閉じ忘れたソケットに終端が届かないことの確認です。Windows だけで動きます。
