# How to test

## 単体テストのソース ファイルを指定する方法

単体テストの `makepart.mk` では、テストで動作を確認し、カバレッジを充足する対象のソース ファイルだけを `TEST_SRCS` に指定します。テスト対象のリンクを成立させる依存実装やテスト固有の補助実装など、カバレッジ対象にしないソース ファイルは `ADD_SRCS` に指定します。

`TEST_SRCS` はテスト用コンパイル フラグと override ヘッダーによる関数置換の対象になりますが、`ADD_SRCS` はこれらの対象になりません。ファイルが `prod/` 配下にあるかどうかではなく、そのテストでの役割に基づいて選択します。

`TEST_SRCS` と `ADD_SRCS` は、いずれもテスト ディレクトリの外にあるソース ファイルを引き込むための指定です。  
テスト ディレクトリ直下に配置したソース ファイルは自動的にコンパイル対象となるため、`ADD_SRCS` へ記載する必要はありません。  
テスト固有の fake やスタブをテスト ディレクトリへ直接配置する場合は、`makepart.mk` に何も追加しません。

> [!NOTE]
> 自動収集の対象は、テスト ディレクトリ直下の `*.c` / `*.cc` / `*.cpp` です (`makefw/makefiles/_collect_srcs.mk`)。
> カバレッジの集計対象は `TEST_SRCS` に指定したファイルだけであるため、自動収集されたテスト用の補助ソースがカバレッジへ混入することはありません。

詳細は [makepart.mk / makechild.mk / makelocal.mk の役割と使い分け](../../makefw/docs/makeparts.md#test_srcs--add_srcs-の留意事項) を参照してください。

テスト ディレクトリへ引き込んだソース (リンクまたは複製) は、ビルドが生成するファイルです。  
引き込んだソースの名前は、テスト ディレクトリの `.gitignore` に列挙されます。  
変更する場合は、指定元のソース、`<対象ソース名>.inject.c`、`<対象ソース名>.c.filter.sh` を変更してください。  
複製を直接変更しても、次のビルドで生成し直されて変更は失われます。  
詳細は [makeparts.md](../../makefw/docs/makeparts.md#ビルド-ディレクトリ内のファイルを直接変更しないこと) を参照してください。

## カバレッジの基準

ホワイト ボックス テストが充足すべきカバレッジは、原則として条件網羅 (C2) とします。  
判定を構成する各条件が、真と偽の両方を取ることを確認してください。命令網羅 (C0) の充足をもって完了としません。

```c
if (buffer == NULL || buffer_size == 0u || text == NULL)
```

この判定は 1 行ですが、条件は 3 つあります。命令網羅では入力を 1 つ与えるだけで充足しますが、条件網羅では 3 つの条件それぞれが真になる入力と、すべてが偽になる入力が必要です。

### 計測は Linux を正本とする

条件網羅の充足確認は Linux (gcov / gcovr) を正本とします。Windows では行網羅のみを確認します。

GCC は短絡評価の論理演算子を条件ごとの分岐へ展開するため、gcov の分岐情報は判定網羅 (C1) ではなく条件網羅に対応します。  
ただし、各条件が独立して結果に影響することまでは確認しないため、MC/DC の充足は判定できません。

Windows の計測に使う OpenCppCoverage は行カバレッジのみを提供し、分岐と条件は計測しません。  
生成される Cobertura XML には分岐情報が含まれないため、Windows で `make test` を実行しても条件網羅は判定できません。

参考: [OpenCppCoverage の Features](https://github.com/OpenCppCoverage/OpenCppCoverage#features)

> [!WARNING]
> 分岐情報を持たない Cobertura XML では、集計時に `branch-rate` が `1.0` に設定されます (`bin_internal/cobertura_merge.py`)。
> これは分岐を 100% 網羅したことを意味せず、分岐を計測していないことを意味します。Windows で生成した XML の `branch-rate` を網羅率として読まないでください。

### 到達できない条件への対処

到達できない条件が残った場合は、次の順で対処してください。

1. 公開 API 経由で到達できないファイル内の `static` 関数は、inject 機能でアクセサーを通して到達させます。
2. 実行環境の都合で到達できない依存関数の失敗経路は、モックで失敗を注入して到達させます。
3. それでも到達できない条件は、到達できない理由をテスト コードにコメントとして残します。
4. C++ で STL や `new` の呼び出しにコンパイラが付与する例外伝播弧 (gcov が throw と印さないもの) は、計測対象行へ `TESTFW_EXCL_EH_ARCS` を付与します。

`TESTFW_EXCL_EH_ARCS` は、ソース上の判定がない呼び出し行に付与します。  
`gcovr_json_normalize.py` がその行の未到達枝だけを母数から外します。  
`if` / `&&` / `||` / `?:` がある行へ分数なしのマーカーを付与してはなりません。  
判定と呼び出しが同じ行に残る場合は、呼び出しを分けてからマーカーを付与します。  
未到達本数を指定したい場合は `TESTFW_EXCL_EH_ARCS: 1/4` のように記述し、実測と一致しない場合は集計が失敗します。  
`--exclude-throw-branches` が先に弧を除外して未到達が 0 本になった場合は、契約付きマーカーは何の処理も行いません。

> [!NOTE]
> 条件網羅を基準にするのは、C の防御的な入力検証が `||` で連結された複合条件に集約されやすいためです。  
> 命令網羅を基準にすると、複合条件のうち 1 つの条件しか検証していないテストが、指標の上では完了として扱われます。

## テストの構成単位

本フレームワークは、テスト対象のソース ファイル 1 本に対してホワイト ボックス テスト 1 本を対応させる設計です。  
`TEST_SRCS` に対象ソースを 1 本だけ指定し、依存を override ヘッダーでモックへ差し替えることで、ファイル内に閉じた `static` 関数を含む全分岐へ到達できます。

この対応関係を保つため、次の規則に従ってください。

### ソース 1 本につきテスト ディレクトリは 1 つとする

同一のソース ファイルを、複数のテスト ディレクトリの `TEST_SRCS` に指定しません。  
対象関数が多いソースを分割してテストしたい場合は、テスト ディレクトリを分けるのではなく、1 つのテスト ディレクトリ内でテスト ファイルを分割し、`makepart.mk` の `TEST_SRCS` は 1 本に保ちます。

> [!NOTE]
> カバレッジはテスト ディレクトリ単位で集計されます。同一ソースを複数のテスト ディレクトリで `TEST_SRCS` に指定すると、そのソースがディレクトリの数だけ重複計上されます。
> 各エントリは互いの到達行を知らないため、実際には全分岐を網羅していても、集計上は低いカバレッジが対象ソースの数だけ並ぶことになります。

### ディレクトリ名を対象ソースに一致させる

テスト ディレクトリ名は、対象ソースのファイル名を lowerCamelCase 化して `Test` を付けた名前とします。  
対象ソースが担う代表的な関数名や機能名をディレクトリ名にしません。同じソースを対象とするテストが分裂する原因になります。

対象ソースのファイル名がハイフンを含む場合 (コマンドのソースなど) は、lowerCamelCase 化せず、ソースのファイル名にそのまま `Test` を付けた名前とします。

```text
prod/src/cmd/sample-command/sample-command.c
    -> test/src/cmd/sample-commandTest/
```

対象ソースが OS ごとに分かれている場合 (ファイル名の末尾が `_linux` または `_windows`) は、OS の接尾辞を除いた名前からディレクトリ名を導きます。  
同じ語幹の OS ごとのソースと共通のソースを、1 つのディレクトリの `TEST_SRCS` に並べます。  
1 回のビルドで中身がコンパイルされるのは組のうち 1 本だけのため、カバレッジは重複計上されません。

組を OS ごとに別々のディレクトリで試験する場合 (`SKIP_BUILD` で OS ごとにビルドを分ける場合など) に限り、ディレクトリ名に OS の接尾辞を含めます。  
組の片方しかないソースは、接尾辞を除いた名前とします。

```text
prod/libsrc/sample/sample_io_linux.c、sample_io_windows.c
    -> test/src/libsampleTest/sampleIoTest/   TEST_SRCS = sample_io_linux.c sample_io_windows.c
    または test/src/libsampleTest/sampleIoLinuxTest/ と sampleIoWindowsTest/
prod/libsrc/sample/sample_lsa_windows.c (Linux 版なし)
    -> test/src/libsampleTest/sampleLsaTest/
```

### テスト ファイルとスイート名を一致させる

1 つのテスト ディレクトリ内では、テスト対象の関数ごとにテスト ファイルを分けられます。  
ディレクトリ内のすべての `.cc` がビルド対象になるため、`makepart.mk` の変更は不要です。

テスト ファイル名とスイート名 (`TEST_F` の第 1 引数) は一致させ、1 ファイルに 1 スイートのみを配置します。  
テスト ファイル名とスイート名は、lowerCamelCase で末尾に `Test` を付けた名前とします。  
対象関数が少なくファイルを分ける必要がない場合は、ディレクトリ名と同じ名前のファイル 1 本にします。

テスト ファイルを複数持つディレクトリでは、すべてのテスト ファイル名とスイート名を、ディレクトリ名の語幹 (末尾の `Test` を除いた部分) で始まる名前とします。

```text
prod/libsrc/sample/sample_name.c
    -> test/src/libsampleTest/sampleNameTest/
       +- sampleNameTest.cc      TEST_F(sampleNameTest, ...)
       +- sampleNameFooTest.cc   TEST_F(sampleNameFooTest, ...)
       +- sampleNameBarTest.cc   TEST_F(sampleNameBarTest, ...)
```

対象ソースのファイル名がハイフンを含む場合は、テスト ファイル名を「ソースのファイル名 + `Test`」とし、スイート名はハイフンをアンダースコアに置き換えた名前とします。

```text
test/src/cmd/sample-commandTest/
   +- sample-commandTest.cc   TEST_F(sample_commandTest, ...)
```

分割した場合も `TEST_SRCS` は対象ソース 1 本のままです。カバレッジはディレクトリ単位で集計されるため、分割によって重複計上は発生しません。

### テスト関数名に test_ 接頭辞を付けない

`TEST`、`TEST_F`、`TEST_P` のマクロ自体がテストであることを示しているため、テスト関数名の `test_` は冗長です。

### GoogleTest / GoogleMock は testfw.h 経由で取り込む

テスト ファイルでは `<gtest/gtest.h>` や `<gmock/gmock.h>` を直接 include せず、`<testfw.h>` を include してください。

```cpp
/* 望ましくない */
#include <gtest/gtest.h>

/* 望ましい */
#include <testfw.h>
```

> [!NOTE]
> GoogleTest / GoogleMock のヘッダーは、makefw が外来ヘッダーとして Linux の `-isystem` または MSVC の `/external:I` で指定します。  
> `<testfw.h>` を利用すると、外来ヘッダーの警告分離に加えて、テスト フレームワークの共通設定を一括して取り込めます。
> `<testfw.h>` は `using namespace testing;` や `gtest_wrapmain` などテスト実行に必要な設定もあわせて提供します。

依存の差し替えは `LIBS += mock_<lib> mock_libc` で行います。  
テスト対象と同じライブラリの実体 (`LIBS += <lib>`) を指定しません。

> [!NOTE]
> 実ライブラリをリンクすると、対象ソースが呼び出す依存関数がモックへ差し替わらず実体へ解決されます。
> その結果、メモリ確保の失敗や書き込みエラーといった異常系の分岐へ到達できず、対象ソースの残り分岐が恒久的に未到達のまま残ります。

必要なモックが不足している場合は、実ライブラリをリンクして回避せず、モックを追加してください。  
モックの追加方法は [how-to-mock.md](how-to-mock.md) と [mock-injection-technique.md](mock-injection-technique.md) を参照してください。

モック ライブラリをリンクするテストは、そのモックが提供するヘッダーを少なくとも一つのテスト翻訳単位でインクルードしてください。  
MSVC のモック実装は、ヘッダーが指定する `/INCLUDE` と `/ALTERNATENAME` により、静的ライブラリから実装オブジェクトを取り込みます。  
`LIBS += mock_<lib>` の指定だけでは、Linux の弱シンボルではリンクできても、Windows では未解決の外部シンボルになる場合があります。

### TEST_SRCS を空にしない

`TEST_SRCS` が空のテストは、リンクした実ライブラリに対する黒箱テストになります。  
このとき、実際に動作を確認したソース ファイルはカバレッジの帰属先を持たず、計測から漏れます。

例外は、ライブラリ全体を対象とする検査 (公開シンボル表の照合、公開 API 全件の契約の検査) と、`.c` を持たずヘッダーだけで実装された対象の検査に限ります。  
この場合は、`TEST_SRCS` を空にしている理由を `makepart.mk` にコメントとして残してください。  
ヘッダーだけの検査のディレクトリ名は、ヘッダーのファイル名から導きます (例: `atomic.h` -> `atomicTest`)。  
たとえば、testfw の `mockInstanceTest` は、`mock_instance.h` だけで実装した mock インスタンスの管理処理を検査するため、`TEST_SRCS` を指定しません。

ビルド済みのライブラリを呼び出して動作を確かめる試験は、統合テストとして `test/src/integration/` に置きます。

override ヘッダーによる置換を効かせるために、製品ソースのカバレッジ以外の目的で `TEST_SRCS` を使う場合 (mock ライブラリの試験の補助ソース、統合テストでの OS の mock の注入) は、理由を `makepart.mk` に書いたうえで認めます。  
mock ライブラリの試験のディレクトリ名は「mock ライブラリ名 + `Test`」とします (例: `mockCjsonTest`)。  
たとえば、testfw の `mockSystemdTest` は、systemd の呼び出しが mock に置き換わることを確かめるため、補助ソース `mock_systemd_target.c` を `TEST_SRCS` に指定します。

### ファイル内に閉じた関数は inject で到達させる

`static` 関数のうち、公開 API 経由では到達できない分岐 (呼び出し元がすべて事前に引数を検証している防御的なガードなど) は、inject 機能でテストします。

テスト ディレクトリに `<対象ソース名>.inject.c` を配置すると、ビルド時に対象ソースの末尾へ `#include` として結合されます。  
結合されたコードは対象ソースと同じ翻訳単位に入るため、`static` 関数や `static` 変数へ直接アクセスできます。  
テスト コードから呼び出すためのアクセサーを `.inject.c` に定義し、その宣言を `<対象ソース名>.inject.h` に配置します。

静的関数を扱うテストは、`app/tutorial/test/src/samplestaticTest/` のように専用ディレクトリへ配置します。ファイルの引き込み方法 (シンボリック リンクとコピーの切り替え) は [makeparts.md](../../makefw/docs/makeparts.md) を参照してください。

> [!NOTE]
> inject ファイルを配置すると、対象ソースはシンボリック リンクではなくコピーで引き込まれます。

> [!NOTE]
> `.inject.c` / `.inject.cc` はビルド フレームワーク (`framework/makefw`) が単独コンパイル対象から除外するため、ビルド時に警告は発生しません。
> ただし IntelliSense (VS Code の C/C++ 拡張など) は `.inject.c` を単体のファイルとして解析するため、`#ifndef _IN_TEST_SRC` で対象ソースを自己インクルードするガード (規範例参照) は編集時の識別子解決のために必要です。

### 統合テストは TEST_SRCS を宣言しない

複数のコンポーネントを実際にリンクして動作を検証する統合テストは、カバレッジの充足を目的としません。  
必要なソース ファイルは `ADD_SRCS` に指定するか、実ライブラリをリンクします。

> [!NOTE]
> 統合テストが `TEST_SRCS` を宣言すると、その中の各ソースは単体テスト側と重複計上されます。
> 統合テストは限られた経路しか通過しないため、生成されるエントリは軒並み低いカバレッジになり、集計値を実態から乖離させます。

## 待ち受けのポートは allocateTestPort() で払い出す

実際のソケットで待ち受けるテストは、ポートの番号をソースに固定せず、`<testfw.h>` が取り込む `testPort.h` の関数で払い出します。  
テストの実行の仕組みは複数のテスト ディレクトリを並列に実行するため、固定の番号は、ほかのテストの待ち受けや、OS が一時的なポートとして割り当てた接続と重なり、bind が失敗することがあります。

```cpp
uint16_t port = allocateTestPort(); // 失敗時は 0
ASSERT_NE(0U, port);

std::vector<uint16_t> ports;
ASSERT_TRUE(allocateTestPorts(2U, ports)); // 互いに異なる 2 個
```

払い出しの規則は次のとおりです。

- 候補は 20000 から 32767 です。Linux は `/proc/sys/net/ipv4/ip_local_port_range` を読み、一時的なポートの範囲に重なる番号を候補から除きます。読めない場合は既定の 32768 から 60999 とみなします。Windows は、既定の動的ポートの範囲 (49152 から 65535) の外にあることを前提とし、予約された除外範囲の番号は bind の確認で避けます。
- Linux は、`0.0.0.0` への TCP と UDP の bind が、アドレスの再利用の指定なしでどちらも成功した番号だけを払い出します。`0.0.0.0` で TCP または UDP が使用中の番号 (bind だけで待ち受けていない TCP を含む) を避けます。
- Windows は、TCP と UDP の使用中の一覧 (IPv4 と IPv6) にローカルの番号がなく、`127.0.0.1` への TCP と UDP の bind が、アドレスの再利用の指定なしでどちらも成功した番号だけを払い出します。待ち受け中または接続中の TCP の番号、使用中の UDP の番号 (IPv4 と IPv6)、ループバックで使用中の番号、予約された除外範囲の番号を避けます。`0.0.0.0` への bind は、新しい実行ファイルごとに Firewall の確認画面を出させるため行いません。
- Windows では、別のプログラムが TCP で bind だけを行い、まだ待ち受けていない番号は検出できません。テストのサーバーは bind の直後に待ち受けを始めるため、この間に重なる場面は限られます。testfw が払い出した番号どうしの重なりは、共有ファイルの記録で避けます。
- 払い出した番号は、一時ディレクトリの共有ファイルに直近の 1024 件を記録し、その間は再び払い出しません。記録はファイル全体のロックの下で読み書きするため、並列に動く別のプロセスとも重なりません。TCP の TIME_WAIT や、直前まで別のテストが使っていた UDP の番号との衝突も、この記録で避けます。
- 記録のファイルは、Linux が `${TMPDIR:-/tmp}/testfw-port-registry-<uid>.bin`、Windows が `%TEMP%\testfw-port-registry.bin` です。形式の版や大きさが違う場合は、初期化して払い出しを続けます。
- 失敗した場合は、`allocateTestPort()` が 0 を、`allocateTestPorts()` が `false` を返し、理由を標準エラー出力へ出します。bind 以外の失敗 (ソケットの作成、Windows の使用中の一覧の取得、ファイルの操作、ロック) は、関数名と `errno` (Windows は `WSAGetLastError()`、`GetLastError()`、または関数の戻り値) を出します。

2 個以上の番号が要るテストは `allocateTestPorts()` を使い、`port + 1` のように連続した番号を前提にしません。  
払い出しの直後から番号を使うまでの間に別の処理が同じ番号を使う可能性は残るため、払い出しはテストの開始時に行い、すぐに待ち受けを始めてください。

> [!IMPORTANT]
> 払い出しは実際のソケットとファイルの関数を呼び出します。  
> `mock_libc` をリンクするテストでも既定の委譲で実関数へ届きますが、テストが `EXPECT_CALL` でソケットやファイルの関数を設定した後に呼び出すと、その期待に払い出しの呼び出しが混ざります。  
> 払い出しは、`EXPECT_CALL` を設定する前 (`SetUp` の先頭など) に呼び出してください。

## 個別のテストを行う方法

主にデバッグ時に、個別のテストを行う方法について説明します。

### テスト対象ディレクトリでの make test と make quicktest

テスト対象ディレクトリで `make test` または `make quicktest` を実行すると、コンパイルとテストが実行されます。

`make quicktest` は、テストの合否判定と全体カバレッジ (`results/all_tests/`) を維持したまま、C/C++ テストのバイナリ実行とエビデンス生成をバイナリ単位で一括化し、個別テストごとのカバレッジ詳細 (`results/<TestId>/<src>.gcov.md`) の生成を省略します。  
一括実行で生成した `results.md` とサマリーには、`- 実行方式: 一括実行 (quicktest)` を記載します。`make test` で生成した結果には、この項目がありません。  
`GTEST_SKIP()` でスキップされるテストと `DISABLED_` で無効にしたテストは、一括実行のまま `make test` と同じ判定で記録します。  
テストの失敗、異常終了、コメント構文エラーが発生した場合も、1 ケースずつの実行へはやり直さず、一括実行の結果から該当するテストを FAILED として記録します。  
テスト バイナリが途中で異常終了した場合は、実行中だったテストと、まだ実行されていなかったテストを FAILED として記録します。  
一括実行では全テストが 1 つのプロセスで動くため、前のテストが残した状態に依存するテストは、`make test` と判定が変わる場合があります。テストは互いに独立させてください。  
再テスト省略用のスタンプ (`test.stamp` および app 直下の `make_test.stamp`) は `make test` と `make quicktest` で共通です。どちらかが正常終了すると、依存関係が変わるまで他方も省略されます。  
`make quicktest` の後に個別カバレッジ詳細が必要な場合は、テスト対象ディレクトリで `MAKEFW_TEST_FORCE=1 make test` を実行してください。

### make test 実行時のフィルター文字列指定

`make test` を呼び出す際にフィルター文字列を指定し、任意のテストのみを実行できます。

参考: [Google Test のオプションを使ってみた](https://country-programmer.dfkp.info/2021/05/re_google_test_003/)

```bash
make test GTEST_FILTER=*call_times_check_with_args*
```

あるいは、`GTEST_FILTER` 環境変数にフィルター文字列を指定します。

```bash
export GTEST_FILTER=*call_times_check_with_args*
make test
...
export -n GTEST_FILTER # フィルターが不要になったら、GTEST_FILTER 環境変数を解除
```

### テスト 1 件あたりの上限時間

止まったテストが後続のテストを妨げないよう、テストの実行に上限時間を設けます。  
上限時間は、環境変数 `TESTFW_TEST_TIMEOUT_SEC` で秒単位に指定します。

| 項目 | 内容 |
| --- | --- |
| 単位と形式 | 秒。0 以上の整数 |
| 既定の値 | 300 (変数が未設定、または空の場合) |
| 無効化 | 0 を指定すると、上限時間を設けない |
| 不正な値 | 整数として解釈できない値の場合は、テストを実行せずにエラーとして終了する |

実行ごとに指定する場合は、make の引数または環境変数で指定します。

```bash
make test TESTFW_TEST_TIMEOUT_SEC=600
```

テスト ディレクトリごとに指定する場合は、そのディレクトリの `makepart.mk` に `export` で書きます。  
正常な所要時間が長く、既定の値では誤って失敗になるテスト ディレクトリで延長してください。  
テスト ケース 1 件の単位の指定はありません。

```makefile
export TESTFW_TEST_TIMEOUT_SEC := 600
```

`make test` (個別実行) では、テスト ケースごとに起動するテストのプロセスに上限時間を適用します。  
上限時間を超えたテストは、プロセスと、その子孫のプロセスを止めて FAILED として記録し、後続のテストをそのまま実行します。  
Windows では、テストの実行ファイルを `OpenCppCoverage.exe` の子として起動する場合があるため、プロセス ツリーごと止めます。  
実行結果には、次の行を加えます。

```text
[  FAILED  ] Timed out after 300 seconds (TESTFW_TEST_TIMEOUT_SEC).
```

`make quicktest` (一括実行) では、テストの実行ファイルを 1 回だけ起動するため、その実行の全体に次の上限時間を適用します。

```text
一括実行の上限時間 (秒) = TESTFW_TEST_TIMEOUT_SEC + 選択したテストの件数 × 1
```

件数の分を加えるのは、テストの件数が多い実行ファイルで、正常な合計の時間が `TESTFW_TEST_TIMEOUT_SEC` を超えないようにするためです。  
上限時間を超えた場合は、個別実行と同じ方法でプロセスを止めます。  
実行中だったテストと、まだ実行されていなかったテストは、テストの実行ファイルが途中で異常終了した場合と同じく FAILED として記録し、サマリーに上限時間を超えたことを示す行を加えます。

.NET のテストは、`make test` と `make quicktest` のどちらでも `dotnet test` を 1 回だけ実行します。  
`dotnet test` の実行の全体に、次の上限時間を適用します。

```text
.NET のテストの上限時間 (秒) = TESTFW_TEST_TIMEOUT_SEC + dotnet test --list-tests が列挙したテストの件数 × 1
```

件数は、パラメーター付きテストの重複を除く前の、列挙された行の数です。  
上限時間を超えた場合は、`dotnet` のプロセスと、その子孫のプロセス (テストのホスト `testhost` など) を止めます。  
記録は `dotnet test` が失敗した場合と同じで、サマリーに次の行を加えます。

```text
Error: dotnet test timed out after 305 seconds (TESTFW_TEST_TIMEOUT_SEC=300, 5 tests).
```

上限時間の対象は、テストの実行だけです。テストの一覧の取得、エビデンスの生成、カバレッジの集計には適用しません。  
`TESTFW_TEST_TIMEOUT_SEC` が 0 の場合は、個別実行、一括実行、.NET のテストのいずれにも上限時間を設けません。

### 再テストのスキップ

再テストの判定には、testfw のスクリプトと makefw の入力も含めます。  
確認タグの仕様や集計処理が変わった場合は、保存済みのエビデンスを再生成します。  
makefw のテンプレートやスクリプトを変えた場合も、テスト ソースに変更がなくてもテストを再実行します。コンパイル オプションを変えると、テストの実行ファイルが作り直されるためです。

判定に含める testfw のスクリプトは、`bin_internal/` 直下の `*.py` と `*.sh` すべてです。  
結果に影響しないスクリプトも含めるのは、一覧の更新漏れで古いエビデンスを再利用しないためです。  
範囲は `bin_internal/list_signature_scripts.sh` だけで定義し、後述のテスト対象ディレクトリ単位の判定と、app 単位の判定の両方が使います。  
makefw の入力の範囲は、`framework/makefw/bin_internal/list_signature_inputs.sh` が定義します。範囲は [ビルド署名に含まれる入力](../../makefw/docs/build-configurations.md#ビルド署名に含まれる入力) を参照してください。  
app 単位の判定は、testfw のライブラリの変更でも省略を解除します。詳細は [ビルド署名に含まれる入力](../../makefw/docs/build-configurations.md#ビルド署名に含まれる入力) を参照してください。

テスト対象ディレクトリ (leaf ディレクトリ) 単位で、次の入力の MD5 が前回のクリーンな成功時 (`Failed` が 0 件) から変化していない場合、`make test` は実際のテスト実行を省略します。

- テスト ソース (`TEST_SRCS`、`ADD_SRCS`、カレント ディレクトリ直下の `*.c`/`*.cc`/`*.cpp`。gtest のテスト本体と `*.inject.*` を含む)
- カレント ディレクトリ直下の `makepart.mk`/`makelocal.mk`
- テストにリンクするライブラリ
- サブ手順の抜粋元のソース (カレント ディレクトリ配下の `*.cc`/`*.cpp`) と、それらが相対パスで include するヘッダー ([サブ手順](test-subprocedures.md))
- testfw のスクリプトと makefw の入力 (前述)

スキップした場合は `results/` 配下を前回のまま残し、次のメッセージを出力します。

```text
INFO: Skipping test (dependencies are unchanged and clean)
```

判定用のシグネチャは、テスト対象ディレクトリ直下の `test.stamp` に保存されます。  
`GTEST_FILTER` を指定した実行は、テスト対象の一部のみを検証したものであり「クリーンな全件成功」の証拠にならないため、スキップ判定にもスタンプの更新にも使われません。

`MAKEFW_TEST_FORCE=1` を指定すると、スタンプの内容にかかわらず必ずテストを実行します。

```bash
MAKEFW_TEST_FORCE=1 make test
```

この仕組みは `app/<name>/makefile` の `test:` ターゲットが持つ app 単位のスキップ (`make_test.stamp`) とは独立しています。  
app 単位のスキップは、途中で 1 つでもテストが失敗すると `make_test.stamp` が更新されないため全 leaf の再実行に戻りますが、leaf 単位の `test.stamp` はテスト対象ディレクトリごとに個別に維持されるため、失敗箇所を修正した後の再実行では、変更されていない leaf だけが引き続きスキップされます。

品質が担保されたサブモジュール app をルートからのビルド確認に含めるときは、`app/<name>.assured.stamp` を使用します。  
ファイルに書いたコミット ハッシュが HEAD と一致し、追加・削除・変更がないとき、app 直下の `make` / `make test` は `test/src` のコンパイルとテスト実行を行わず、製品とモックだけをコンパイルします。  
`test/src` 配下での直接 `make test` は妨げません。  
詳細は [ビルド構成](../../makefw/docs/build-configurations.md#assuredstamp-による保証済み-app-の扱い) を参照してください。

testfw 自身も、`framework/testfw.assured.stamp` で同じ判定を受けます。  
省略が有効なとき、testfw 直下の `make test` (ルートの `make test` から呼ばれるもの) は `libsrc/` のライブラリだけをビルドし、`test/` と `bin_test/` のテストを実行しません。  
利用するプロジェクトでは、上流で検証済みのコミットを書いたスタンプをコミットして使います。  
詳細は [framework の省略](../../makefw/docs/build-configurations.md#framework-の省略) を参照してください。

`bin_test/test_dotnet_path_spaces.py` は、.NET のテスト プロジェクトを生成し、NuGet からパッケージを復元してビルドします。  
ネットワークの無い環境で NuGet ソースに到達できず、復元が `error NU1301` で失敗したときは、フレームワークの不具合ではないため、そのテストをスキップします。  
ローカルのキャッシュやミラーから復元できる環境では、通常どおり実行します。

## 結果ファイル

`make test` は `results/` 配下へ、人が読む結果を Markdown で出力します。

- 個別結果: `<TestId>/results.md`
- C/C++ のパラメーター テスト定義: `<Suite>.<Test>/results.md`
- C/C++ のパラメーター テストのレコード: `<Suite>.<Test>/<Prefix>/<Param>/results.md`
- 全体サマリー: `all_tests/summary.md`
- C/C++ のカバレッジ詳細: `<TestId>/<src>.gcov.md`、`all_tests/<src>.gcov.md`

個別結果は、判定、テスト項目、テスト コード、実行結果を記録します。  
個別結果のテスト項目節の見出しは `## テスト項目の詳細`、確認節の見出しは `### 確認 (<件数>)` です。期待確認の項目には `【正常系】` または `【異常系】` を表示します。

全体サマリーには結果ファイルへの相対リンクと、定義ごと・分類ごとの確認件数を記載します。  
構成と集計の規則は [テスト エビデンス](about-test-phase.md#テスト-エビデンス-resultsmd) を参照してください。  
スクリプト (Python、JavaScript、PowerShell、シェル) のテストは各テスト ランナーの集計を使い、testfw の専用コメントによる確認件数の集計には含めません。  
旧名の `results.log`、`summary.log`、`*.gcov.txt` は出力しません。`coverage.xml`、`coverage.json`、`lcov/` は従来の形式です。
