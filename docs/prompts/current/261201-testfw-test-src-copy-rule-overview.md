<!--
生成元: agree-before-implement スキル
文書種別: 全体管理文書 (overview)
最終更新日時: 2026-12-04 14:04:00 JST
最終更新エージェント: claude code (Opus 5.5。一括進行の統括 session_01KJc53RVYNGgfcitng7LYAm)
稼働 OS: Linux (WSL)
上流文書: なし (2026-12-01 の対話でのユーザーの決定から開始した案件です)。
下流文書: `261201-testfw-test-src-copy-rule-discussion.md` (検討用 Markdown)、`261201-testfw-test-src-copy-rule-lightadr.md` (簡易 ADR)、`261201-testfw-test-src-copy-rule-design.md` (最終仕様)、`261201-testfw-test-src-copy-rule-backlog.md` (残課題一覧)。未作成の場合や、削除されている場合があります。
関連案件: `../../../../makefw/docs/prompts/current/261201-makefw-test-src-copy-regeneration-overview.md` (makefw 側の再発防止策 (案 A) の全体管理文書)。削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。この文書と、ユーザーが編集した最新の検討用 Markdown を読み直し、作業 WBS の `← **CURRENT**` の項目から再開します。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。`← **CURRENT**` の項目は処理が中止された項目である場合があり、どこまで進んでいたかは文書だけでは分かりません。対象成果物の内容を確認して実施済みの範囲を特定してから、作業を再開してください。`← **CURRENT**` がなく、作業 WBS がすべて完了 (✅) であれば、この案件の合意フローは完了しています。
-->

# 261201 テスト ソース複製の編集規則 全体管理

ファイル名: `261201-testfw-test-src-copy-rule-overview.md`

この文書は、案件の識別、作業 WBS、対象範囲、確認状況、経緯を管理します。質問と回答の本文は検討用 Markdown (`261201-testfw-test-src-copy-rule-discussion.md`) に、決定事項は簡易 ADR (`261201-testfw-test-src-copy-rule-lightadr.md`) に記載し、この文書には重複して記載しません。

関連案件: makefw の複製の規則を、ビルドのたびに製品と一致させる案件 (案 A) は、[261201 テスト ソース複製の再生成 全体管理](../../../../makefw/docs/prompts/current/261201-makefw-test-src-copy-regeneration-overview.md) で管理します。

## 案件の識別

検討 ID: `261201-testfw-test-src-copy-rule`

検討用 Markdown の版: 2

状態: 完了 (2026-12-04、第 3 ゲート通過。ユーザーが対話で一括進行の 8 案件の成果物を承認)

## 作業 WBS と進捗管理

この案件の作業 WBS です。各ゲートの通過・承認および作業の進行に従って、小項目 (末端項目) 1 件ごとに着手直前と完了直後に都度この文書を更新します。決定事項は、Q を解決済みにした時点、またはユーザーが決定を明示した時点で簡易 ADR へ反映します。見送りの決定や範囲外の気付きは、生じた時点で残課題一覧 (`261201-testfw-test-src-copy-rule-backlog.md`) に追記します。

凡例: ⏸️ 未着手、🔄 実施中、🚫 ブロック中、⚠️ 要注意、✅ 完了。現在取り組んでいる項目の末尾に `← **CURRENT**` を付けます。

- ✅ 1. 検討用 Markdown のための情報収集と質問の実施
    - ✅ 1.1. 前提条件と要求事項の調査 (`framework/testfw/AGENTS.md`、`framework/testfw/docs/how-to-test.md`、`framework/makefw/docs/makeparts.md` の「TEST_SRCS / ADD_SRCS の留意事項」、ルートの `AGENTS.md`、`app/general/docs/agents-and-skills-guideline.md`、`create-unit-test` スキル)
    - ✅ 1.2. 課題・論点の抽出と明確化のための確認項目 ([Q-001](261201-testfw-test-src-copy-rule-discussion.md#q-001-testfw-の文書での規則の置き場所) から [Q-006](261201-testfw-test-src-copy-rule-discussion.md#q-006-create-unit-test-スキルへの参照の追加)) の作成
    - ✅ 1.3. Q&A ターン 1 のユーザー回答の受付と記録 (2026-12-01 18:58:11 JST、Tetsuo Honda)
    - ✅ 1.4. 回答に基づく前提・制約の検証、簡易 ADR への決定事項の反映 (LADR-003 から LADR-005)、WBS の見直し
- ✅ 2. 前提合意と残懸念の解消 (第 1 ゲート: 最終仕様作成への着手)
    - ✅ 2.1. 全論点に対する未解決事項および質問の解消確認
    - ✅ 2.2. 方針・前提条件の合意確定 (簡易 ADR の決定事項と、根拠となった解決済み Q の回答またはユーザーの明示的な指示との一致を確認)
- ✅ 3. 最終決定事項 (最終仕様) の作成と承認の受付
    - ✅ 3.1. `261201-testfw-test-src-copy-rule-design.md` の作成
    - ✅ 3.2. 最終仕様における受入条件と整合性の確認 (簡易 ADR の LADR-001、LADR-003 から LADR-005 と作業単位 U1 から U7 の対応、変更前の文面と行番号の照合、リンク先の節の存在)
    - ✅ 3.3. 対話セッションにおける最終仕様の承認の受付 (第 2 ゲート: 作業着手の合意)。2026-12-02 の対話で、ユーザーが承認
- ✅ 4. 承認された最終仕様に従った作業の実施
    - ✅ 4.1. 先行して反映する単位 (makefw の案件を待たない)
        - ✅ 4.1.1. U1: `framework/testfw/docs/how-to-test.md` への規則と見分け方の追記、inject の節の注記の修正
        - ✅ 4.1.2. U2: `framework/testfw/AGENTS.md` の既存の規則の書き換え
        - ✅ 4.1.3. U3: ルートの `AGENTS.md` の自動生成物の項目への追記 (c-modernization-kit 側の変更)
        - ✅ 4.1.4. U4: `app/general/.agents/skills/create-unit-test/SKILL.md` への参照の追記 (c-modernization-kit 側の変更。Windows 側での `make skills` を含む)
        - ✅ 4.1.5. U5: 先行する単位の機械的検証 (変更した Markdown ごとの `text_style_jp.py`、リンク先の節の存在確認)
    - ✅ 4.2. makefw の案件の実装と同時に反映する単位
        - ✅ 4.2.1. U6: `framework/testfw/docs/how-to-test.md` への「編集した場合の結果」の追記 (依存: makefw の案件 `261201-makefw-test-src-copy-regeneration` の実装と局所テストの完了)
        - ✅ 4.2.2. U7: U6 の機械的検証
    - ✅ 4.3. 受入条件への適合確認 (全作業の完了確認)
    - ✅ 4.4. 簡易 ADR の最終確認
    - ✅ 4.5. 残課題一覧の再構築と整理 (残課題なし。残課題一覧は作成しない)
- ✅ 5. 成果物の承認の受付 (第 3 ゲート)
    - ✅ 5.1. 成果物・検証結果・残課題の提示
    - ✅ 5.2. 対話セッションにおける成果物の承認の受付 (「承認」または「完了」の受領によるスキル完了) (2026-12-04、ユーザーが対話で承認)

## 対象と参照資料

対象成果物: testfw の文書 (`docs/how-to-test.md`) と `AGENTS.md` に、「テストのディレクトリへ引き込んだソースの複製 (とリンク) は生成物であり、直すなら製品ソース、`*.inject.c`、`*.filter.sh` を直す」旨の規則を明記すること。Q-002 と Q-006 の回答により、ルートの `AGENTS.md` と `create-unit-test` スキルを対象に加えました。

今回の対象範囲:

- 規則の明記 (案 C。2026-12-01 の対話でユーザーが採用を決定。[LADR-001](261201-testfw-test-src-copy-rule-lightadr.md#ladr-001-複製は生成物であると-testfw-に明記する))
- 対象外: makefw の複製の規則の変更 (関連案件で扱う)、複製の読み取り専用化 (案 B)、複製の末尾への編集禁止コメント (案 D)、app/porter の文書

書き込み可能な検討文書: この文書、検討用 Markdown (`261201-testfw-test-src-copy-rule-discussion.md`)、簡易 ADR (`261201-testfw-test-src-copy-rule-lightadr.md`)、残課題一覧 (`261201-testfw-test-src-copy-rule-backlog.md`)

参照資料と版 (2026-12-01 時点の作業ツリー):

- `framework/testfw/AGENTS.md` の「注意点」 (既存の規則: 「`TEST_SRCS` / `ADD_SRCS` で取り込まれたソースは、ビルド ディレクトリのリンクやコピーではなく、指定元の実体ファイルを変更してください」)
- `framework/testfw/docs/how-to-test.md` の「単体テストのソース ファイルを指定する方法」と「ファイル内に閉じた関数は inject で到達させる」
- `framework/makefw/docs/makeparts.md` の「TEST_SRCS / ADD_SRCS の留意事項」 (分類表と「ビルド ディレクトリ内のファイルを直接変更しないこと」)
- ルートの `AGENTS.md` の「AGENTS.md の適用範囲」と「共通の実装条件」 (自動生成された成果物の手動変更の禁止)
- `app/general/docs/agents-and-skills-guideline.md` (AGENTS.md と SKILL.md に規範本文を重複して記載しない規則)
- `app/general/.agents/skills/create-unit-test/SKILL.md` (`.claude/skills/create-unit-test` の正本)

## 観点別の確認

| 観点 | 状態 | 根拠・関連 Q |
| --- | --- | --- |
| 目的・利用者 | 確認済み | 目的は、app のテストのディレクトリで作業するエージェントと開発者が、引き込んだソースの複製を編集せず、生成元を直すようにすることです。2026-12-01 の対話で、ユーザーが案 C の採用を決定しました ([LADR-001](261201-testfw-test-src-copy-rule-lightadr.md#ladr-001-複製は生成物であると-testfw-に明記する))。 |
| 範囲・境界 | 確認済み | testfw の `AGENTS.md` にはすでに同趣旨の規則がありますが、`framework/testfw/` 配下の作業にだけ適用され、事例の作業対象 (`app/cplat/test/...`) には適用されません。testfw の外へは、ルートの `AGENTS.md` ([Q-002](261201-testfw-test-src-copy-rule-discussion.md#q-002-app-で作業するエージェントへ規則を届ける場所)) と `create-unit-test` スキル ([Q-006](261201-testfw-test-src-copy-rule-discussion.md#q-006-create-unit-test-スキルへの参照の追加)) で届けます ([LADR-004](261201-testfw-test-src-copy-rule-lightadr.md#ladr-004-testfw-の外へ規則を届ける場所))。各 app の `AGENTS.md` には記載しません。どちらも c-modernization-kit (ルートのリポジトリ) の変更を伴います。 |
| 入力・根拠 | 確認済み | 参照資料は上記のとおりです。引き込んだソースの名前は、テストのディレクトリの `.gitignore` に `/shutdown.c` のように列挙されます (`app/cplat/test/src/libcplatTest/runtime/shutdownTest/.gitignore` で確認)。 |
| 整合性・依存関係 | 確認済み | 規則の詳細の正本は、複製の仕組みを持つ makefw の `docs/makeparts.md` です。`app/general/docs/agents-and-skills-guideline.md` により、AGENTS.md と SKILL.md には規範本文を重複させず、参照先を示します。testfw の `AGENTS.md` は既存の 1 行を書き換え (inject ファイルとフィルター ファイルを生成元として明記)、新しい行を重複して加えません。`how-to-test.md` の inject の節の古い注記は、この案件で直します ([Q-004](261201-testfw-test-src-copy-rule-discussion.md#q-004-inject-の節にある古い注記の扱い)、[LADR-003](261201-testfw-test-src-copy-rule-lightadr.md#ladr-003-how-to-testmd-への規則の記載))。makefw の案件との反映順序は、規則と見分け方を先行し、「編集した場合の結果」を makefw の実装と同時とします ([Q-005](261201-testfw-test-src-copy-rule-discussion.md#q-005-makefw-の案件との反映順序)、[LADR-005](261201-testfw-test-src-copy-rule-lightadr.md#ladr-005-makefw-の案件との反映順序))。makefw の案件は 2026-12-01 の時点で検討中 (作り直しの判定の方式を確認中) であり、「編集した場合の結果」を反映する単位は、makefw の実装後の動作と文面の一致を確かめてから着手します。フィルター ファイルの名前は、Q-001 の例文の `<対象ソース名>.filter.sh` ではなく、makefw の規則に合わせて `<対象ソース名>.c.filter.sh` と記載します。 |
| 実現性・例外 | 確認済み | 文書だけの変更であり、実現上の制約はありません。Linux ではスキルの射影 (`.claude/skills/`) が正本へのシンボリック リンクのため、SKILL.md を変更しても同期の作業は不要です。Windows の射影はコピーのため、Windows 側で `make skills` による同期が必要です (`app/general/docs/skill-sync.md`)。 |
| 受入条件・検証 | 確認済み | 文書だけの変更のため、ルートの `AGENTS.md` の「変更後の確認」に従い、変更した Markdown ごとに `text_style_jp.py --dry-run` と `--in-place` を実行し、追加したリンクの節が存在することを確認します。記載先が確定したため ([Q-001](261201-testfw-test-src-copy-rule-discussion.md#q-001-testfw-の文書での規則の置き場所)、[Q-002](261201-testfw-test-src-copy-rule-discussion.md#q-002-app-で作業するエージェントへ規則を届ける場所)、[Q-006](261201-testfw-test-src-copy-rule-discussion.md#q-006-create-unit-test-スキルへの参照の追加))、受入条件を下記の「対象成果物と合意版」に設定しました。変更前の 4 つの対象ファイルは、`text_style_jp.py --dry-run` の指摘が 0 件です (2026-12-01 に確認)。 |

## 質問一覧

各 Q の本文は検討用 Markdown にあります。

| Q-ID | 論点 | 状態 | 依存・関連 | 反映先の決定 |
| --- | --- | --- | --- | --- |
| [Q-001](261201-testfw-test-src-copy-rule-discussion.md#q-001-testfw-の文書での規則の置き場所) | testfw の文書での規則の置き場所 | 解決済み | Q-003 | LADR-003 |
| [Q-002](261201-testfw-test-src-copy-rule-discussion.md#q-002-app-で作業するエージェントへ規則を届ける場所) | app で作業するエージェントへ規則を届ける場所 | 解決済み | Q-006 | LADR-004 |
| [Q-003](261201-testfw-test-src-copy-rule-discussion.md#q-003-規則に添える説明の粒度) | 規則に添える説明の粒度 | 解決済み | Q-001、Q-005 | LADR-003 |
| [Q-004](261201-testfw-test-src-copy-rule-discussion.md#q-004-inject-の節にある古い注記の扱い) | inject の節にある古い注記の扱い | 解決済み | Q-001 | LADR-003 |
| [Q-005](261201-testfw-test-src-copy-rule-discussion.md#q-005-makefw-の案件との反映順序) | makefw の案件との反映順序 | 解決済み | Q-003 | LADR-005 |
| [Q-006](261201-testfw-test-src-copy-rule-discussion.md#q-006-create-unit-test-スキルへの参照の追加) | create-unit-test スキルへの参照の追加 | 解決済み | Q-002 | LADR-004 |

## 対象成果物と合意版

最終決定事項 (最終仕様) の設計書: `261201-testfw-test-src-copy-rule-design.md`

検討用 Markdown の合意版 (第 1 ゲート): 版 2 (2026-12-01。Q-001 から Q-006 がすべて解決済み)

最終仕様 (design.md) の合意版 (第 2 ゲート): 2026-12-01 作成版 (2026-12-02、対話で承認)

更新予定の成果物: `framework/testfw/docs/how-to-test.md`、`framework/testfw/AGENTS.md`、ルートの `AGENTS.md`、`app/general/.agents/skills/create-unit-test/SKILL.md`

受入条件:

- `how-to-test.md` の「単体テストのソース ファイルを指定する方法」の末尾に、規則、見分け方、makeparts.md の「ビルド ディレクトリ内のファイルを直接変更しないこと」へのリンクを持つ段落があること。makefw の案件の実装の後は、「編集した場合の結果」の 1 文が加わっていること。
- `how-to-test.md` の inject の節の注記から、古い 2 文目 (ビルド ディレクトリのファイルを手で削除する手順) がなくなっていること。
- `framework/testfw/AGENTS.md` の既存の規則が、引き込んだソースは生成物であること、および生成元 (指定元の実体ファイル、inject ファイル、フィルター ファイル) を示していること。規則の行が増えていないこと。
- ルートの `AGENTS.md` の自動生成物の項目に、「`app/<name>/test/` 配下のテスト ディレクトリ」と場所を明示した文と、`how-to-test.md` への参照があること。
- `create-unit-test` スキルの箇条書きに、引き込んだソースの内容を変える場合の参照先が 1 行あること。規範本文を再掲していないこと。
- 追加したリンクの先の節が存在すること。変更した Markdown の `text_style_jp.py --dry-run` の指摘が 0 件であること。

## 経緯

| 日時 (JST) | 出来事 | 内容・参照先 |
| --- | --- | --- |
| 2026-12-01 | 再発防止策の決定 | 対話で、ユーザーが案 A (makefw) と案 C (testfw) の採用、案 B と案 D の不採用を決定 ([LADR-001](261201-testfw-test-src-copy-rule-lightadr.md#ladr-001-複製は生成物であると-testfw-に明記する)、[LADR-002](261201-testfw-test-src-copy-rule-lightadr.md#ladr-002-読み取り専用化と編集禁止コメントを採用しない)) |
| 2026-12-01 09:51 | 案件の開始 | 全体管理文書、検討用 Markdown (版 1、Q-001 から Q-006)、簡易 ADR を作成 |
| 2026-12-01 18:58 | ターン 1 の回答 | ユーザーが Q-001 から Q-006 に回答して保存 |
| 2026-12-01 19:45 | 第 1 ゲートの通過 | Q-001 から Q-006 を解決済みとし、LADR-003 から LADR-005 を追加 (版 2)。残懸念がないことを確認し、最終仕様の作成に着手。作業 WBS の 4 を、先行する単位と makefw の実装と同時の単位に再構成 |
| 2026-12-01 19:55 | 最終仕様の作成 | `261201-testfw-test-src-copy-rule-design.md` を作成 (作業単位 U1 から U7)。第 2 ゲートの承認待ち |
| 2026-12-02 | 第 2 ゲートの通過 | 対話で、ユーザーが最終仕様を承認 (makefw 側の案件と同時)。作業の実施に着手 |
| 2026-12-02 | 先行する単位の反映 | U1 から U5 を反映 (testfw f07a930 までと、ルート 5251ad7e で push) |
| 2026-12-02 05:45 | makefw の実装と同時の単位の反映 | makefw 側の案件の U6 (Linux の局所テスト) の成功を確認し、U6 と U7 を実施。受入条件への適合と簡易 ADR を確認し、第 3 ゲートの手前で停止 |
| 2026-12-02 | CI の確認 | U6 を testfw 54e178a、ルート 1ed57c5f として push し、ルートの CI (実行 46748364797) の全ジョブが成功 |

## 反映と検証の記録

対応箇所:

- U1、U2: `framework/testfw/docs/how-to-test.md` (規則と見分け方、inject の節の注記)、`framework/testfw/AGENTS.md` (既存の規則の書き換え)
- U3、U4: ルートの `AGENTS.md` (自動生成物の項目)、`app/general/.agents/skills/create-unit-test/SKILL.md` (参照の 1 行)
- U6: `framework/testfw/docs/how-to-test.md` の「単体テストのソース ファイルを指定する方法」の末尾の段落へ「複製を直接変更しても、次のビルドで生成し直されて変更は失われます。」を 1 行追記

検証結果:

- U6 の着手の条件: makefw 側の案件の作業 WBS で U1 から U6 が完了し、`source_classification_selftest.py` の 7 段階がすべて PASS (2026-12-02 05:35、Linux)。makefw 側の受入条件に、手編集した複製が警告の後に生成した内容へ戻ることが含まれ、局所テストの `regeneration of copied sources` が確認していることを確かめました。
- U6 の検証コマンド: 追記した文の出現が 1 件、`how-to-test.md` の差分が追記 1 行だけ。
- U7: `text_style_jp.py` の `--dry-run` の出力が空 (`--in-place` も変更なし)。`makeparts.md` の「ビルド ディレクトリ内のファイルを直接変更しないこと」の記載 (警告を表示してコピーを作り直し、直接加えた変更は失われる) と、追記した文が食い違わないことを目で確かめました。
- 受入条件: 「対象成果物と合意版」の 6 項目すべてに適合 (段落の内容は最終仕様の「完成の姿」と一致)。
- CI: U6 を取り込んだルート 1ed57c5f (testfw 54e178a、makefw df3c627 の実装を含む) の CI (実行 46748364797) の全ジョブが成功。warnings-summary の注釈と `*-warns` の成果物はありません。

未完了項目: なし。Windows 側の `make skills` (U4 の射影の同期) は先行する単位で実施済みです。
