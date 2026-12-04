<!--
生成元: agree-before-implement スキル
文書種別: 最終仕様 (design)
最終更新日時: 2026-12-01 19:16:22 JST
最終更新エージェント: claude code
稼働 OS: Linux (WSL)
上流文書: `261201-testfw-test-src-copy-rule-overview.md` (全体管理文書)、`261201-testfw-test-src-copy-rule-discussion.md` (検討用 Markdown)、`261201-testfw-test-src-copy-rule-lightadr.md` (簡易 ADR)。いずれも削除されている場合があります。
関連案件: `../../../../makefw/docs/prompts/current/261201-makefw-test-src-copy-regeneration-overview.md` (makefw 側の案件の全体管理文書)。削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その再開手順に従って進行位置を確認し、決定事項を簡易 ADR で、判断の経緯を検討用 Markdown の Q&A で確認します。存在しない場合は、この文書を単体の最終仕様として扱います。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261201 テスト ソース複製の編集規則 最終仕様

ファイル名: `261201-testfw-test-src-copy-rule-design.md`

## 目的と対象範囲

テスト ディレクトリへ `TEST_SRCS` / `ADD_SRCS` で引き込んだソース (リンクと複製) は、ビルドが生成するファイルです。  
作業者 (開発者とエージェント) が引き込んだソースを直接編集せず、生成元 (指定元のソース、inject ファイル、フィルター ファイル) を編集するように、規則を文書と指示へ明記します。

対象のファイルは次の 4 つです。

Table: 対象のファイル

| ファイル | 所有する Git ルート | 変更の内容 |
| --- | --- | --- |
| `framework/testfw/docs/how-to-test.md` | `framework/testfw` (サブモジュール) | 規則の段落の追記、inject の節の注記の修正 |
| `framework/testfw/AGENTS.md` | `framework/testfw` (サブモジュール) | 既存の規則の書き換え |
| `AGENTS.md` | c-modernization-kit (親リポジトリ) | 自動生成物の項目への追記 |
| `app/general/.agents/skills/create-unit-test/SKILL.md` | c-modernization-kit (親リポジトリ) | 参照の 1 行の追記 |

対象外:

- makefw の複製の規則と `framework/makefw/docs/makeparts.md` (makefw 側の案件で扱います)。
- 各 app の `AGENTS.md`、app/porter の文書。
- 複製の読み取り専用化、複製の末尾への編集禁止コメント。

## 用語

- 引き込んだソース: `makepart.mk` の `TEST_SRCS` / `ADD_SRCS` に指定し、ビルドがテスト ディレクトリへ配置したファイルです。Linux では、inject ファイルもフィルター ファイルもなければシンボリック リンク、どちらかがあれば複製になります。Windows では、すべて複製になります。
- inject ファイル: テスト ディレクトリに置く `<対象ソース名>.inject.c` です。`<対象ソース名>` は、拡張子を除いたソース ファイルの名前です。
- フィルター ファイル: テスト ディレクトリに置く `<対象ソース名>.c.filter.sh` (ソース ファイルの名前に `.filter.sh` を付けた名前) です。

> [!NOTE]
> フィルター ファイルの名前は、makefw の規則が参照する名前 (`framework/makefw/makefiles/makesrc_c_cpp.mk` の 544 行目の `$(1).filter.sh`。`$(1)` は拡張子を含むソース ファイルの名前) に合わせています。実例は `tcpServer.c.filter.sh` です。

## 共通の規則

- 作業者は、割り当てられた単位の対象ファイルだけを編集します。ステージ、コミット、スタッシュ、push は行いません。`git rm`、`git mv`、`git add -N` も使いません。
- コミットは、主エージェントがユーザーの許可を得て行います。コミットの単位は「反映の順序とコミットの単位」に従います。
- 作業者は make を実行しません。この案件の変更は文書だけであり、ビルドとテストは不要です。
- 各単位は、着手の直前に、対象ファイルに未コミットの変更がないことを確かめます。出力が空でない場合は、編集せずに主エージェントへ報告します。

```bash
# 親リポジトリのルートで実行する。出力が空であること
git -C framework/testfw status --short -- docs/how-to-test.md AGENTS.md
git status --short -- AGENTS.md app/general/.agents/skills/create-unit-test/SKILL.md
```

- Markdown の整形は、対象ファイルごとに `--dry-run` を先に実行し、指摘の内容を確かめてから `--in-place` を実行します。`text_style_jp.py` は、1 回の実行で 1 つのファイルだけを受け取ります。行末の半角空白 2 個は Markdown の強制改行であり、削除しません。
- この文書の行番号は、testfw 5778b41 と親リポジトリ d9201f97 の時点のものです。編集の位置は、行番号ではなく、各単位に記載した「変更前」の文面で特定します。「変更前」の文面が対象ファイルに見つからない場合は、編集せずに主エージェントへ報告します。

## 作業単位の一覧

Table: 作業単位

| 単位 | 内容 | 対象ファイル | 依存 | 反映の時期 |
| --- | --- | --- | --- | --- |
| U1 | 規則と見分け方の追記、inject の節の注記の修正 | `framework/testfw/docs/how-to-test.md` | なし | 先行 |
| U2 | 既存の規則の書き換え | `framework/testfw/AGENTS.md` | U1 (リンク先の節) | 先行 |
| U3 | 自動生成物の項目への追記 | `AGENTS.md` | U1 (リンク先の節) | 先行 |
| U4 | 参照の 1 行の追記 | `app/general/.agents/skills/create-unit-test/SKILL.md` | U1 (参照先の節) | 先行 |
| U5 | 先行する単位の機械的検証 | U1 から U4 の対象ファイル | U1 から U4 | 先行 |
| U6 | 「編集した場合の結果」の追記 | `framework/testfw/docs/how-to-test.md` | U1、makefw 側の案件の実装と局所テストの完了 | makefw の実装と同時 |
| U7 | U6 の機械的検証 | `framework/testfw/docs/how-to-test.md` | U6 | makefw の実装と同時 |

U2、U3、U4 は対象ファイルが別であり、U1 の後に並行して実施できます。

## 先行して反映する単位

### U1 how-to-test.md への規則と見分け方の追記

- 対象ファイル: `framework/testfw/docs/how-to-test.md`
- 依存: なし

手順:

1. 「共通の規則」の未コミットの変更の確認を行います。
2. 「単体テストのソース ファイルを指定する方法」の節の末尾 (17 行目の次) に、段落を追記します。節の最後の行は、次の「変更前」の行です。この行の後に、空行を 1 行はさんで「追記する段落」を加えます。段落の後は、空行を 1 行はさんで、既存の `## カバレッジの基準` の見出しが続きます。

    変更前 (17 行目。変更しません):

    ```markdown
    詳細は [makepart.mk / makechild.mk / makelocal.mk の役割と使い分け](../../makefw/docs/makeparts.md#test_srcs--add_srcs-の留意事項) を参照してください。
    ```

    追記する段落 (1 行目から 3 行目の行末には、半角空白 2 個を置きます):

    ```markdown
    テスト ディレクトリへ引き込んだソース (リンクまたは複製) は、ビルドが生成するファイルです。  
    引き込んだソースの名前は、テスト ディレクトリの `.gitignore` に列挙されます。  
    変更する場合は、指定元のソース、`<対象ソース名>.inject.c`、`<対象ソース名>.c.filter.sh` を変更してください。  
    詳細は [makeparts.md](../../makefw/docs/makeparts.md#ビルド-ディレクトリ内のファイルを直接変更しないこと) を参照してください。
    ```

3. 「ファイル内に閉じた関数は inject で到達させる」の節の注記 (157 行目から 159 行目) から、2 文目の行を削除します。

    変更前:

    ```markdown
    > [!NOTE]
    > inject ファイルを配置すると、対象ソースはシンボリック リンクではなくコピーで引き込まれます。
    > 以前に inject なしでビルドした痕跡が残っている場合はシンボリック リンクのままとなり、コピーに失敗します。この場合はビルド ディレクトリの当該ファイルを削除してから再実行してください。
    ```

    変更後:

    ```markdown
    > [!NOTE]
    > inject ファイルを配置すると、対象ソースはシンボリック リンクではなくコピーで引き込まれます。
    ```

4. この単位では、上記の 2 か所のほかを変更しません。「複製を直接変更しても、次のビルドで生成し直されて変更は失われます。」の文は、この単位では加えません (U6 で加えます)。

受入条件:

- 追記した段落が、「単体テストのソース ファイルを指定する方法」の節の中 (`## カバレッジの基準` の見出しより前) に 1 つだけあること。
- 注記の 2 文目がなくなり、1 文目が残っていること。
- 変更の差分が、追記の 5 行 (空行 1 行と段落 4 行) と、削除の 1 行だけであること。

検証コマンド (親リポジトリのルートで実行):

```bash
# 1 が出力されること
grep -c 'テスト ディレクトリへ引き込んだソース (リンクまたは複製) は、ビルドが生成するファイルです。' framework/testfw/docs/how-to-test.md
grep -c '<対象ソース名>.c.filter.sh' framework/testfw/docs/how-to-test.md
grep -c 'inject ファイルを配置すると、対象ソースはシンボリック リンクではなくコピーで引き込まれます。' framework/testfw/docs/how-to-test.md

# 0 が出力されること (grep -c は 0 件のとき終了コード 1 を返すため、|| true で 0 に正規化する)
grep -c '以前に inject なしでビルドした痕跡' framework/testfw/docs/how-to-test.md || true
grep -c '生成し直されて変更は失われます' framework/testfw/docs/how-to-test.md || true

# 追記した段落の行番号が、「## カバレッジの基準」の行番号より小さいこと
grep -n 'ビルドが生成するファイルです。\|^## カバレッジの基準$' framework/testfw/docs/how-to-test.md

# 差分が追記 5 行と削除 1 行であること
git -C framework/testfw diff --stat -- docs/how-to-test.md
```

### U2 testfw の AGENTS.md の既存の規則の書き換え

- 対象ファイル: `framework/testfw/AGENTS.md`
- 依存: U1 (リンク先の節は既存ですが、参照先の内容が U1 で加わります)

手順:

1. 「共通の規則」の未コミットの変更の確認を行います。
2. 「注意点」の節の次の項目 (38 行目から 39 行目) を、「変更後」の文面に置き換えます。項目の数は増やしません。

    変更前:

    ```markdown
    - `TEST_SRCS` / `ADD_SRCS` で取り込まれたソースは、ビルド ディレクトリのリンクやコピーではなく、指定元の実体ファイルを変更してください。  
      詳細は [makeparts](../makefw/docs/makeparts.md) の「TEST_SRCS / ADD_SRCS の留意事項」を参照してください。
    ```

    変更後 (1 行目と 2 行目の行末には、半角空白 2 個を置きます):

    ```markdown
    - `TEST_SRCS` / `ADD_SRCS` でテスト ディレクトリへ引き込んだソース (リンクと複製) は、ビルドが生成するファイルです。  
      直接変更せず、指定元の実体ファイル、inject ファイル、フィルター ファイルを変更してください。  
      詳細は [テスト方法](docs/how-to-test.md#単体テストのソース-ファイルを指定する方法) と、[makeparts](../makefw/docs/makeparts.md) の「TEST_SRCS / ADD_SRCS の留意事項」を参照してください。
    ```

受入条件:

- 「注意点」の節の箇条書きの項目の数が、変更の前後で同じであること。
- 項目が、引き込んだソースが生成物であること、生成元 (指定元の実体ファイル、inject ファイル、フィルター ファイル)、参照先の 2 つを示していること。

検証コマンド (親リポジトリのルートで実行):

```bash
# 1 が出力されること
grep -c 'でテスト ディレクトリへ引き込んだソース (リンクと複製) は、ビルドが生成するファイルです。' framework/testfw/AGENTS.md
grep -c '直接変更せず、指定元の実体ファイル、inject ファイル、フィルター ファイルを変更してください。' framework/testfw/AGENTS.md

# 0 が出力されること
grep -c 'で取り込まれたソースは' framework/testfw/AGENTS.md || true

# 箇条書きの項目 (行頭がハイフンと半角空白の行) の数が、変更の前後で同じであること (2 つの数が同じ)
git -C framework/testfw show HEAD:AGENTS.md | grep -c '^- '
grep -c '^- ' framework/testfw/AGENTS.md
```

### U3 ルートの AGENTS.md の自動生成物の項目への追記

- 対象ファイル: `AGENTS.md` (親リポジトリのルート)
- 依存: U1

手順:

1. 「共通の規則」の未コミットの変更の確認を行います。
2. 「共通の実装条件」の節の最後の項目 (98 行目) の末尾に、同じ項目の続きとして 2 行を追記します。既存の行の文面は変えず、行末に半角空白 2 個を加えます。

    変更前:

    ```markdown
    - 外部由来の配布物 (外部 OSS や第三者ライブラリなど) およびビルド・ツールにより自動生成された成果物は、手動変更の対象外とします。自動生成された成果物に問題がある場合は、生成物を直接編集せず、その生成元 (生成スクリプト、テンプレート、元データなど) を修正してください。
    ```

    変更後 (1 行目と 2 行目の行末には、半角空白 2 個を置きます。2 行目と 3 行目の行頭は、半角空白 2 個のインデントです):

    ```markdown
    - 外部由来の配布物 (外部 OSS や第三者ライブラリなど) およびビルド・ツールにより自動生成された成果物は、手動変更の対象外とします。自動生成された成果物に問題がある場合は、生成物を直接編集せず、その生成元 (生成スクリプト、テンプレート、元データなど) を修正してください。  
      `app/<name>/test/` 配下のテスト ディレクトリへ `TEST_SRCS` / `ADD_SRCS` で引き込んだソース (リンクと複製) も、ビルドが生成する成果物です。  
      詳細は [テスト方法](framework/testfw/docs/how-to-test.md#単体テストのソース-ファイルを指定する方法) を参照してください。
    ```

3. ルートの `AGENTS.md` のほかの箇所は変更しません。

> [!IMPORTANT]
> 対象の場所は、「テストのディレクトリ」という抽象的な表現ではなく、「`app/<name>/test/` 配下のテスト ディレクトリ」と明示します。c-modernization-kit はサンプルであり、構成が変わりうるため、読み手が場所を自分で探し当てる前提にしないためです。パスの表記は、ルートの `AGENTS.md` の既存の表記 (`app/<name>`) に合わせます。

受入条件:

- 追記した 2 行が、自動生成物の項目の続き (同じ箇条書きの項目) になっていること。
- 場所が `app/<name>/test/` と明示されていること。
- 既存の項目の文面が変わっていないこと (行末の半角空白 2 個の追加だけ)。

検証コマンド (親リポジトリのルートで実行):

```bash
# 1 が出力されること
grep -c '^  `app/<name>/test/` 配下のテスト ディレクトリへ `TEST_SRCS` / `ADD_SRCS` で引き込んだソース (リンクと複製) も、ビルドが生成する成果物です。' AGENTS.md
grep -c '^  詳細は \[テスト方法\](framework/testfw/docs/how-to-test.md#単体テストのソース-ファイルを指定する方法) を参照してください。$' AGENTS.md

# 差分が、変更 1 行 (行末の空白の追加) と追記 2 行だけであること
git diff --stat -- AGENTS.md
git diff -- AGENTS.md
```

### U4 create-unit-test スキルへの参照の追記

- 対象ファイル: `app/general/.agents/skills/create-unit-test/SKILL.md` (スキルの正本。`.claude/skills/create-unit-test` と `.agents/skills/create-unit-test` は射影であり、直接編集しません)
- 依存: U1

手順:

1. 「共通の規則」の未コミットの変更の確認を行います。
2. 最初の箇条書きの 1 つ目の項目 (10 行目) の直後に、1 行を追記します。frontmatter (`name` と `description`) は変更しません。

    変更前 (10 行目。変更しません):

    ```markdown
    - 配置やビルド対象を変更する場合は `framework/testfw/docs/how-to-test.md` の `TEST_SRCS`、`ADD_SRCS`、main の扱いと、必要なら `app/general/docs/testing-tutorial.md` の配置例
    ```

    追記する行 (10 行目の次):

    ```markdown
    - テスト ディレクトリへ引き込んだソースの内容を変える場合は `framework/testfw/docs/how-to-test.md` の「単体テストのソース ファイルを指定する方法」 (引き込んだソースは生成物であり、指定元、inject ファイル、フィルター ファイルを変更する)
    ```

3. Linux では、射影 (`.claude/skills/create-unit-test`) が正本へのシンボリック リンクであることを確かめます。同期の作業は不要です。
4. Windows の射影はコピーです。Windows 側の作業ツリーへの反映の後に、Windows 側のセッションで `make skills` を実行する必要があることを、主エージェントへ報告します。作業者は `make skills` を実行しません。

受入条件:

- 追記が 1 行だけであること。規範の本文 (見分け方や理由の説明) を再掲していないこと。
- frontmatter が変わっていないこと。

検証コマンド (親リポジトリのルートで実行):

```bash
# 1 が出力されること
grep -c 'テスト ディレクトリへ引き込んだソースの内容を変える場合は' app/general/.agents/skills/create-unit-test/SKILL.md

# 差分が追記 1 行だけであること
git diff --stat -- app/general/.agents/skills/create-unit-test/SKILL.md

# Linux の射影がシンボリック リンクであり、正本と同じ内容であること (差分が出力されないこと)
test -L .claude/skills/create-unit-test && diff app/general/.agents/skills/create-unit-test/SKILL.md .claude/skills/create-unit-test/SKILL.md
```

### U5 先行する単位の機械的検証

- 対象ファイル: U1 から U4 の対象ファイル
- 依存: U1 から U4

手順:

1. 対象ファイルごとに、整形の確認と適用を行います。`--dry-run` の出力が空でない場合は、指摘の内容が今回の変更に起因するかを確かめ、意図した文面 (この文書の「変更後」と「追記する段落」) が保たれることを確かめてから `--in-place` を実行します。`--in-place` が意図した文面を変える場合は、適用せずに主エージェントへ報告します。

    ```bash
    python3 framework/docsfw/bin/text_style_jp.py --dry-run framework/testfw/docs/how-to-test.md
    python3 framework/docsfw/bin/text_style_jp.py --in-place framework/testfw/docs/how-to-test.md
    python3 framework/docsfw/bin/text_style_jp.py --dry-run framework/testfw/AGENTS.md
    python3 framework/docsfw/bin/text_style_jp.py --in-place framework/testfw/AGENTS.md
    python3 framework/docsfw/bin/text_style_jp.py --dry-run AGENTS.md
    python3 framework/docsfw/bin/text_style_jp.py --in-place AGENTS.md
    python3 framework/docsfw/bin/text_style_jp.py --dry-run app/general/.agents/skills/create-unit-test/SKILL.md
    python3 framework/docsfw/bin/text_style_jp.py --in-place app/general/.agents/skills/create-unit-test/SKILL.md
    ```

2. 整形の後に、4 つのファイルの `--dry-run` の出力が空であることを確かめます。

    ```bash
    for f in framework/testfw/docs/how-to-test.md framework/testfw/AGENTS.md AGENTS.md app/general/.agents/skills/create-unit-test/SKILL.md; do
      python3 framework/docsfw/bin/text_style_jp.py --dry-run "$f"
    done
    ```

3. 追加したリンクの先の節が存在することを確かめます。

    ```bash
    # それぞれ 1 行が出力されること
    grep -n '^### ビルド ディレクトリ内のファイルを直接変更しないこと$' framework/makefw/docs/makeparts.md
    grep -n '^## 単体テストのソース ファイルを指定する方法$' framework/testfw/docs/how-to-test.md
    grep -n '^## TEST_SRCS / ADD_SRCS の留意事項$' framework/makefw/docs/makeparts.md
    ```

4. U1 から U4 の検証コマンドを、整形の後にもう一度実行し、結果が変わらないことを確かめます。
5. 変更したファイルが 4 つだけであることを確かめます。

    ```bash
    # how-to-test.md と AGENTS.md の 2 つ (と、この案件の検討文書) だけが出力されること
    git -C framework/testfw status --short
    # AGENTS.md と SKILL.md、サブモジュールの変更、検討文書だけが出力されること
    git status --short
    ```

受入条件:

- 4 つのファイルの `--dry-run` の出力が空であること。
- リンクの先の 3 つの節が存在すること。
- 対象の 4 つのファイル以外を変更していないこと。

> [!NOTE]
> 変更前の 4 つのファイルは、`--dry-run` の出力が空です (2026-12-01 に確認)。整形の後に指摘が残る場合は、今回の変更に起因します。

## makefw の実装と同時に反映する単位

### U6 how-to-test.md への「編集した場合の結果」の追記

- 対象ファイル: `framework/testfw/docs/how-to-test.md`
- 依存: U1、および makefw 側の案件 (`261201-makefw-test-src-copy-regeneration`) の実装と局所テストの完了

> [!IMPORTANT]
> この単位は、makefw 側の案件の実装が作業ツリーに入り、局所テストが成功するまで着手しません。実装の前に「次のビルドで生成し直されて変更は失われます」と記載すると、文書が実際の動作と食い違うためです。makefw 側の実装の前は、複製がコピー元、フィルター ファイル、inject ファイルより新しければ作り直されません。

手順:

1. 着手の条件を確かめます。次の 2 つをともに満たさない場合は、着手せずに主エージェントへ報告します。
    - makefw 側の案件の全体管理文書 (`framework/makefw/docs/prompts/current/261201-makefw-test-src-copy-regeneration-overview.md`。完了後は `past/` に移っている場合があります) の作業 WBS で、複製の規則の変更と局所テストの項目が完了 (✅) であること。
    - makefw の局所テストが成功すること。このテストは、一時ディレクトリに makefw を複製して実行するため、作業ツリーの成果物を変えません。ほかの make と同時に実行しないでください。

    ```bash
    python3 framework/makefw/bin_test/source_classification_selftest.py
    ```

2. makefw 側の最終仕様の受入条件に、「複製を手で編集した後のビルドで、複製が生成した内容へ戻ること」が含まれ、局所テストがそれを確認していることを確かめます。含まれない場合、または動作が異なる場合 (たとえば、エラーで止まり複製を置き換えない場合) は、文面が事実と食い違うため、着手せずに主エージェントへ報告します。
3. 「共通の規則」の未コミットの変更の確認を行います (U1 の変更がコミット済みであること)。
4. U1 で追記した段落の 3 行目と 4 行目の間に、1 行を追記します。

    変更前:

    ```markdown
    変更する場合は、指定元のソース、`<対象ソース名>.inject.c`、`<対象ソース名>.c.filter.sh` を変更してください。  
    詳細は [makeparts.md](../../makefw/docs/makeparts.md#ビルド-ディレクトリ内のファイルを直接変更しないこと) を参照してください。
    ```

    変更後 (追記する行の行末には、半角空白 2 個を置きます):

    ```markdown
    変更する場合は、指定元のソース、`<対象ソース名>.inject.c`、`<対象ソース名>.c.filter.sh` を変更してください。  
    複製を直接変更しても、次のビルドで生成し直されて変更は失われます。  
    詳細は [makeparts.md](../../makefw/docs/makeparts.md#ビルド-ディレクトリ内のファイルを直接変更しないこと) を参照してください。
    ```

受入条件:

- 追記が 1 行だけであること。
- 追記した文が、makefw の実装後の動作と一致していること (手順 1 と手順 2 で確認)。

検証コマンド (親リポジトリのルートで実行):

```bash
# 1 が出力されること
grep -c '複製を直接変更しても、次のビルドで生成し直されて変更は失われます。' framework/testfw/docs/how-to-test.md

# 差分が追記 1 行だけであること
git -C framework/testfw diff --stat -- docs/how-to-test.md
```

### U7 U6 の機械的検証

- 対象ファイル: `framework/testfw/docs/how-to-test.md`
- 依存: U6

手順:

1. 整形の確認と適用を行います。扱いは U5 の手順 1 と同じです。

    ```bash
    python3 framework/docsfw/bin/text_style_jp.py --dry-run framework/testfw/docs/how-to-test.md
    python3 framework/docsfw/bin/text_style_jp.py --in-place framework/testfw/docs/how-to-test.md
    python3 framework/docsfw/bin/text_style_jp.py --dry-run framework/testfw/docs/how-to-test.md
    ```

2. U6 の検証コマンドをもう一度実行し、結果が変わらないことを確かめます。
3. makefw の `docs/makeparts.md` の「ビルド ディレクトリ内のファイルを直接変更しないこと」の記載と、追記した文が食い違わないことを、目で読んで確かめます。食い違う場合は、主エージェントへ報告します。

受入条件:

- `--dry-run` の出力が空であること。
- `how-to-test.md` と `makeparts.md` の記載が食い違わないこと。

## 反映の順序とコミットの単位

1. U1 から U5 を実施し、主エージェントがコミットします。makefw 側の案件の進行を待ちません。
    - `framework/testfw` に 1 つ (U1 と U2)。
    - 親リポジトリに 1 つ (U3 と U4、および testfw のサブモジュールの参照の更新)。
2. Windows 側の作業ツリーへ反映した後に、Windows 側のセッションで `make skills` を実行します (U4 の射影の同期)。
3. makefw 側の案件の実装と局所テストが完了した時点で、U6 と U7 を実施します。主エージェントは、U6 の testfw のコミットを、makefw 側の実装のコミットと同じ時期に作り、親リポジトリのサブモジュールの参照を 2 つ合わせて更新します。

> [!NOTE]
> 規則 (引き込んだソースを編集しない) と見分け方は、makefw 側の実装の前でも正しく、早く反映するほど同じ誤りを防げます。動作に依存する 1 文だけを makefw 側の実装に合わせることで、どの時点でも文書と動作が食い違いません。

## 完成の姿

U1 から U7 のすべてを終えた時点で、`how-to-test.md` の「単体テストのソース ファイルを指定する方法」の節の末尾は、次の段落になります。

```markdown
テスト ディレクトリへ引き込んだソース (リンクまたは複製) は、ビルドが生成するファイルです。  
引き込んだソースの名前は、テスト ディレクトリの `.gitignore` に列挙されます。  
変更する場合は、指定元のソース、`<対象ソース名>.inject.c`、`<対象ソース名>.c.filter.sh` を変更してください。  
複製を直接変更しても、次のビルドで生成し直されて変更は失われます。  
詳細は [makeparts.md](../../makefw/docs/makeparts.md#ビルド-ディレクトリ内のファイルを直接変更しないこと) を参照してください。
```

## 受入条件

- `how-to-test.md` の「単体テストのソース ファイルを指定する方法」の末尾に、規則、見分け方、makeparts.md の「ビルド ディレクトリ内のファイルを直接変更しないこと」へのリンクを持つ段落があること。makefw 側の実装の後は、「編集した場合の結果」の 1 文が加わっていること。
- `how-to-test.md` の inject の節の注記から、古い 2 文目 (ビルド ディレクトリのファイルを手で削除する手順) がなくなっていること。
- `framework/testfw/AGENTS.md` の既存の規則が、引き込んだソースは生成物であることと、生成元 (指定元の実体ファイル、inject ファイル、フィルター ファイル) を示していること。規則の項目が増えていないこと。
- ルートの `AGENTS.md` の自動生成物の項目に、「`app/<name>/test/` 配下のテスト ディレクトリ」と場所を明示した文と、`how-to-test.md` への参照があること。
- `create-unit-test` スキルの箇条書きに、引き込んだソースの内容を変える場合の参照先が 1 行あること。規範の本文を再掲していないこと。
- 追加したリンクの先の節が存在すること。変更した Markdown の `text_style_jp.py --dry-run` の出力が空であること。

## 知見の反映計画

この案件の成果物は、それ自体が正本文書と指示への反映です。追加で反映する知見はありません。

Table: 知見の反映先

| 知見 | 反映先 | 単位 |
| --- | --- | --- |
| 引き込んだソースは生成物であり、生成元を変更すること。見分け方。編集した場合の結果 | `framework/testfw/docs/how-to-test.md` (規則の本文) | U1、U6 |
| testfw の作業での規則と参照先 | `framework/testfw/AGENTS.md` | U2 |
| app のテスト ディレクトリでの作業に適用される規則と参照先 | ルートの `AGENTS.md` | U3 |
| 単体テストの作成・変更の入口からの参照 | `create-unit-test` スキル | U4 |

複製の仕組みの詳細 (分類、置き換えの条件) の正本は `framework/makefw/docs/makeparts.md` であり、makefw 側の案件が更新します。この案件は、規則の本文を `how-to-test.md` にだけ置き、`AGENTS.md` と SKILL.md には参照だけを置きます。
