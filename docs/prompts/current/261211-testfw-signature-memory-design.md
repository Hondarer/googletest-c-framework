<!--
生成元: agree-before-implement スキル
文書種別: 最終仕様 (design)
最終更新日時: 2026-12-11 12:05:17 JST
最終更新エージェント: claude code (Opus 5.5、セッション c-mod-main-wsl)
稼働 OS: Linux (WSL)
上流文書: `261211-testfw-signature-memory-overview.md` (全体管理文書)、`261211-testfw-signature-memory-discussion.md` (検討用 Markdown)、`261211-testfw-signature-memory-lightadr.md` (簡易 ADR)。いずれも削除されている場合があります。
再開手順: このファイルを開いたエージェントは、作業の前に agree-before-implement スキルを読み込んでください。上流文書の全体管理文書が存在する場合は、その再開手順に従って進行位置を確認し、決定事項を簡易 ADR で、判断の経緯を検討用 Markdown の Q&A で確認します。存在しない場合は、この文書を単体の最終仕様として扱います。最終更新エージェントのセッション情報や稼働 OS・最終更新日時が参照可能であれば再開時のコンテキストや環境差分の把握に利用し、別エージェントや別環境・別 OS からの引き継ぎ、担当変更によりセッションが見つからない場合も異常とせず、文書の記載から継続してください。
-->

# 261211 testfw の署名のメモリとテスト用ポート 最終仕様

ファイル名: `261211-testfw-signature-memory-design.md`

## 目的と範囲

testfw の 2 つの障害を解消します。

| 対象 | 事象 | この仕様での対策 |
| --- | --- | --- |
| 入力の署名の計算 | `compute_test_signature.sh` が入力ファイル全体を一度にメモリへ読み、`libmock_cplat.a` (約 2.8 GB) で 1 プロセスあたり約 2.7 GB を使う | ブロック読みにして、メモリの使用量を入力の大きさによらず一定にする |
| テスト用ポートの払い出し | Windows で `0.0.0.0` への bind が、新しいテストの実行ファイルごとに Firewall の確認画面を出させる | Windows だけ、使用中の一覧の照合とループバックへの bind で空きを確かめる |

変更するリポジトリは `framework/testfw` だけです。署名の計算の CPU の時間と I/O の削減、porter のテストの待ち受けのアドレスは、この仕様の範囲外です。

## 入力の署名の計算

### 変更の内容

`framework/testfw/bin_internal/compute_test_signature.sh` の Python の部分で、各入力ファイルの MD5 を 1 MiB (`1 << 20` バイト) ごとのブロックで計算します。

```python
h = hashlib.md5()
with open(p, "rb") as f:
    for chunk in iter(lambda: f.read(1 << 20), b""):
        h.update(chunk)
digest = h.hexdigest()
```

- `OSError` のときに終了コード 1 で終わる振る舞い、署名の行の形式 (`<md5>  <相対パス>`)、並べ替えは変えません。
- `hashlib.file_digest` は使いません。実行環境の Python の版に依存させないためです。

> [!NOTE]
> MD5 の値は入力のバイト列だけで決まり、ブロックの大きさに依存しません。各入力の MD5 の値は変わりません。ただし、`compute_test_signature.sh` 自身が署名の入力に含まれるため、変更後の最初の `make test` では署名が 1 回だけ不一致になり、テストが実行されます。

### 確認の方法

1. `libmock_cplat.a` をリンクするテスト ディレクトリを 1 つ選び、変更の前と後で、署名の計算だけを `/usr/bin/time -v` で実行します。
2. 最大の常駐メモリ (Maximum resident set size) が、変更前の約 2.7 GB から、数十 MB 以下に下がることを確かめます。
3. 前後の署名の文字列が一致することを確かめます。
4. `framework/testfw/bin_test/test_build_input_signature.py` が成功することを確かめます。
5. 選んだテスト ディレクトリで `make test` を 2 回実行し、2 回目がテストの実行を省略すること (署名の互換) を確かめます。

## テスト用ポートの払い出し

### 保証の範囲

`allocateTestPort()` が払い出さない番号の範囲は、次のとおりです。

Table: 払い出さない番号の範囲

| OS | 払い出さない番号 |
| --- | --- |
| Linux | `0.0.0.0` で TCP または UDP が使用中の番号 (bind だけで待ち受けていない TCP を含む) |
| Windows | 待ち受け中または接続中の TCP の番号、使用中の UDP の番号 (IPv4 と IPv6)、ループバックで使用中の番号、予約された除外範囲の番号 |

> [!NOTE]
> Windows では、別のプログラムが TCP で bind だけを行い、まだ待ち受けていない番号は検出できません。テストのサーバーは bind の直後に待ち受けを始めるため、この間に重なる場面は限られます。testfw が払い出した番号どうしの重なりは、共有ファイルの記録で避けます。

### Windows の空きの確かめ方

`framework/testfw/libsrc/test_com/testPort_windows.cc` の空きの確認 (`probe_port()` の Windows の実装) を、次の 2 つの確認がどちらも空きを示した場合だけ「空き」とする方式に変えます。`0.0.0.0` への bind は行いません。Linux の `testPort_linux.cc` は変えません。

1. 使用中の一覧の照合: IP Helper API の `GetExtendedTcpTable` (`TCP_TABLE_OWNER_PID_ALL`) と `GetExtendedUdpTable` (`UDP_TABLE_OWNER_PID`) で、IPv4 (`AF_INET`) と IPv6 (`AF_INET6`) の一覧を取得し、ローカルの番号が一致する項目が 1 件でもあれば使用中とします。TCP は状態 (待ち受け、接続、TIME_WAIT など) を問いません。
2. ループバックへの bind: `127.0.0.1` へ TCP と UDP の bind を、アドレスの再利用の指定なしで試みます。`WSAEADDRINUSE` と `WSAEACCES` (予約された除外範囲) は使用中とします。

- 一覧の取得は、必要な大きさを問い合わせてから確保し、`ERROR_INSUFFICIENT_BUFFER` の場合は取り直します。取得に失敗した場合は、`report_error` で関数名とエラーの値を出し、`FAILED` を返します。
- `iphlpapi.lib` は、既存の `ws2_32.lib` と同じく `#pragma comment(lib, ...)` でリンクします。
- ソース コメントには、ループバックへの bind ではワイルドカードのアドレスの使用中を検出できないため一覧を照合すること、`0.0.0.0` への bind が新しい実行ファイルごとに Firewall の確認画面を出させることを、次の URL とともに残します。
    - see: https://learn.microsoft.com/en-us/windows/win32/api/iphlpapi/nf-iphlpapi-getextendedtcptable
    - see: https://learn.microsoft.com/en-us/windows/win32/api/iphlpapi/nf-iphlpapi-getextendedudptable
    - see: https://learn.microsoft.com/en-us/windows/win32/winsock/using-so-reuseaddr-and-so-exclusiveaddruse

### テストの変更

`framework/testfw/test/src/testPortTest/testPortTest.cc` の `skips_ports_in_use` で、別のソケットが TCP の番号を使用中にする手順を、bind の後に待ち受け (`listen`) まで行う形に改めます。別のソケットは、Linux と Windows の両方で `127.0.0.1` に bind します。テスト自身が `0.0.0.0` で待ち受けて Firewall の確認画面を出さないようにするためで、どちらの OS の方式も `127.0.0.1` で使用中の番号を避けます。テストの手順と確認のコメントも、待ち受け中の TCP を避けることに合わせます。

### Windows での確認

c-mod-sub-win (一般ユーザー) で、次の順に行います。Firewall の規則の追加や削除はしません。

1. 実装の前に、リポジトリの外の実験で、予約された除外範囲の番号への `127.0.0.1` の bind が `WSAEACCES` で失敗することと、`127.0.0.1` への bind だけを行う新しい実行ファイルで Firewall の確認画面が出ないこと (ユーザーの目視) を確かめます。どちらかが成り立たない場合は、作業を止めて方式を再検討します。
2. 変更後: `framework/testfw/libsrc/test_com` と `framework/testfw/test/src/testPortTest` で make し、`testPortTest` を make test で実行して、すべて成功することを確かめます。
3. 変更後: 新しい `testPortTest` の実行ファイルを新しい名前のパスへ複製して実行し、確認画面が出ないことを、ユーザーが目視で確かめて報告します。
4. porter のテストのうち、サーバー側を `0.0.0.0` で待ち受けるものを実行し、確認画面が出るかを観測します。出た場合は、この案件の残課題一覧に記録します。

### 契約の文書の更新

次の記述を、「保証の範囲」の表の内容に改めます。

- `framework/testfw/include/testPort.h` (`allocateTestPort()` の Doxygen コメント)
- `framework/testfw/libsrc/test_com/testPort_impl.h` (`probe_port()` のコメント)
- `framework/testfw/libsrc/test_com/testPort_windows.cc` (空きの確認の関数のコメント)
- `framework/testfw/docs/how-to-test.md` (テスト用ポートの払い出しの規則)

## 作業の分担

| 作業 | 担当 |
| --- | --- |
| コードと文書の変更、Linux の局所の make と make test、メモリの測定 | kiro-cli (モデルは auto) |
| Windows の make と make test、実験の実行 | c-mod-sub-win |
| Firewall の確認画面の有無の目視 | ユーザー |
| 記録の更新、委譲の指示と結果の確認、Git の操作の依頼 | まとめ役 (WSL の Claude Code) |

## 正本文書への反映

テスト用ポートの払い出しの方式は、`how-to-test.md` とヘッダーのコメントへ反映します (前節)。署名の計算の方式は、`compute_test_signature.sh` の該当箇所に、ブロック読みの理由 (大きな mock のライブラリでのメモリの使用量) を 1 行のコメントで残します。

## 受入条件

- 署名の計算の最大の常駐メモリが、`libmock_cplat.a` を含む入力で数十 MB 以下であること。
- 変更の前後で署名の文字列が一致し、既存の `test.stamp` によるテストの省略が働くこと。
- `framework/testfw/bin_test/test_build_input_signature.py` が成功すること。
- Linux で `framework/testfw/test/src/testPortTest/` の make と make test が成功すること。
- Windows で `testPortTest` が成功し、変更後の新しい実行ファイルで Firewall の確認画面が出ないこと (ユーザーの目視)。
- Linux で `testPortTest` が成功し、Linux の空きの確かめ方と保証の範囲が変わっていないこと。
- 変更したファイルで、clang-format、`.warn` の確認、Markdown の `text_style_jp.py` の確認に新しい指摘がないこと。
