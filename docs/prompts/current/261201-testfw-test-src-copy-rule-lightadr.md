<!--
生成元: agree-before-implement スキル
文書種別: 簡易 ADR (lightadr)
最終更新日時: 2026-12-01 19:16:22 JST
最終更新エージェント: claude code
稼働 OS: Linux (WSL)
上流文書: `261201-testfw-test-src-copy-rule-overview.md` (全体管理文書)、`261201-testfw-test-src-copy-rule-discussion.md` (検討用 Markdown)。いずれも削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その再開手順に従って進行位置を確認します。存在しない場合は、この文書を単体の決定事項の記録として扱います。この文書は正式な ADR ではありません。正式な ADR への転記はユーザーが必要時に行うため、エージェントは依頼なしに転記や正式な ADR の作成・更新を行わないでください。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261201 テスト ソース複製の編集規則 簡易 ADR

ファイル名: `261201-testfw-test-src-copy-rule-lightadr.md`

この文書は、検討で得られた事実、ユーザーの選択とコメント、およびそれらに基づく決定事項を、決定 1 件ごとにまとめた簡易 ADR (Architecture Decision Record: 設計判断の記録) です。正式な ADR ではなく、対案の比較や決定の影響の評価は記載していません。  
各決定の「決定」は、方針が変わるたびに書き換え、常に最新の決定だけを示します。変更の推移は「経緯」に時系列で記録します。

## 決定事項一覧

| 決定 ID | 題名 | 最終更新日 | 源泉 |
| --- | --- | --- | --- |
| [LADR-001](#ladr-001-複製は生成物であると-testfw-に明記する) | 複製は生成物であると testfw に明記する | 2026-12-01 | 2026-12-01 の対話でのユーザーの決定 |
| [LADR-002](#ladr-002-読み取り専用化と編集禁止コメントを採用しない) | 読み取り専用化と編集禁止コメントを採用しない | 2026-12-01 | 2026-12-01 の対話でのユーザーの決定 |
| [LADR-003](#ladr-003-how-to-testmd-への規則の記載) | how-to-test.md への規則の記載 | 2026-12-01 | [Q-001](261201-testfw-test-src-copy-rule-discussion.md#q-001-testfw-の文書での規則の置き場所)、[Q-003](261201-testfw-test-src-copy-rule-discussion.md#q-003-規則に添える説明の粒度)、[Q-004](261201-testfw-test-src-copy-rule-discussion.md#q-004-inject-の節にある古い注記の扱い) |
| [LADR-004](#ladr-004-testfw-の外へ規則を届ける場所) | testfw の外へ規則を届ける場所 | 2026-12-01 | [Q-002](261201-testfw-test-src-copy-rule-discussion.md#q-002-app-で作業するエージェントへ規則を届ける場所)、[Q-006](261201-testfw-test-src-copy-rule-discussion.md#q-006-create-unit-test-スキルへの参照の追加) |
| [LADR-005](#ladr-005-makefw-の案件との反映順序) | makefw の案件との反映順序 | 2026-12-01 | [Q-005](261201-testfw-test-src-copy-rule-discussion.md#q-005-makefw-の案件との反映順序) |

## LADR-001 複製は生成物であると testfw に明記する

決定者: Tetsuo Honda  
最終更新日: 2026-12-01

### 背景と課題

makefw がテストのディレクトリへ複製したソースを、エージェントが製品ソースの代わりに直接編集し、ローカルのテストが製品と異なるコードで成功して、CI でだけ失敗しました。makefw 側の対策 (案 A) に加えて、作業者が複製を編集しないよう、testfw 側に規則を明記する必要がありました。

### 得られた事実

- 2026-11-30〜12-01 の時刻型の移行 (app/cplat の `261129-clock-time-types` 案件) で、エージェントが app/cplat の `libcplatTest` 配下にある複製 6 ファイル (`symLoaderResolveTest/sym_loader_resolve.c`、`memoryLockTest/memory_lock.c`、`shutdownTest/shutdown.c`、`pinnedPromptTest/pinned_prompt.c`、`trace_fileTest/trace_file.c`、`argparserTest/argparser.c`) を直接編集しました。`shutdown.c` の退行を CI でだけ検出しました。app/porter でも `potrFlowControlTest/potr_flow_control.c` の複製がコメントだけ古いまま残っていました (2026-12-01 の対話でユーザーと確認した事実)。
- `framework/testfw/AGENTS.md` には、引き込んだソースの指定元を変更する旨の規則がすでにあります。ルートの `AGENTS.md` の「AGENTS.md の適用範囲」により、この規則は `framework/testfw/` 配下の作業にだけ適用されます。

### 決定

testfw の文書と `AGENTS.md` に、「`TEST_SRCS` の複製 (引き込んだソース) は生成物であり、直すなら製品ソース、`*.inject.c`、`*.filter.sh` を直す」旨の規則を明記します (案 C)。makefw の複製の規則の変更 (案 A) は、関連案件 `261201-makefw-test-src-copy-regeneration` で扱います。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-01 | 対話でのユーザーの決定 | 案 A (makefw) と案 C (testfw) を採用する | 複数リポジトリにまたがるため、makefw と testfw の prompts に観点ごとの案件ファイルを作成する | 新規に決定 |

## LADR-002 読み取り専用化と編集禁止コメントを採用しない

決定者: Tetsuo Honda  
最終更新日: 2026-12-01

### 背景と課題

複製の手編集を防ぐ手段として、複製を読み取り専用にする案 (案 B) と、複製の末尾に編集禁止のコメントを付ける案 (案 D) も候補に挙がりました。採否を決める必要がありました。

### 得られた事実

- 案 B は、Windows で複製の置換や削除と衝突する恐れがあります (2026-12-01 の対話でユーザーと確認した事実)。

### 決定

案 B (生成後に複製を読み取り専用にする) と案 D (複製の末尾に編集禁止コメントを付ける) は採用しません。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-01 | 対話でのユーザーの決定 | 案 B と案 D を採用しない | 案 B は Windows で置換や削除と衝突する恐れがある | 新規に決定 |

## LADR-003 how-to-test.md への規則の記載

決定者: Tetsuo Honda  
最終更新日: 2026-12-01

### 背景と課題

テストを書く人が最初に読む `framework/testfw/docs/how-to-test.md` には、引き込んだソースを編集しない規則がありません。規則をどの節に置くか、規則のほかに何を添えるか、同じ話題の古い注記を直すかを決める必要がありました。

### 得られた事実

- `how-to-test.md` で引き込みを扱う節は、「単体テストのソース ファイルを指定する方法」 (すべての引き込みに共通) と、「ファイル内に閉じた関数は inject で到達させる」 (inject ファイルを置くと複製になること) の 2 つです。Windows では、inject ファイルがなくても引き込むソースがすべて複製になります (`framework/makefw/makefiles/_collect_srcs.mk` の 126 行目から 130 行目)。
- 引き込んだソースの名前は、テスト ディレクトリの `.gitignore` に `/shutdown.c` のように列挙されます (`app/cplat/test/src/libcplatTest/runtime/shutdownTest/.gitignore`)。
- inject の節の注記の 2 文目 (「以前に inject なしでビルドした痕跡が残っている場合は … 当該ファイルを削除してから再実行してください」) は、現在の動作と一致しません。2026-11-25 の makefw の案件で、以前のリンクが自動でコピーへ置き換わるようになったためです (`framework/makefw/docs/makeparts.md` の「ビルド システムによるソース ファイルの分類」)。
- フィルター ファイルの名前は `<ソース ファイル名>.filter.sh` です (`framework/makefw/makefiles/makesrc_c_cpp.mk` の 544 行目。実例は `app/porter/test/src/integration/tcpServerPreforkTest/tcpServer.c.filter.sh`)。

### 決定

`how-to-test.md` の「単体テストのソース ファイルを指定する方法」の末尾に段落を追記し、詳細は makeparts.md の「ビルド ディレクトリ内のファイルを直接変更しないこと」へリンクします。段落には、規則 (引き込んだソースはビルドが生成するファイルであり、変更する場合は指定元のソース、inject ファイル、フィルター ファイルを変更する)、見分け方 (テスト ディレクトリの `.gitignore` の列挙)、編集した場合の結果を記載します。  
「ファイル内に閉じた関数は inject で到達させる」の注記は、古い 2 文目を削除して 1 文目だけを残します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-01 18:58 | [Q-001](261201-testfw-test-src-copy-rule-discussion.md#q-001-testfw-の文書での規則の置き場所) | A: 「単体テストのソース ファイルを指定する方法」に段落を追記し、詳細は makeparts.md へリンクする | なし | 新規に決定 |
| 2026-12-01 18:58 | [Q-003](261201-testfw-test-src-copy-rule-discussion.md#q-003-規則に添える説明の粒度) | A: 規則に、見分け方 (`.gitignore` の列挙) と、編集した場合の結果を添える | なし | 決定を補足 (段落の内容) |
| 2026-12-01 18:58 | [Q-004](261201-testfw-test-src-copy-rule-discussion.md#q-004-inject-の節にある古い注記の扱い) | A: この案件で、古い 2 文目を削除して注記を現在の動作に合わせる | なし | 決定を補足 (注記の修正) |

## LADR-004 testfw の外へ規則を届ける場所

決定者: Tetsuo Honda  
最終更新日: 2026-12-01

### 背景と課題

`framework/testfw/AGENTS.md` の規則は、`framework/testfw/` 配下の作業にだけ適用されます。事例の作業対象 (app のテスト ディレクトリ) で作業するエージェントへ規則を届けるため、testfw の外のどこに記載するかを決める必要がありました。

### 得られた事実

- ルートの `AGENTS.md` の「AGENTS.md の適用範囲」により、`AGENTS.md` は、それが置かれたディレクトリの配下にだけ適用されます。
- ルートの `AGENTS.md` の「共通の実装条件」には、「ビルド・ツールにより自動生成された成果物は、手動変更の対象外とします」という規則があります (98 行目)。テスト ディレクトリにある複製は通常の `.c` ファイルであり、自動生成物であることは見た目では分かりません。
- `create-unit-test` スキル (`app/general/.agents/skills/create-unit-test/SKILL.md`) は、`how-to-test.md` の該当節を案内しますが、引き込んだソースを編集しない規則には触れていません。`app/general/docs/agents-and-skills-guideline.md` により、SKILL.md には規範本文を再掲せず、参照する正本の節と読む条件だけを示します。

### 決定

ルートの `AGENTS.md` の「共通の実装条件」の自動生成物の項目に、引き込んだソースも自動生成物である旨と参照先を加えます。この文では、対象の場所を「`app/<name>/test/` 配下のテスト ディレクトリ」と明示します。  
`create-unit-test` スキルの既存の箇条書きに、引き込んだソースの内容を変える場合の参照先を 1 行加えます。  
各 app の `AGENTS.md` には記載しません。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-01 18:58 | [Q-002](261201-testfw-test-src-copy-rule-discussion.md#q-002-app-で作業するエージェントへ規則を届ける場所) | A: ルートの `AGENTS.md` の自動生成物の項目に、引き込んだソースも自動生成物である旨と参照先を加える | 「テストのディレクトリ」が抽象的なので、`app/{app名}/test/` 配下のテストのディレクトリのように明確にしたほうがいい (c-modernization-kit はサンプルであり、prod 配下は構成が変わり得る。その際にテスト ディレクトリがない場合も考えると、あればわかる、という状況は回避したい) | 新規に決定 |
| 2026-12-01 18:58 | [Q-006](261201-testfw-test-src-copy-rule-discussion.md#q-006-create-unit-test-スキルへの参照の追加) | A: 既存の箇条書きに、引き込んだソースの内容を変える場合の参照先を 1 行加える | なし | 決定を補足 (スキルへの参照の追加) |

## LADR-005 makefw の案件との反映順序

決定者: Tetsuo Honda  
最終更新日: 2026-12-01

### 背景と課題

`how-to-test.md` に記載する「編集した場合の結果」 (複製を直接変更しても、次のビルドで生成し直されて変更は失われる) は、makefw の関連案件の実装の後にだけ事実になります。この案件の文書の変更を、makefw の案件の実装とどの順序で反映するかを決める必要がありました。

### 得られた事実

- 現在の makefw の複製の規則は、複製がコピー元、フィルター ファイル、inject ファイルより新しければ作り直しません (`framework/makefw/makefiles/makesrc_c_cpp.mk` の 543 行目から 570 行目)。そのため、複製を編集した後のビルドで、複製が作り直されない場合があります。
- makefw と testfw は別のサブモジュールであり、コミットも別になります。

### 決定

規則と見分け方は、makefw の案件を待たずに反映します。「編集した場合の結果」の記載は、makefw の案件 (`261201-makefw-test-src-copy-regeneration`) の実装と同時に反映します。

### 経緯

| 日時 (JST) | 源泉 | ユーザーの選択 | ユーザーのコメント | 決定への反映 |
| --- | --- | --- | --- | --- |
| 2026-12-01 18:58 | [Q-005](261201-testfw-test-src-copy-rule-discussion.md#q-005-makefw-の案件との反映順序) | A: 規則と見分け方は makefw の案件を待たずに反映し、「編集した場合の結果」の記載は makefw の案件の実装と同時に反映する | なし | 新規に決定 |
