<!--
生成元: agree-before-implement スキル
文書種別: 残課題一覧 (backlog)
最終更新日時: 2026-12-26 22:32:06 JST
最終更新エージェント: claude code / セッション ID: session_01KJc53T1R1GDcwNHSVt5a4a
稼働 OS: Linux (WSL)
上流文書: `261217-testfw-mock-teardown-race-overview.md`、`261217-testfw-mock-teardown-race-design.md`、`261217-testfw-mock-teardown-race-discussion.md`、`261217-testfw-mock-teardown-race-lightadr.md` (削除あり)
下流文書: `../../../../../app/cplat/docs/prompts/current/261220-cplat-timing-test-flakes-overview.md` ほか同じ案件の文書 (未作成・削除あり)、`261226-test-stability-overview.md` (全体管理文書。未作成・削除あり)
再開手順: 作業前に agree-before-implement スキル (`SKILL.md`) を読み込んでください (正規のスキル配置先に見つからない場合は、ワークスペースや環境内のパスから探索してください)。「整理状態」が「随時追記中」なら第 3 ゲート前に整理します。残課題を対策する場合は新規案件として開始し、このファイルは削除せず継続作業の進行に合わせて随時更新します。
-->

# 261217 mock の破棄の競合 残課題一覧

## 案件の識別

案件名: mock の破棄の競合  
作成日: 2026-12-20  
整理状態: 整理済み

## 残課題一覧

| 課題 ID | 題名 | 区分 | 優先度 / 影響度 | 状態 |
| --- | --- | --- | --- | --- |
| BL-001 | cplat の時間の判定のテストが、全体テストの負荷の下で失敗する | 作業中摘出 | 中 | 対策済み (継続案件 261226-test-stability) |

## BL-001 cplat の時間の判定のテストが、全体テストの負荷の下で失敗する

### 概要と問題点

- **現状の事象**: Windows の全体テスト (WBS 4.5、2026-12-19 20:08 開始) で、次の 2 件が失敗しました。単独で繰り返し実行すると、どちらも成功します。
    - `app/cplat/test/src/integration/ipc/ipcIntegrationTest` の `Backends/ipcIntegrationBackendTest.RepeatedIdleDisconnectsAreSafe/0` (AF_UNIX)。idle_timeout を 100 ms にし、4 接続を開いて 250 ms 待つことを 10 回繰り返すテストで、40 回の呼び出しのうち 1 回が `CPLAT_OK` になりませんでした (`ipcIntegrationBackendTest.cc` 729 行)。
    - `app/cplat/test/src/libcplatTest/sync/syncTest` の `syncSleepMsTest.negative_returns_immediately`。`cplat_sleep(-1)` の前後の差が 109 ms で、上限の 100 ms を超えました (`syncSleepMsTest.cc` 43 行)。
- **本来あるべき姿**: 並列の全体テストの負荷の下でも、時間の判定のテストが、試験対象の不具合のときだけ失敗します。cplat のテストが 1 件失敗すると、依存する 11 の app のテストが実行されないため、影響が大きくなります。

### 経緯と見送り理由

- **摘出契機**: mock の破棄の待ちの洗い出しのための Windows の全体テスト (WBS 4.5) で発覚しました。
- **今回の見送り理由**: mock の破棄の変更とは関係がなく、試験対象と時間の上限の妥当性を別途調べる必要があるためです。
- **継続作業での経緯と対処**: 2026-12-20 に、継続案件 `261220-cplat-timing-test-flakes` (`app/cplat/docs/prompts/current/`) で検討を始めました。状態は検討中です。

### 影響範囲とリスク

- 全体テストと CI が、負荷によって不定期に失敗し、依存する app のテストが実行されません。
- `RepeatedIdleDisconnectsAreSafe/0` の失敗が、負荷による時間の外れではなく、切断の競合 (試験対象の不具合) である可能性は否定できていません。

### 推奨される対応策

- `RepeatedIdleDisconnectsAreSafe/0` は、`CPLAT_OK` 以外になった 1 回の戻り値と、その時点の接続の状態を出力するようにして、負荷の下で再現させ、原因を切り分けます。
- `negative_returns_immediately` は、「即時に戻る」ことを経過時間の上限ではなく、待機の処理に入らないこと (例: 待機の API の mock が呼ばれないこと) で確かめる形に変えるか、上限の根拠を見直します。

### 継続作業での経緯と対処

- 2026-12-26: [261226-test-stability](261226-test-stability-overview.md) で、cplat の 261220-cplat-timing-test-flakes の BL-001 とあわせて扱いを検討しています。CI の失敗したジョブのログに、2 件の再発はありません。
- 2026-12-26: [261226-test-stability](261226-test-stability-overview.md) 最終仕様の案に対策の方針をまとめ、承認を待っています。承認の後に、対策済みとして閉じます。
- 2026-12-26: 対策済みとして閉じました。判定を直した cplat 2a3bdfbd を含む CI で、Windows の cplat のテストが 37 回成功し、2 件の再発はありません。検証機の全体テストも 1 回成功しています。`RepeatedIdleDisconnectsAreSafe/0` の失敗の原因は特定できていませんが、失敗した Unix ドメイン ソケットの組み合わせは、cplat abc19e6d で Windows からなくなりました。再発した場合は、新しい残課題として調べます。
