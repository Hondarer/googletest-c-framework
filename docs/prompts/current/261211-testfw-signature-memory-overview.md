<!--
生成元: agree-before-implement スキル
文書種別: 全体管理文書 (overview)
最終更新日時: 2026-12-13 23:26:26 JST
最終更新エージェント: claude code (Opus 5.5、セッション c-mod-main-wsl)
稼働 OS: Linux (WSL)
上流文書: 推進計画 `../../../../../app/general/docs/prompts/current/261211-remaining-backlog-plan-overview.md` (案件 P01)。対策元の残課題一覧 `../../../../../app/porter/docs/prompts/past/261209-porter-bidir-connect-race-backlog.md` の BL-001、`../../../../../app/general/docs/prompts/current/261203-past-backlog-inventory-backlog.md` の BL-026。削除されている場合があります。
下流文書: `261211-testfw-signature-memory-discussion.md` (検討用 Markdown)、`261211-testfw-signature-memory-lightadr.md` (簡易 ADR)、`261211-testfw-signature-memory-design.md` (最終仕様)、`261211-testfw-signature-memory-backlog.md` (残課題一覧)。未作成の場合や、削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。同一セッション内で会話の文脈が要約 (コンパクション) された後や、長い中断の後に作業を続ける場合も再開として扱います。この文書と、ユーザーが編集した最新の検討用 Markdown を読み直し、作業 WBS と実態 (対象成果物の内容や差分、生成物、検証結果など) を照合したうえで、`← **CURRENT**` の項目 (並行作業中の待ち状態で `← **CURRENT**` がない場合は実施中 (🔁️) の項目) から再開します。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。`← **CURRENT**` の項目は処理が中止された項目である場合があり、どこまで進んでいたかは文書だけでは分かりません。対象成果物の内容を確認して実施済みの範囲を特定してから、作業を再開してください。`← **CURRENT**` がなく、作業 WBS がすべて完了 (✅) であれば、この案件の合意フローは完了しています。
-->

# 261211 testfw の署名のメモリとテスト用ポート 全体管理

ファイル名: `261211-testfw-signature-memory-overview.md`

この文書は、案件の識別、作業 WBS、対象範囲、確認状況、経緯を管理します。質問と回答の本文は検討用 Markdown (`261211-testfw-signature-memory-discussion.md`) に、決定事項は簡易 ADR (`261211-testfw-signature-memory-lightadr.md`) に記載し、この文書には重複して記載しません。

## 案件の識別

検討 ID: 261211-testfw-signature-memory

検討用 Markdown の版: 4

状態: 完了 (2026-12-13 23:26 に成果物の承認を受領)

## 作業 WBS と進捗管理

推進計画 (261211-remaining-backlog-plan) の案件 P01 です。小項目 (末端項目) 1 件ごとに、着手直前 (🔁️ への更新と `← **CURRENT**` の付け替え) と完了直後 (✅ への更新と親項目の状態の再判定) に、この文書を更新します。調査と実装は kiro-cli (モデルは auto) に委ね、この文書、検討用 Markdown、簡易 ADR、最終仕様、対策元の残課題一覧は、まとめ役 (WSL の Claude Code) だけが更新します。

凡例: ⏸️ 未着手、🔁️ 実施中、🚫 ブロック中、⚠️ 要注意、✅ 完了。現在取り組んでいる項目の末尾に `← **CURRENT**` を付けます。

- ✅ 1. 検討用 Markdown のための情報収集と質問の実施
    - ✅ 1.1. 前提条件と要求事項の調査 (kiro-cli による読み取りだけの調査。対策元 2 件の状態を「検討中」へ更新)
    - ✅ 1.2. 課題・論点の抽出と確認項目 ([Q-001](261211-testfw-signature-memory-discussion.md#q-001-署名の計算でファイルを読む方法) から [Q-007](261211-testfw-signature-memory-discussion.md#q-007-porter-の全アドレスで待ち受けるテストの扱い)) の作成
    - ✅ 1.3. Q&A ターンごとのユーザー回答の受付と記録 (版 1 の 7 件と版 2 の 1 件を記録)
    - ✅ 1.4. 回答に基づく前提・制約の検証、簡易 ADR への決定事項の反映、作業 WBS の見直し (対策元の残課題一覧へ方針を随時反映) (LADR-002 から LADR-005)
- ✅ 2. 前提合意と残懸念の解消 (第 1 ゲート: 最終仕様作成への着手)
    - ✅ 2.1. 全論点に対する未解決事項および質問の解消確認
    - ✅ 2.2. 方針・前提条件の合意確定
- ✅ 3. 最終仕様の作成と承認の受付
    - ✅ 3.1. `261211-testfw-signature-memory-design.md` の作成 (対策元の残課題一覧に確定方針を反映)
    - ✅ 3.2. 最終仕様における受入条件と整合性の確認
    - ✅ 3.3. 対話セッションにおける最終仕様の承認の受付 (第 2 ゲート)
- ✅ 4. 承認された最終仕様に従った作業の実施 (対象ファイルは最終仕様で確定)
    - ✅ 4.1. BL-001: `framework/testfw/bin_internal/compute_test_signature.sh` の署名の計算の変更 (kiro-cli)
    - ✅ 4.2. BL-001: Linux での局所の確認 (`framework/testfw/bin_test/test_build_input_signature.py` と、署名の互換とメモリの確認)
    - ✅ 4.3. BL-026: Windows での実験 (変更の前後の Firewall の確認画面と、番号の検出)。porter の `porter-test.exe` を新しい名前で `0.0.0.0` の UDP に bind させると確認画面が出ることを観測し、残課題一覧の BL-003 に記録
    - ✅ 4.4. BL-026: `framework/testfw/libsrc/test_com/testPort_windows.cc` と関連する文書、`testPortTest.cc` の変更 (kiro-cli)。テストの別のソケットは `bind_loopback()` で `127.0.0.1` に bind します
    - ✅ 4.5. BL-026: Linux の `framework/testfw/test/src/testPortTest/` での make と make test (成功、12 件)、Windows での make と make test (c-mod-sub-win、成功、12 件)、新しい名前の実行ファイルで確認画面が出ないことのユーザーの目視
    - ✅ 4.6. 正本ドキュメントおよびコード コメントへの永続的知見の反映 (`framework/testfw/docs/how-to-test.md`、`testPort.h`、`testPort_impl.h`、`testPort_windows.cc`、`compute_test_signature.sh` のコメント。kiro-cli の変更を確認)
    - ✅ 4.7. 機械的検証 (`how-to-test.md` と案件の 5 文書の text_style_jp の dry-run は指摘なし、変更した C++ の 4 ファイルの clang-format は指摘なし)
    - ✅ 4.8. 受入条件への適合確認 (最終仕様の 7 項目をすべて満たす) と、対策元の残課題一覧の状態の更新 (porter の BL-001 と general の BL-026 を「対応済み」に)
    - ✅ 4.9. 簡易 ADR の最終確認 (LADR-004 の得られた事実に porter の観測の結果を追記。各決定は案件終了時点の決定と一致)
    - ✅ 4.10. 残課題一覧 (`261211-testfw-signature-memory-backlog.md`) の再構築と整理 (BL-001 から BL-003 の 3 件を残し、整理済みに)
- ✅ 5. 成果物の承認の受付 (第 3 ゲート)
    - ✅ 5.1. 成果物・検証結果・残課題の提示
    - ✅ 5.2. 対話セッションにおける成果物の承認の受付

## 対象と参照資料

対象成果物: `framework/testfw` の署名の計算 (`bin_internal/compute_test_signature.sh`) と、テスト用ポートの払い出し (`libsrc/test_com/testPort_windows.cc` ほか)。変更するファイルは最終仕様で確定します。

今回の対象範囲:

| 対策元 | 課題 ID | 題名 |
| --- | --- | --- |
| `../../../../../app/porter/docs/prompts/past/261209-porter-bidir-connect-race-backlog.md` | BL-001 | testfw の入力の署名がライブラリを丸ごとメモリへ読む |
| `../../../../../app/general/docs/prompts/current/261203-past-backlog-inventory-backlog.md` | BL-026 | testfw の `allocateTestPort()` が、Windows で新しいテストの実行ファイルごとに Firewall の確認画面を出させる |

書き込み可能な検討文書: この文書、検討用 Markdown (`261211-testfw-signature-memory-discussion.md`)、簡易 ADR (`261211-testfw-signature-memory-lightadr.md`)

参照資料と版 (2026-12-11 の作業ツリー):

- `framework/testfw/bin_internal/compute_test_signature.sh` (225 から 226 行の `hashlib.md5(f.read())`)
- `framework/testfw/bin_internal/exec_test_c_cpp.sh` (121 から 130 行、724 行)、`framework/makefw/makefiles/makesrc_c_cpp.mk` (19 行、428 から 467 行付近)
- `framework/testfw/libsrc/test_com/testPort_windows.cc` (228 から 251 行)、`testPort_linux.cc` (185 から 207 行)、`testPort_impl.h:82`、`include/testPort.h:16`、`docs/how-to-test.md:234`
- `framework/testfw/test/src/testPortTest/testPortTest.cc`、`framework/testfw/bin_test/test_build_input_signature.py`
- CI のコンテナーの Python は 3.12 です (`/home/user/oracle-linux-container/src/Dockerfile` の 244 から 252 行の `alternatives --set python3 /usr/bin/python3.12`)。Windows のランナーと c-mod-sub-win の Python の版は未確認です。

### 調査の結果の要約

- 署名の計算は、入力ごとにファイル全体を読みます。入力には `libmock_cplat.a` (2,863,144,248 バイト) などの mock のライブラリが入り、1 回の `make test` で署名を 2 から 3 回計算します。Windows も Git Bash で同じスクリプトの Python を使います。
- 署名の文字列は MD5 の値だけで決まり、ブロックごとに `update` しても値は変わりません (kiro-cli が小さなファイルで、一括、64 バイトごと、`hashlib.file_digest` の 3 つの一致を確認)。
- テスト用ポートの払い出しは、Linux と Windows の両方で `INADDR_ANY` へ bind して空きを確かめます。`0.0.0.0` への bind は、`testPort.h`、`testPort_impl.h`、`how-to-test.md` に契約として書かれ、`testPortTest.cc` も `0.0.0.0` で使用中の番号を避けることを確かめています。
- `allocateTestPort()` の利用者は、testfw 自身のテストと porter のテスト 16 ファイルです。porter のテストのうち 5 件 (`porterSendRecvTest.cc` の 878、958、1347、1438、1529 行) は、サーバー側を `0.0.0.0` で待ち受けます。
- Windows での確認画面の発生と、ループバックと `SO_EXCLUSIVEADDRUSE` の組み合わせでの検出の可否は、未確認です。

## 観点別の確認

| 観点 | 状態 | 根拠・関連 Q |
| --- | --- | --- |
| 目的・利用者 | 確認済み | 推進計画の案件 P01 と対策元の 2 件 |
| 範囲・境界 | 確認済み | Q-002、Q-007、Q-008 で解決済み (LADR-004、LADR-005) |
| 入力・根拠 | 確認済み | 「調査の結果の要約」 |
| 整合性・依存関係 | 確認済み | Q-004 (従来の保証を保つため、契約の文書は Windows の実装方法の記述だけを変える) |
| 実現性・例外 | 確認済み | Q-001、Q-005、Q-006 で解決済み。Windows の実験で検出できない場合は案件を止める |
| 受入条件・検証 | 確認済み | Q-003、Q-005 |

## 質問一覧

各 Q の本文は検討用 Markdown にあります。

| Q-ID | 論点 | 状態 | 依存・関連 | 反映先の決定 |
| --- | --- | --- | --- | --- |
| [Q-001](261211-testfw-signature-memory-discussion.md#q-001-署名の計算でファイルを読む方法) | 署名の計算でファイルを読む方法 | 解決済み | なし | [LADR-002](261211-testfw-signature-memory-lightadr.md#ladr-002-署名の計算の方式と確認の方法) |
| [Q-002](261211-testfw-signature-memory-discussion.md#q-002-署名の計算の-cpu-と-io-の削減の扱い) | 署名の計算の CPU と I/O の削減の扱い | 解決済み | Q-001 | [LADR-005](261211-testfw-signature-memory-lightadr.md#ladr-005-署名の計算の-cpu-と-io-の削減の扱い) |
| [Q-003](261211-testfw-signature-memory-discussion.md#q-003-メモリの削減を確かめる方法) | メモリの削減を確かめる方法 | 解決済み | Q-001 | [LADR-002](261211-testfw-signature-memory-lightadr.md#ladr-002-署名の計算の方式と確認の方法) |
| [Q-004](261211-testfw-signature-memory-discussion.md#q-004-払い出す番号の保証の範囲) | 払い出す番号の保証の範囲 | 解決済み | なし | [LADR-003](261211-testfw-signature-memory-lightadr.md#ladr-003-テスト用ポートの払い出しの方式) |
| [Q-005](261211-testfw-signature-memory-discussion.md#q-005-windows-での-bind-の方式) | Windows での bind の方式 | 解決済み | Q-004 | [LADR-003](261211-testfw-signature-memory-lightadr.md#ladr-003-テスト用ポートの払い出しの方式) |
| [Q-006](261211-testfw-signature-memory-discussion.md#q-006-windows-での実験の担当) | Windows での実験の担当 | 解決済み | Q-005 | [LADR-003](261211-testfw-signature-memory-lightadr.md#ladr-003-テスト用ポートの払い出しの方式) |
| [Q-007](261211-testfw-signature-memory-discussion.md#q-007-porter-の全アドレスで待ち受けるテストの扱い) | porter の全アドレスで待ち受けるテストの扱い | 解決済み | Q-005 | [LADR-004](261211-testfw-signature-memory-lightadr.md#ladr-004-porter-の全アドレスで待ち受けるテスト) |
| [Q-008](261211-testfw-signature-memory-discussion.md#q-008-署名の計算の-cpu-と-io-の削減を残課題に残すか) | 署名の計算の CPU と I/O の削減を残課題に残すか | 解決済み | Q-002 | [LADR-005](261211-testfw-signature-memory-lightadr.md#ladr-005-署名の計算の-cpu-と-io-の削減の扱い) |
| [Q-009](261211-testfw-signature-memory-discussion.md#q-009-windows-の空きの確かめ方の再検討) | Windows の空きの確かめ方の再検討 | 解決済み | Q-004 | LADR-003 |
| [Q-010](261211-testfw-signature-memory-discussion.md#q-010-テストが使用中にする番号の待ち受けのアドレス) | テストが使用中にする番号の待ち受けのアドレス | 解決済み | Q-009 | LADR-003 |

## 対象成果物と合意版

最終決定事項 (最終仕様) の設計書: `261211-testfw-signature-memory-design.md`

検討用 Markdown の合意版 (第 1 ゲート): 版 2 (Q-001 から Q-008 がすべて解決済み)

最終仕様 (design.md) の合意版 (第 2 ゲート): 初版 (2026-12-11 08:45 版) を Tetsuo Honda が 2026-12-11 08:47 に承認。テスト用ポートの節を改めた 2026-12-11 11:36 の版を Tetsuo Honda が 2026-12-11 11:45 に承認。テストのソケットのアドレスを改めた 2026-12-11 12:05 の版を Tetsuo Honda が 2026-12-11 14:44 に承認

更新予定の成果物: 未確定

受入条件: 未確定

## 経緯

| 日時 (JST) | 出来事 | 内容・参照先 |
| --- | --- | --- |
| 2026-12-11 07:52 | 着手前の調査 | 推進計画の承認を受け、kiro-cli (auto) に読み取りだけの調査を依頼 |
| 2026-12-11 07:57 | 案件の開始 | 調査の結果を確認し、全体管理文書、検討用 Markdown (版 1、Q-001 から Q-007)、簡易 ADR を作成。対策元の 2 件の状態を「検討中」へ更新 |
| 2026-12-11 08:40 | ユーザーの回答 (版 1) | Tetsuo Honda が Q-001 から Q-007 に回答して保存 |
| 2026-12-11 08:41 | 回答の記録と追加 Q (版 2) | 6 件を解決済みとし LADR-002 から LADR-004 に記録。Q-002 の補足 (残課題に残す意味の問い) に対し、署名の計算の時間を計測して Q-008 を追加 |
| 2026-12-11 08:42 | ユーザーの回答 (版 2) | Tetsuo Honda が Q-008 に回答して保存 |
| 2026-12-11 08:43 | 第 1 ゲートの通過 | Q-002 と Q-008 を解決済みとし LADR-005 に記録。残課題一覧 (`261211-testfw-signature-memory-backlog.md`) に BL-001 を記録。最終仕様の作成に着手 |
| 2026-12-11 08:45 | 最終仕様の作成 | 最終仕様を作成し、第 2 ゲートの承認を依頼 |
| 2026-12-11 08:47 | 第 2 ゲートの通過 | Tetsuo Honda が最終仕様を承認 (「承認」)。作業 4 に着手 |
| 2026-12-11 08:47 | 作業 4 の開始 | 4.1 と 4.2 を kiro-cli に依頼。4.3 の変更前の観測を c-mod-sub-win に依頼 |
| 2026-12-11 08:48 | 変更前の観測 | c-mod-sub-win が `testPortTest.exe` (2026-11-28 のビルド) を `testPortTest-fwprobe-1211.exe` に複製して実行 (12 件成功)。ユーザーが Firewall の確認画面が出たことを報告 |
| 2026-12-11 08:49 | 確認画面の処理 | ユーザーが確認画面を「キャンセル」で閉じた (許可の規則は作っていない) |
| 2026-12-11 08:53 | 4.1 と 4.2 の完了 | kiro-cli が署名の計算をブロック読みに変更し、Linux で確認。4.4 を kiro-cli に依頼 |
| 2026-12-11 08:55 | 4.4 の完了 | kiro-cli が `try_bind()` と契約の記述 4 か所を変更し、Linux で testPortTest の make と make test が成功。Windows での確認を c-mod-sub-win に依頼 |
| 2026-12-11 08:58 | Windows の確認で失敗 | c-mod-sub-win が Windows でパッチを当てて make test を実行。`skips_ports_in_use` が失敗 (TCP の検出が働かない。UDP は検出)。作業 4.3 を停止し、代わりの検出方法の実験を依頼 |
| 2026-12-11 09:00 | 実験の完了と Q の追加 | c-mod-sub-win の実験で、127.0.0.1 への bind はどの状態でも 0.0.0.0 の使用中を判定できないと確認。Q-009 を追加 |
| 2026-12-11 09:51 | 実験のプログラムの確認画面 | ユーザーが、`0.0.0.0` に bind する実験のプログラム (`wsexp-p01.exe`) で Firewall の確認画面が出ていたことを報告。キャンセルを依頼 (実験の結果は同じマシン内の判定のため影響なし) |
| 2026-12-11 11:36 | Q-009 の解決と最終仕様の改版 | 回答 (11:33 保存) を検証し解決済み。LADR-003 を書き換え。最終仕様のテスト用ポートの節を改版し、第 2 ゲートの承認を依頼 |
| 2026-12-11 11:45 | 改版の第 2 ゲートの通過 | Tetsuo Honda が改版した最終仕様を承認 (「P01 の最終仕様を承認します。」)。Windows の事前の実験を c-mod-sub-win に依頼 |
| 2026-12-11 11:46 | 事前の実験の結果 | c-mod-sub-win が前回のパッチを外し (作業ツリーは元に戻ったが、Windows のビルド済みのライブラリと実行ファイルはパッチの状態のまま)、`wsexp2-p01.exe` で実験。結果は反映と検証の記録へ |
| 2026-12-11 11:50 | 確認画面の報告と作り直しの依頼 | ユーザーが `wsexp2-p01.exe` で確認画面は「おそらく出ていないと思う」と報告。変更後に改めて確かめることとし、作り直しを kiro-cli に依頼 |
| 2026-12-11 11:56 | 作り直しの完了と Q-010 の追加 | kiro-cli の作り直しが完了 (Linux の make と make test は成功)。テストが `0.0.0.0` で待ち受けて確認画面を出すおそれがあるため Q-010 を追加。Windows のビルドだけを c-mod-sub-win に依頼 |
| 2026-12-11 11:59 | Windows のビルドの成功 | c-mod-sub-win がパッチ (MD5 一致) を当て、`libsrc/test_com` と `test/src/testPortTest` の make が成功 (警告なし、`.warn` なし)。テストの実行は Q-010 の回答の後 |
| 2026-12-11 12:05 | Q-010 の解決と最終仕様の改版 | 回答 (11:59 保存、A) を検証し解決済み。LADR-003 を更新し、最終仕様のテストの節を改めて承認を依頼 |
| 2026-12-13 23:26 | 成果物の承認 | ユーザーの指示 (「P01,03,05,公開ヘッダーの Doxygen の棚卸し は承認。pastに移せる案件はpastに移動して。」、2026-12-13 23:26:26 JST に受領) で成果物が承認され、第 3 ゲートを通過しました |

## 反映と検証の記録

- 2026-12-11 08:48: BL-026 の変更前の観測。`0.0.0.0` への bind (listen なし) だけを行う `testPortTest` の新しい実行ファイルで、Firewall の確認画面が出ることを、ユーザーの目視で確認しました。
- 2026-12-11 08:53: BL-001 の変更と確認 (kiro-cli)。`compute_test_signature.sh` を 1 MiB ごとのブロック読みに変更しました。`app/cplat/test/src/libcplatTest/runtime/abortTest` の入力 (`libmock_cplat.a` と `libmock_libc.a`) で、最大の常駐メモリは 2,808,848 KB から 21,212 KB に、経過時間は 6.66 秒から 4.42 秒になりました。`libmock_cplat.a` の MD5 は前後で一致しました。`test_build_input_signature.py` は 8 件成功しました。abortTest で `make test` を 2 回実行し、2 回目はテストの実行を省略しました。
- 補足: `compute_test_signature.sh` 自身が署名の入力に含まれるため、変更後の最初の `make test` では、各テスト ディレクトリの署名が 1 回だけ不一致になり、テストが実行されます。各入力の MD5 の値は変わりません。
- 2026-12-11 08:55: BL-026 の変更 (kiro-cli)。`testPort_windows.cc` の `try_bind()` を `INADDR_LOOPBACK` と `SO_EXCLUSIVEADDRUSE` に変更し、`testPort.h`、`testPort_impl.h`、`how-to-test.md` の契約の記述を改めました。Linux で `framework/testfw/test/src/testPortTest/` の make と make test が成功し、clang-format と text_style の確認に指摘はありませんでした。Windows でのビルドは c-mod-sub-win で確認します。
- 2026-12-11 08:58: BL-026 の Windows の確認 (c-mod-sub-win)。`libsrc/test_com` と `test/src/testPortTest` の make は成功しましたが、make test は 12 件中 1 件失敗しました (`skips_ports_in_use`)。別のソケットが TCP で `0.0.0.0` に bind だけ (listen なし) した番号を、`SO_EXCLUSIVEADDRUSE` を付けた `127.0.0.1` への bind は検出できず、払い出しました (`testPortTest.cc` 245 行)。UDP は検出できました (247 行)。249 行と 250 行の失敗は、TCP で払い出した番号が記録に残り、3 回目の呼び出しで除外された連鎖とみられます。Windows の作業ツリーにはパッチが当たったままです。
- 2026-12-11 09:00: Windows の実験 (c-mod-sub-win、リポジトリの外)。`0.0.0.0` で使用中の番号に対し、`127.0.0.1` への bind は排他の指定の有無によらず、TCP の bind だけ、TCP の listen、UDP のすべてで成功しました。`GetExtendedTcpTable` と `GetExtendedUdpTable` は、listen 中の TCP と UDP を列挙しましたが、bind だけの TCP は列挙しませんでした。bind だけの TCP は `netstat -anq` と `Get-NetTCPConnection` (State=Bound) で列挙できました。
- 2026-12-11 11:46: 改版した方式の事前の実験 (c-mod-sub-win、リポジトリの外、0.0.0.0 への bind なし)。予約された除外範囲の番号への `127.0.0.1` の bind は、TCP 5357、13508、28385、50082、62958 と UDP 50822、57216 で `WSAEACCES` (10013) になりました (使用中でない番号でも同じ)。管理者が追加した範囲 (`netsh` の表示で `*` の付く 50000 から 50059) だけは、TCP と UDP の bind が成功しました。空き番号 24690 への `127.0.0.1` の bind は成功しました。`GetExtendedTcpTable` と `GetExtendedUdpTable` は `AF_INET6` でも取得できました (TCP 25 件、UDP 33 件)。
- 2026-12-11 11:56: 作り直し (kiro-cli の `claude-opus-5.5`)。`testPort_windows.cc` に、`GetExtendedTcpTable` と `GetExtendedUdpTable` (`AF_INET` と `AF_INET6`) の照合 (大きさの不足は 5 回まで取り直す) と、`127.0.0.1` への bind を実装しました。`testPort.h`、`testPort_impl.h`、`how-to-test.md` の保証の範囲を改め、`skips_ports_in_use` は TCP を listen まで行う形にしました。Linux の `libsrc/test_com` と `test/src/testPortTest` で make は成功し、make test は 12 件すべて成功、内容のある `.warn` はありません。clang-format の指摘もありません。
- 2026-12-11 14:44: テストのソケットのアドレスを改めた最終仕様 (2026-12-11 12:05 の版) を、ユーザーが承認しました (第 2 ゲートの再承認)。`testPortTest.cc` の変更を kiro-cli (`claude-opus-5.5`) に依頼します。
- 2026-12-11 14:45: `testPortTest.cc` の変更 (kiro-cli、auto)。補助関数を `bind_loopback()` に改め、`127.0.0.1` に bind するようにしました。Linux の `test/src/testPortTest` で make と make test は 12 件すべて成功し、内容がある `.warn` はなく、clang-format の指摘もありません。Windows の確認を c-mod-sub-win に依頼します。
- 2026-12-11 14:49: Windows の確認 (c-mod-sub-win)。追加のパッチ (`testPortTest.cc`) を当て、`test/src/testPortTest` で obj を消してから make (警告なし) と make test を実行し、12 件すべて成功しました。`.warn` はありません。テストの実行ファイルを新しい名前 `testPortTest_p01c.exe` にコピーし、`skips_ports_in_use` だけを 2026-12-11 14:48:47 に実行しました (成功)。確認画面の有無は、ユーザーの目視の結果を待ちます。
- 2026-12-11 17:27: 2026-12-11 14:48:47 に実行した新しい名前の実行ファイル (`testPortTest_p01c.exe`) で、Firewall の確認画面は「出ていないようだ」とユーザーが報告しました。続いて、porter のテストのうち `0.0.0.0` で待ち受けるものでの観測 (最終仕様の Windows での確認の手順 4) に進みます。
- 2026-12-11 17:29: porter の観測の 1 回目 (c-mod-sub-win、2026-12-11 17:28:43)。`porterSendRecvTest` の make は成功しましたが、実行ファイルをリポジトリの外へコピーしたため、SetUp の `findWorkspaceRoot()` が `.workspaceRoot` を見つけられずに失敗しました。`0.0.0.0` での待ち受けまで進んでいないため、観測は成立していません。リポジトリ内の同じ `bin` に新しい名前でコピーして、改めて実行するよう依頼しました。
- 2026-12-11 17:29: porter の観測の 2 回目 (c-mod-sub-win、2026-12-11 17:29:24 から 17:29:25)。`porterSendRecvTest` を同じ `bin` に新しい名前でコピーして実行し、成功しました (コピーは削除済み)。ただし、`0.0.0.0` で待ち受けるのはテストの実行ファイルではなく、子プロセスの `app/porter/prod/cbin/porter-test.exe` (2026-12-10 20:27:10 のビルド、これまでのテストでも起動済み) でした。Firewall がこの実行ファイルを判定済みであれば確認画面は出ないため、この観測では新しい実行ファイルでの振る舞いは分かりません。
- 2026-12-11 17:34: 2 回目の観測 (17:29:24) で、確認画面は出ていないとユーザーが報告しました (c-mod-sub-win が稼働する Windows の端末)。`porter-test.exe` を新しい名前でコピーし、`0.0.0.0` で待ち受ける設定で単独に起動する観測を c-mod-sub-win に依頼します。
- 2026-12-11 17:35: `porter-test.exe` を新しい名前 `porter-test_p01e.exe` で単独に起動し `0.0.0.0` で待ち受けさせたところ、Firewall の確認画面が出たことを、ユーザーが画面の写真で報告しました。最終仕様の手順 4 に従い、残課題一覧に BL-003 として記録しました。
- 2026-12-11 17:36: c-mod-sub-win の報告で、`porter-test_p01e.exe` は UDP で `0.0.0.0:24710` に bind しており (TCP の待ち受けはなし)、コピーと設定ファイルは削除済みと確認しました。BL-003 の記載を合わせました。作業 4.3、4.6、4.7 を完了とし、4.8 に進みます。
- 2026-12-11 17:36: 受入条件の 7 項目をすべて満たすことを確かめ、対策元の porter の BL-001 と general の BL-026 を「対応済み」にしました。簡易 ADR の最終確認と残課題一覧の整理 (BL-001 から BL-003) を終えました。第 3 ゲートは、推進計画の全案件の完了時にまとめて提示します。
- 2026-12-11 17:39: `porter-test_p01e.exe` の確認画面で、ユーザーが「キャンセル」を選びました。削除済みのコピーのパスに対するブロックの規則が Windows に残ります (最終仕様のとおり、規則の片付けは行いません)。
