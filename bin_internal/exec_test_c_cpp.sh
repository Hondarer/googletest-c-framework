#!/bin/bash

# プラットフォーム検出
if [[ "$OSTYPE" == "msys" || "$OSTYPE" == "mingw"* || "$OSTYPE" == "cygwin"* ]]; then
    IS_WINDOWS=1
else
    IS_WINDOWS=0
fi

# このスクリプトの絶対パス
SCRIPT_DIR=$(cd "$(dirname "$0")" && pwd)

# ワークスペースのディレクトリ
WORKSPACE_DIR=${WORKSPACE_DIR:-$(cd "$SCRIPT_DIR/../../.." && pwd)}
# 署名の計算は compute_test_signature.sh に任せる。サブディレクトリの TEST_SRCS を加える前の値を渡す。
ORIGINAL_TEST_SRCS="${TEST_SRCS:-}"
declare -a TEST_SOURCE_FILES TEST_SOURCE_DIRS

# ソース ファイルのエンコード指定から LANG を得る
FILES_LANG=$(bash "$WORKSPACE_DIR/framework/makefw/bin_internal/get_files_lang.sh" "$WORKSPACE_DIR")

# テスト バイナリのパス (basename `pwd` 相当)
TEST_BINARY=bin/${PWD##*/}
if [ "$IS_WINDOWS" -eq 1 ]; then
    TEST_BINARY+=.exe
fi

# スタック サイズ制限緩和
# (1) ハード リミットのスタック サイズを取得
hard_limit=$(ulimit -H -s)
# (2) ハード リミットのスタック サイズをソフト リミットに設定
ulimit -s "$hard_limit"

# 集計値のリセット
SUCCESS_COUNT=0
WARNING_COUNT=0
FAILURE_COUNT=0

# 最終結果用文字列 (テスト中は積み上げて、最後に一括出力)
test_summary=""
# ファイル用の記録は results/ の外へ置き、最後に一括で Markdown 化する。
REPORT_STATE=$(mktemp -d)
SUMMARY_JOURNAL="$REPORT_STATE/summary"
COVERAGE_MARKDOWN="$REPORT_STATE/coverage.md"
function finish_markdown() {
    local status=$?
    if [ -f "$SUMMARY_JOURNAL" ]; then
        local -a options=()
        if [[ "${GTEST_FILTER+x}" ]]; then
            options+=(--filter "$GTEST_FILTER")
        fi
        python3 "$SCRIPT_DIR/results_markdown.py" summary --input "$SUMMARY_JOURNAL" \
            --directory "${PWD##*/}" --counts-dir "$REPORT_STATE/counts" \
            --coverage "$COVERAGE_MARKDOWN" --encoding "${FILES_LANG#*.}" \
            --output results/all_tests/summary.md "${options[@]}" || status=1
    fi
    rm -rf "$REPORT_STATE"
    trap - EXIT
    exit "$status"
}
trap finish_markdown EXIT
# Python の UTF-8 診断は別ファイルを参照し、ジャーナルの文字コードを保つ。
function record_utf8_file() {
    local diagnostic
    diagnostic=$(mktemp "$REPORT_STATE/diagnostic.XXXXXX")
    cp "$1" "$diagnostic"
    printf '@utf8\t%s\n' "${diagnostic##*/}" >> "$SUMMARY_JOURNAL"
}

# tput を安全に実行するヘルパー関数
function safe_tput() {
    if [[ -t 1 && -n "$TERM" && "$TERM" != "dumb" ]]; then
        tput "$@" 2>/dev/null || true
    fi
}

# 表示用に TEST_SRCS のパスをワークスペース相対へ正規化
function format_src_path_for_display() {
    local src="$1"
    local normalized_src

    if [ -z "${_NORMALIZED_WORKSPACE+x}" ]; then
        _NORMALIZED_WORKSPACE=$(realpath -m "$WORKSPACE_DIR" 2>/dev/null || printf '%s\n' "$WORKSPACE_DIR")
        if [ $IS_WINDOWS -eq 1 ]; then
            _NORMALIZED_WORKSPACE=$(cygpath -u "$_NORMALIZED_WORKSPACE" 2>/dev/null || printf '%s\n' "$_NORMALIZED_WORKSPACE")
        fi
        _NORMALIZED_WORKSPACE=${_NORMALIZED_WORKSPACE//\\//}
    fi

    normalized_src=$(realpath -m "$src" 2>/dev/null || printf '%s\n' "$src")

    if [ $IS_WINDOWS -eq 1 ]; then
        normalized_src=$(cygpath -u "$normalized_src" 2>/dev/null || printf '%s\n' "$normalized_src")
    fi

    normalized_src=${normalized_src//\\//}

    case "$normalized_src" in
        "$_NORMALIZED_WORKSPACE"/*)
            printf '%s\n' "${normalized_src#"$_NORMALIZED_WORKSPACE"/}"
            ;;
        *)
            printf '%s\n' "$normalized_src"
            ;;
    esac
}

# md5sum の出力差異に依存せず、チェックサム値だけを取得
function get_md5_checksum() {
    local src="$1"

    md5sum "$src" 2>/dev/null | awk 'NR == 1 { print $1 }'
}

# leaf ディレクトリの再テスト スキップ判定に使うシグネチャを生成する。
# 入力の署名は compute_test_signature.sh (ビルド時の入力の記録と共有) が出力する。
# これに、テストの実行ファイルの MD5 チェックサムを "<hash>  <実行ファイル>" 形式で加える。
# 入力の署名を求められない場合、または実行ファイルを読めない場合は
# 何も出力せず終了コード 1 を返す (呼び出し側はスキップ判定・スタンプ書き込みの
# 両方を諦め、必ずテストを実行する)。
function compute_test_signature() {
    local input_signature binary_hash
    if ! input_signature=$(TEST_SRCS="$ORIGINAL_TEST_SRCS" bash "$SCRIPT_DIR/compute_test_signature.sh"); then
        return 1
    fi
    [ -n "$input_signature" ] || return 1
    binary_hash=$(get_md5_checksum "$TEST_BINARY")
    [ -n "$binary_hash" ] || return 1
    printf '%s\n' "$input_signature"
    printf '%s  %s\n' "$binary_hash" "$TEST_BINARY"
}

# テスト 1 件あたりの上限時間 (秒) を TESTFW_TEST_TIMEOUT_SEC から求める。
# 未設定または空の場合は 300 秒、0 の場合は上限を設けない。0 以上の整数でない値はエラーとする。
# 以降の上限時間の関数は exec_test_dotnet.sh と同じものである。変更する場合は両方をそろえる。
function resolve_test_timeout() {
    local value="${TESTFW_TEST_TIMEOUT_SEC:-300}"
    if [[ ! "$value" =~ ^[0-9]+$ ]]; then
        echo -e "\e[31mError: TESTFW_TEST_TIMEOUT_SEC must be a non-negative integer (seconds): '$value'\e[0m" >&2
        return 1
    fi
    TEST_TIMEOUT_SEC=$((10#$value))
}

# 指定したプロセスの子孫を止める。2 つめの引数のプロセスとその子孫は除く。
# 子孫は /proc から親子関係をたどって集め、すべて集めてから止める。
# 先に親を止めると、子の親が付け替わり、たどれなくなるためである。
# Windows では、ネイティブのプロセスが子を起動する (OpenCppCoverage.exe の子のテストの実行ファイル、dotnet の子の testhost など)。
# MSYS の /proc に現れるのは MSYS が起動したプロセスだけで、その先のネイティブの子は現れない。
# そのため、MSYS のプロセスに対応する Windows の PID (/proc/<pid>/winpid) を
# taskkill /T で止め、ネイティブの子を含むプロセス ツリーごと止める。
# MSYS は / で始まる引数をパスへ変換するため、taskkill のオプションは // で書く。
# see: https://cygwin.com/cygwin-ug-net/proc.html
# see: https://learn.microsoft.com/en-us/windows-server/administration/windows-commands/taskkill
# see: https://www.msys2.org/docs/filesystem-paths/
function stop_process_tree() {
    local root="$1"
    local exclude="$2"
    local -A children=()
    local entry pid ppid stat
    for entry in /proc/[0-9]*; do
        pid=${entry#/proc/}
        if [ "$IS_WINDOWS" -eq 1 ]; then
            read -r ppid 2> /dev/null < "$entry/ppid" || continue
        else
            # 2 番目の項目 (comm) は空白と括弧を含みうるため、最後の ") " より後を読む。
            read -r stat 2> /dev/null < "$entry/stat" || continue
            stat=${stat##*) }
            ppid=${stat#* }
            ppid=${ppid%% *}
        fi
        children[$ppid]+=" $pid"
    done
    local -a queue=("$root") found=()
    local current
    while [ ${#queue[@]} -gt 0 ]; do
        current=${queue[0]}
        queue=("${queue[@]:1}")
        for pid in ${children[$current]}; do
            if [ "$pid" = "$exclude" ]; then
                continue
            fi
            found+=("$pid")
            queue+=("$pid")
        done
    done
    if [ ${#found[@]} -eq 0 ]; then
        return 0
    fi
    if [ "$IS_WINDOWS" -eq 1 ]; then
        local winpid
        for pid in "${found[@]}"; do
            if read -r winpid 2> /dev/null < "/proc/$pid/winpid"; then
                taskkill //F //T //PID "$winpid" > /dev/null 2>&1
            fi
        done
    fi
    kill -KILL "${found[@]}" 2> /dev/null
    return 0
}

# 上限時間を見張る。run_with_timeout がプロセス置換で起動する。
# 標準入力は、run_with_timeout が書き込み側を持つパイプである。コマンドが終わると
# 書き込み側が閉じられ、read が EOF で戻る。上限時間に達した場合だけ、read は 128 を超える値で戻る。
# sleep のプロセスを使わないのは、見張りを止めたときに sleep が残らないようにするためである。
function watch_test_timeout() {
    local limit="$1"
    local marker="$2"
    local parent="$3"
    local _
    read -r -t "$limit" _
    if [ $? -le 128 ]; then
        return 0
    fi
    : > "$marker"
    stop_process_tree "$parent" "$BASHPID"
}

# コマンドを上限時間 (秒) 付きで実行し、コマンドの終了コードを返す。0 の場合は上限を設けない。
# 上限時間を超えた場合は、コマンドとその子孫を止め、2 つめの引数のファイルを作る。
# コマンドは前面で実行し、Ctrl+C (SIGINT) を通常どおり受け取らせる。
# 本体はサブシェルで実行し、子孫をたどる起点 (BASHPID) を、このコマンドだけの親にする。
function run_with_timeout() (
    local limit="$1"
    local marker="$2"
    shift 2
    rm -f "$marker"
    if [ "$limit" -eq 0 ]; then
        "$@"
        exit $?
    fi
    # プロセス置換の中の BASHPID は見張り自身を指すため、起点は先に求める。
    local parent=$BASHPID
    local watch_fd watcher status
    exec {watch_fd}> >(watch_test_timeout "$limit" "$marker" "$parent" > /dev/null 2>&1)
    watcher=$!
    # 見張りへのパイプの書き込み側は、コマンドへ引き継がない。
    "$@" {watch_fd}>&-
    status=$?
    exec {watch_fd}>&-
    # 止める処理の途中で戻らないよう、見張りの終了を待つ。
    wait "$watcher" 2> /dev/null
    exit "$status"
)

# テスト一覧を取得
function list_tests() {
    local -a command=("./$TEST_BINARY" --gtest_list_tests)
    if [ "${1:-}" = "all" ]; then
        command=(env -u GTEST_FILTER "./$TEST_BINARY" --gtest_list_tests "--gtest_filter=*")
    fi
    "${command[@]}" | awk '
    /^[^ ]/ {suite=$1}
    /^  / {print suite substr($0, 3)}'
    return ${PIPESTATUS[0]}
}

# テスト バイナリと各引数を個別に渡す。空白を含む配置先でも再解析しない。
function execute_test_case() {
    local test_name="$1"
    local exit_file="$2"
    local -a command=("./$TEST_BINARY" --gtest_color=yes "--gtest_filter=$test_name")
    local exit_code

    export LANG="$FILES_LANG"
    : > "$REPORT_STATE/runtime"
    local evidence_file="$REPORT_STATE/evidence"
    local evidence_error="$REPORT_STATE/evidence_error"
    local -a summary_options=(--test-id "$test_name" --encoding "${FILES_LANG#*.}")
    local -a markdown_options=(--test-id "$ACTIVE_TEST_ID" --binary "$TEST_BINARY" --comment "$ACTIVE_COMMENT"
        --evidence "$evidence_file" --encoding "${FILES_LANG#*.}")
    if [[ "${test_name#*.}" == */* ]]; then
        summary_options+=(--code-only --definition auto)
        markdown_options+=(--definition auto)
    else
        summary_options+=(--counts-output "$REPORT_STATE/counts/$ACTIVE_TEST_ID.json")
    fi
    if ! python3 "$SCRIPT_DIR/test_subprocedures.py" --language c_cpp \
        --is-windows "$IS_WINDOWS" "${summary_options[@]}" \
        --console-prefix-output "$REPORT_STATE/console_prefix" --display-id "$ACTIVE_TEST_ID" \
        --binary "$TEST_BINARY" --comment "$ACTIVE_COMMENT" > "$evidence_file" 2> "$evidence_error"; then
        bash "$SCRIPT_DIR/local_time.sh" > "$REPORT_STATE/executed_at"
        markdown_options+=(--error "$evidence_error")
        python3 "$SCRIPT_DIR/results_markdown.py" individual "${markdown_options[@]}" --console
        printf '%s\n' '[  FAILED  ] Test evidence generation failed.' >> "$evidence_error"
        printf '%s\n' 1 > "$exit_file"
        return 1
    fi
    cat "$REPORT_STATE/console_prefix"
    printf './%s --gtest_filter=%s\n' "$TEST_BINARY" "$test_name" | tee "$REPORT_STATE/runtime"
    if [ "$IS_WINDOWS" -eq 1 ] && [ -n "$TEST_SRCS" ]; then
        command=(OpenCppCoverage.exe "${SOURCES_OPTS[@]}" --quiet
            --export_type cobertura:coverage/coverage.xml -- "${command[@]}")
    fi
    bash "$SCRIPT_DIR/local_time.sh" > "$REPORT_STATE/executed_at"
    run_with_timeout "$TEST_TIMEOUT_SEC" "$REPORT_STATE/timed_out" "${command[@]}" 2>&1 |
        grep -v 'Note: Google Test filter' | grep -v 'Your program stop with error code:' | tee -a "$REPORT_STATE/runtime"
    exit_code=${PIPESTATUS[0]}
    if [ -f "$REPORT_STATE/timed_out" ]; then
        # 止めたテストは、終了コードによらず FAILED とする。後続のテストはそのまま実行する。
        rm -f "$REPORT_STATE/timed_out"
        if [ "$exit_code" -eq 0 ]; then
            exit_code=1
        fi
        printf '\n\e[31m[  FAILED  ]\e[0m Timed out after %s seconds (TESTFW_TEST_TIMEOUT_SEC).\n' \
            "$TEST_TIMEOUT_SEC" | tee -a "$REPORT_STATE/runtime"
    elif [ "$IS_WINDOWS" -ne 1 ] && [ "$exit_code" -ge 128 ]; then
        local signal=$((exit_code - 128))
        { printf '\n\e[31m[  FAILED  ]\e[0m Terminated by signal %s, ' "$signal"
        case "$signal" in
            6) echo 'SIGABRT: abort.' ;;
            11) echo 'SIGSEGV: segmentation fault.' ;;
            8) echo 'SIGFPE: floating-point exception.' ;;
            4) echo 'SIGILL: illegal instruction.' ;;
            *) echo 'Abnormal termination by other signal.' ;;
        esac; } | tee -a "$REPORT_STATE/runtime"
    elif [ "$IS_WINDOWS" -eq 1 ] && [ "$exit_code" -ne 0 ]; then
        printf '\n\e[31m[  FAILED  ]\e[0m Exit code: %s\n' "$exit_code" | tee -a "$REPORT_STATE/runtime"
    fi
    # パラメーターがバイト列で印字された合格レコードは、警告行を実行結果へ加えて WARNING にする。
    # 判定は results_markdown.py が行う。全テストで Python を起動しないよう、候補だけを渡す。
    local parameter_warning=""
    if [ "$exit_code" -eq 0 ] && [[ "$ACTIVE_COMMENT" == *"-byte object <"* ]]; then
        parameter_warning=$(python3 "$SCRIPT_DIR/results_markdown.py" parameter-warning \
            --comment "$ACTIVE_COMMENT" --encoding "${FILES_LANG#*.}")
    fi
    if [ -n "$parameter_warning" ]; then
        if [ -s "$REPORT_STATE/runtime" ] && [ -n "$(tail -c 1 "$REPORT_STATE/runtime")" ]; then
            printf '\n' | tee -a "$REPORT_STATE/runtime"
        fi
        printf '\e[33m[ WARNING ]\e[0m %s\n' "$parameter_warning" | tee -a "$REPORT_STATE/runtime"
    fi
    # 末尾に改行がない出力でも、閉じフェンスは独立した行にする。
    if [ -s "$REPORT_STATE/runtime" ] && [ -n "$(tail -c 1 "$REPORT_STATE/runtime")" ]; then
        printf '\n'
    fi
    printf '```\n'
    printf '%s\n' "$exit_code" > "$exit_file"
}

# テストを実行 (個別カバレッジあり)
function run_test() {
    local test_comment=""
    local test_comment_delim=""
    if [[ "$1" == *#* ]]; then
        test_comment_delim=" "
        test_comment="#${1#*#}"
    fi
    # 最初のスペースより前を取得 (cut -d' ' -f1 相当)
    local test_name=${1%% *}

    # 階層構造の管理上の都合で
    # パラメーター テストの prefix をテスト クラスの後に付けた ID を生成する
    # test_name: google test で内部的に扱うテスト名 (パラメーターの prefix がテスト クラスの前に付与されているもの)
    # test_id: 人間系に見せるテスト名 (パラメーターの prefix がテスト クラス名の後、パラメーター名の前に付与されているもの)
    local test_id
    # '/' で分割して配列に格納 (awk による処理の代替)
    IFS='/' read -ra parts <<< "$test_name"
    if [[ ${#parts[@]} -eq 3 ]]; then
        test_id="${parts[1]}/${parts[0]}/${parts[2]}"
    else
        test_id="$test_name"
    fi

    # サブディレクトリを含めて gcda ファイルをクリア
    find . -name "*.gcda" -delete 2>/dev/null
    rm -rf obj/*.info gcov lcov > /dev/null

    mkdir -p "results/$test_id"
    local temp_file=$(mktemp)
    local temp_exit_code=$(mktemp)

    ACTIVE_TEST_ID="$test_id"
    ACTIVE_COMMENT="$test_comment"
    printf '@test\t%s\n' "$test_id" >> "$SUMMARY_JOURNAL"
    : > "$temp_file"
    echo ""

    if [ $IS_WINDOWS -ne 1 ]; then
        # Linux
        execute_test_case "$test_name" "$temp_exit_code" 2>&1 | tee -a "$temp_file"
        if [ -n "$TEST_SRCS" ]; then
            # TEST_SRCS が指定されている場合のみカバレッジ計測
            # 探索範囲をテスト ディレクトリへ限定する。
            # --root だけを指定すると gcovr はワークスペース全体を走査し、
            # 他のディレクトリに残った無関係な gcda で読み取りに失敗すると、
            # そのテストの計測結果が失われる。
            # gcov の作業ディレクトリは gcovr の自動判定に委ねる。--gcov-object-directory
            # に固定値を与えると、候補がその 1 つに絞られ、サブディレクトリでコンパイル
            # したソース (サブフォルダー コンパイル構成) の作業ディレクトリと一致せず、
            # 読み取りに失敗する。
            # gcovr は gcov の作業ディレクトリとして --root を最初に試すため、並列に動く
            # 他のテスト ディレクトリの gcovr と同名の .gcov をワークスペース ルートで取り合う。
            # 削除の競合 (FileNotFoundError) や他のテストの .gcov の読み込みを避けるため、
            # ワークスペース単位のロックで gcovr の実行を直列化する。
            # see: https://github.com/gcovr/gcovr/blob/8.6/src/gcovr/formats/gcov/read.py
            local -a gcovr_lock=()
            if command -v flock > /dev/null 2>&1; then
                gcovr_lock=(flock "${TMPDIR:-/tmp}/testfw-gcovr-$(printf '%s' "$WORKSPACE_DIR" | md5sum | cut -c1-16).lock")
            fi
            local gcovr_error
            gcovr_error=$("${gcovr_lock[@]}" gcovr --root "$WORKSPACE_DIR" . \
                --exclude-unreachable-branches \
                --exclude-throw-branches --json --output coverage/coverage.raw.json 2>&1 1> /dev/null)
            if [ ! -f coverage/coverage.raw.json ]; then
                echo -e "\e[33m[ WARNING ]\e[0m Coverage data could not be read:" | tee -a "$SUMMARY_JOURNAL"
                echo "$gcovr_error"
                printf '%s\n' "$gcovr_error" >> "$SUMMARY_JOURNAL"
            fi
            if [ -f coverage/coverage.raw.json ]; then
                # 大域の IFS の状態に依存せず、TEST_SRCS を空白区切りで分割する
                local -a test_src_list=("${TEST_SOURCE_FILES[@]}")
                if ! python "$SCRIPT_DIR/gcovr_json_normalize.py" \
                    coverage/coverage.raw.json coverage/coverage.json "$WORKSPACE_DIR" "${test_src_list[@]}"; then
                    echo -e "\e[31m[  FAILED  ]\e[0m gcovr_json_normalize.py rejected coverage data." | tee -a "$SUMMARY_JOURNAL"
                    echo 1 > "$temp_exit_code"
                else
                    gcovr --root "$WORKSPACE_DIR" --add-tracefile coverage/coverage.json \
                        --cobertura-pretty --output coverage/coverage.xml 1> /dev/null 2>&1
                fi
            fi
        fi
    else
        # Windows
        execute_test_case "$test_name" "$temp_exit_code" 2>&1 |
            tee -a "$temp_file" | python "$SCRIPT_DIR/add_gtest_color.py" --encoding "${FILES_LANG#*.}"
        if [ -n "$TEST_SRCS" ]; then
            rm -f LastCoverageResults.log 1> /dev/null 2>&1
        fi
    fi

    # ファイル内容を直接読み込み (cat 相当)
    local result=$(<"$temp_exit_code")
    rm -f "$temp_exit_code"
    if [ $result -eq 0 ]; then
        if grep -qE "\[ *WARNING *\]" "$temp_file"; then
            #                echo -e "$test_id\t\e[33mWARNING\e[0m\t$test_comment"
            test_summary+="$(echo -e "$test_id\t\e[33mWARNING\e[0m\t$test_comment")"$'\n'
            echo -e "$test_id\tWARNING\t$test_comment" >> "$SUMMARY_JOURNAL"
            WARNING_COUNT=$((WARNING_COUNT + 1))
        else
            #                echo -e "$test_id\t\e[32mPASSED\e[0m\t$test_comment"
            test_summary+="$(echo -e "$test_id\t\e[32mPASSED\e[0m\t$test_comment")"$'\n'
            echo -e "$test_id\tPASSED\t$test_comment" >> "$SUMMARY_JOURNAL"
            SUCCESS_COUNT=$((SUCCESS_COUNT + 1))
        fi
    else
        #                echo -e "$test_id\t\e[31mFAILED\e[0m\t$test_comment"
        test_summary+="$(echo -e "$test_id\t\e[31mFAILED\e[0m\t$test_comment")"$'\n'
        echo -e "$test_id\tFAILED\t$test_comment" >> "$SUMMARY_JOURNAL"
        FAILURE_COUNT=$((FAILURE_COUNT + 1))
    fi
    local final_status=FAILED
    if [ "$result" -eq 0 ]; then
        final_status=PASSED
        if grep -qE "\[ *WARNING *\]" "$temp_file"; then final_status=WARNING; fi
    fi
    local runtime_file="$REPORT_STATE/runtime"
    # 実行結果は端末の文字コードのまま記録し、ファイル出力時に変換する。
    local -a markdown_options=(--test-id "$test_id" --status "$final_status" --binary "$TEST_BINARY"
        --executed-at "$(<"$REPORT_STATE/executed_at")" --comment "$test_comment" --evidence "$REPORT_STATE/evidence" --input "$runtime_file"
        --encoding "${FILES_LANG#*.}" --output "results/$test_id/results.md")
    if [ -s "$REPORT_STATE/evidence_error" ]; then markdown_options+=(--error "$REPORT_STATE/evidence_error"); fi
    if [[ "${test_name#*.}" == */* ]]; then markdown_options+=(--definition auto); fi
    python3 "$SCRIPT_DIR/results_markdown.py" individual "${markdown_options[@]}"
    grep -E '\[ *WARNING *\]|\[ *FAILED *\]|^Error:' "$REPORT_STATE/runtime" >> "$SUMMARY_JOURNAL" || true
    if [ -s "$REPORT_STATE/evidence_error" ]; then record_utf8_file "$REPORT_STATE/evidence_error"; fi
    rm -f "$temp_file"

    # gcov で生成したファイルを削除する
    # Delete any existing .gcov files
    rm -rf gcov/* > /dev/null
    mkdir -p gcov

    if [ -n "$TEST_SRCS" ]; then
        # TEST_SRCS が指定されている場合のみカバレッジ情報を取得
        if [ $IS_WINDOWS -ne 1 ]; then
            # Linux
            # gcov でカバレッジ情報を取得する (サブディレクトリを含む)
            # Run gcov to collect coverage (including subdirectories)
            local base_dir=$(pwd)
            while IFS= read -r -d '' obj_dir; do
                # obj ディレクトリ内の gcda ファイルに対応するソース ファイルのカバレッジを取得
                for gcda in "$obj_dir"/*.gcda; do
                    if [ -f "$gcda" ]; then
                        # gcda ファイルからベース名を取得
                        base_name=$(basename "$gcda" .gcda)
                        # 対応する .c ソース ファイルを探す (テスト コード .cc は除外)
                        # inject 処理済みのソースはテスト実行ディレクトリ直下に生成されるため、
                        # 元ソースより先に選択する。
                        src_file=$(find . -maxdepth 1 -type f -name "${base_name}.c" 2>/dev/null | head -1)
                        if [ -z "$src_file" ]; then
                            src_file=$(find . -name "${base_name}.c" 2>/dev/null | head -1)
                        fi
                        if [ -n "$src_file" ]; then
                            # ソース ファイルのディレクトリで gcov を実行
                            src_dir=$(dirname "$src_file")
                            src_name=$(basename "$src_file")
                            abs_obj_dir=$(cd "$obj_dir" && pwd)
                            (cd "$src_dir" && gcov -o "$abs_obj_dir" "$src_name" > /dev/null 2>&1 && mv *.gcov "$base_dir/." 2>/dev/null)
                        fi
                    fi
                done
            done < <(find . -type d -name obj -print0 2>/dev/null)
            # カバレッジ未通過の *.gcov ファイルは削除する
            # Delete *.gcov files without coverage
            if [ -n "`ls *.gcov 2>/dev/null`" ]; then
                for file in *.gcov; do
                    if ! grep -qE '^\s*[0-9]+\*?:' "$file"; then
                        rm "$file";
                    fi;
                done
            fi
            mv *.gcov gcov/. 1> /dev/null 2>&1
        else
            # Windows
            if [ -f coverage/coverage.xml ]; then
                python "$SCRIPT_DIR/cobertura2gcov.py" coverage/coverage.xml gcov/ --encoding "${FILES_LANG#*.}" 1> /dev/null 2>&1
            fi
        fi

        if ls gcov/*.gcov 1> /dev/null 2>&1; then
            python3 "$SCRIPT_DIR/results_markdown.py" gcov --input gcov --encoding "${FILES_LANG#*.}" \
                --workspace "$WORKSPACE_DIR" --output "results/$test_id"
        fi

        # 各回のテスト結果を積み上げ
        if [ $IS_WINDOWS -ne 1 ] && [ -f coverage/coverage.json ]; then
            if [ -f coverage/accumulated_coverage.json ]; then
                gcovr --root "$WORKSPACE_DIR" \
                    --add-tracefile coverage/accumulated_coverage.json \
                    --add-tracefile coverage/coverage.json \
                    --json --output coverage/merged_coverage.json 1> /dev/null 2>&1
                mv coverage/merged_coverage.json coverage/accumulated_coverage.json
            else
                cp -p coverage/coverage.json coverage/accumulated_coverage.json
            fi
        elif [ -f coverage/coverage.xml ]; then
            python "$SCRIPT_DIR/cobertura_accumulate.py" coverage/coverage.xml coverage/accumulated_coverage.xml 1> /dev/null 2>&1
        else
            echo -e "\e[33m[ WARNING ]\e[0m Coverage file was not generated: coverage/coverage.xml" | tee -a "$SUMMARY_JOURNAL"
        fi
    fi

    # 各テストの coverage.xml を退避 (デバッグ用)
    #mv coverage/coverage.xml results/$test_id/.
    rm -f coverage/coverage.xml 1> /dev/null 2>&1
    rm -f coverage/coverage.json coverage/coverage.raw.json 1> /dev/null 2>&1

    return $result
}

# テストを一括実行 (個別カバレッジなし、失敗・異常終了時もそのまま FAILED として記録する)
function run_all_tests_quick() {
    local selected_list="$1"
    local selected_count="$2"
    local batch_json="$REPORT_STATE/batch_gtest.json"
    local batch_stdout="$REPORT_STATE/batch_stdout"
    local batch_json_arg="$batch_json"
    if [ "$IS_WINDOWS" -eq 1 ]; then
        batch_json_arg=$(cygpath -m "$batch_json" 2>/dev/null || printf '%s' "$batch_json")
    fi

    find . -name "*.gcda" -delete 2>/dev/null
    rm -rf obj/*.info gcov lcov coverage/* > /dev/null 2>&1

    export LANG="$FILES_LANG"
    local -a command=("./$TEST_BINARY" --gtest_color=no "--gtest_output=json:$batch_json_arg")
    if [[ "${GTEST_FILTER+x}" ]]; then
        command+=("--gtest_filter=$GTEST_FILTER")
    fi
    if [ "$IS_WINDOWS" -eq 1 ] && [ -n "$TEST_SRCS" ]; then
        command=(OpenCppCoverage.exe "${SOURCES_OPTS[@]}" --quiet
            --export_type cobertura:coverage/coverage.xml -- "${command[@]}")
    fi

    # サマリーに一括実行であることを記載させる。個別の results.md には quicktest_batch.py が記載する。
    printf '@run_mode\tbatch\n' >> "$SUMMARY_JOURNAL"
    echo "Note: TESTFW_QUICKTEST = 1 (batch run)"

    # テスト 1 件ごとのプロセスがないため、実行の全体に上限時間を設ける。
    # 上限時間は TESTFW_TEST_TIMEOUT_SEC に、選択したテストの件数 × 1 秒を加えた値とする。
    local batch_timeout=0
    if [ "$TEST_TIMEOUT_SEC" -gt 0 ]; then
        batch_timeout=$((TEST_TIMEOUT_SEC + selected_count))
    fi
    local batch_executed_at
    batch_executed_at=$(bash "$SCRIPT_DIR/local_time.sh")
    run_with_timeout "$batch_timeout" "$REPORT_STATE/timed_out" "${command[@]}" > "$batch_stdout" 2>&1
    local batch_exit_code=$?
    local batch_timed_out=0
    if [ -f "$REPORT_STATE/timed_out" ]; then
        rm -f "$REPORT_STATE/timed_out"
        batch_timed_out=1
        # 止めた後の記録は、異常終了と同じく quicktest_batch.py に任せる。
        if [ "$batch_exit_code" -eq 0 ]; then
            batch_exit_code=1
        fi
    fi
    if [ "$IS_WINDOWS" -eq 1 ] && [ -n "$TEST_SRCS" ]; then
        rm -f LastCoverageResults.log 1> /dev/null 2>&1
    fi

    # 失敗や異常終了でも個別実行へはやり直さない。テストごとの判定は、標準出力と JSON から
    # quicktest_batch.py が決め、失敗したテストも FAILED として記録する。
    python3 "$SCRIPT_DIR/quicktest_batch.py" \
        --selected-list "$selected_list" \
        --json "$batch_json" \
        --stdout "$batch_stdout" \
        --binary "$TEST_BINARY" \
        --executed-at "$batch_executed_at" \
        --exit-code "$batch_exit_code" \
        --is-windows "$IS_WINDOWS" \
        --encoding "${FILES_LANG#*.}" \
        --report-state "$REPORT_STATE"
    local py_status=$?
    if [ "$py_status" -ne 0 ]; then
        # エビデンスを生成できない場合は、テスト バイナリの出力をそのまま示して失敗にする。
        cat "$batch_stdout"
        echo -e "\e[31m[  FAILED  ]\e[0m Batch evidence generation failed (test binary exit code: $batch_exit_code)." | tee -a "$SUMMARY_JOURNAL"
        printf '0\n0\n1\n' > "$REPORT_STATE/batch_counts"
        : > "$REPORT_STATE/batch_summary"
    fi
    rm -f "$batch_json" "$batch_stdout"
    if [ "$batch_timed_out" -eq 1 ]; then
        # どのテストにも属さない行として、サマリーへ加える。
        printf '@test\t\n' >> "$SUMMARY_JOURNAL"
        printf '\n\e[31m[  FAILED  ]\e[0m Batch run timed out after %s seconds (TESTFW_TEST_TIMEOUT_SEC=%s, %s tests).\n' \
            "$batch_timeout" "$TEST_TIMEOUT_SEC" "$selected_count" | tee -a "$SUMMARY_JOURNAL"
    fi

    if [ "$IS_WINDOWS" -eq 1 ] && [ -n "$TEST_SRCS" ]; then
        # 個別実行と同じ累積処理を通し、inject 用ソースの除外と統計の再計算を揃える。
        if [ -f coverage/coverage.xml ]; then
            python "$SCRIPT_DIR/cobertura_accumulate.py" coverage/coverage.xml coverage/accumulated_coverage.xml 1> /dev/null 2>&1
            rm -f coverage/coverage.xml 1> /dev/null 2>&1
        else
            echo -e "\e[33m[ WARNING ]\e[0m Coverage file was not generated: coverage/coverage.xml" | tee -a "$SUMMARY_JOURNAL"
        fi
    fi

    {
        IFS= read -r SUCCESS_COUNT
        IFS= read -r WARNING_COUNT
        IFS= read -r FAILURE_COUNT
    } < "$REPORT_STATE/batch_counts"
    test_summary=$(<"$REPORT_STATE/batch_summary")
    if [ -n "$test_summary" ]; then
        test_summary+=$'\n'
    fi

    if [ "$IS_WINDOWS" -ne 1 ] && [ -n "$TEST_SRCS" ]; then
        local -a gcovr_lock=()
        if command -v flock > /dev/null 2>&1; then
            gcovr_lock=(flock "${TMPDIR:-/tmp}/testfw-gcovr-$(printf '%s' "$WORKSPACE_DIR" | md5sum | cut -c1-16).lock")
        fi
        local gcovr_error
        gcovr_error=$("${gcovr_lock[@]}" gcovr --root "$WORKSPACE_DIR" . \
            --exclude-unreachable-branches \
            --exclude-throw-branches --json --output coverage/coverage.raw.json 2>&1 1> /dev/null)
        if [ ! -f coverage/coverage.raw.json ]; then
            echo -e "\e[33m[ WARNING ]\e[0m Coverage data could not be read:" | tee -a "$SUMMARY_JOURNAL"
            echo "$gcovr_error"
            printf '%s\n' "$gcovr_error" >> "$SUMMARY_JOURNAL"
        else
            local -a test_src_list=("${TEST_SOURCE_FILES[@]}")
            if ! python "$SCRIPT_DIR/gcovr_json_normalize.py" \
                coverage/coverage.raw.json coverage/accumulated_coverage.json "$WORKSPACE_DIR" "${test_src_list[@]}"; then
                echo -e "\e[31m[  FAILED  ]\e[0m gcovr_json_normalize.py rejected coverage data." | tee -a "$SUMMARY_JOURNAL"
                FAILURE_COUNT=$((FAILURE_COUNT + 1))
            fi
            rm -f coverage/coverage.raw.json 1> /dev/null 2>&1
        fi
    fi

    return 0
}

# メイン処理
function main() {
    # 上限時間の指定が不正な場合は、テストを実行せずに終了する。
    if ! resolve_test_timeout; then
        bash "$SCRIPT_DIR/banner.sh" FAILED "\e[31m"
        return 1
    fi

    # サブディレクトリを含めて gcda ファイルをクリア
    find . -name "*.gcda" -delete 2>/dev/null

    # 全体のカバレッジの対象は、起点とサブディレクトリの TEST_SRCS を合わせたものとする。
    # 起点の指定順を先に保ち、サブディレクトリの分はパスの昇順で続け、重複は除く。
    # テスト対象のソースは TEST_SRCS を指定した makefile のディレクトリへ取り込まれて
    # コンパイルされるため、そのディレクトリを TEST_SOURCE_DIRS に記録する
    # (Windows の OpenCppCoverage の --sources に使う)。
    # 子の設定は makefw 自身に解釈させる。引用した配置先を文字列分割しない。
    # 取り込み対象のテスト ソースは、署名と共有する compute_test_signature.sh が求める。
    # 全体のカバレッジの対象は、起点とサブディレクトリの TEST_SRCS を合わせたものとする。
    TEST_SOURCE_FILES=()
    TEST_SOURCE_DIRS=()
    local sources_file source_file source_dir
    sources_file=$(mktemp)
    if ! TEST_SRCS="$ORIGINAL_TEST_SRCS" bash "$SCRIPT_DIR/compute_test_signature.sh" --list-test-sources > "$sources_file"; then
        rm -f "$sources_file"
        return 1
    fi
    while IFS= read -r -d '' source_file && IFS= read -r -d '' source_dir; do
        TEST_SOURCE_FILES+=("$source_file")
        TEST_SOURCE_DIRS+=("$source_dir")
    done < "$sources_file"
    rm -f "$sources_file"
    if [ ${#TEST_SOURCE_FILES[@]} -gt 0 ]; then
        printf -v TEST_SRCS '%s ' "${TEST_SOURCE_FILES[@]}"
    fi

    # 再テスト スキップ判定
    # TEST_SRCS / ADD_SRCS / ローカル makepart.mk・makelocal.mk のハッシュが前回のクリーンな成功時から
    # 変わっておらず、GTEST_FILTER によるフィルター実行でもない場合は、実際のテスト実行そのものを省略する。
    # MAKEFW_TEST_FORCE=1 を指定すると、このスキップを無視して必ず実行する。
    local test_stamp_file="test.stamp"
    local test_signature_file
    test_signature_file=$(mktemp)
    local test_signature_ok=1

    if ! compute_test_signature > "$test_signature_file"; then
        test_signature_ok=0
        rm -f "$test_signature_file"
    fi

    if [ $test_signature_ok -eq 1 ] && [ -s "$test_signature_file" ] \
        && [ -z "${GTEST_FILTER+x}" ] && [ "${MAKEFW_TEST_FORCE:-0}" != "1" ] \
        && [ -f "$test_stamp_file" ] && cmp -s "$test_signature_file" "$test_stamp_file"; then
        echo "INFO: Skipping test (dependencies are unchanged and clean)"
        rm -f "$test_signature_file"
        return 0
    fi

    rm -rf obj/*.info gcov lcov coverage results
    mkdir coverage
    mkdir results
    mkdir -p results/all_tests

    if [ $IS_WINDOWS -eq 1 ]; then
        # Windows
        # OpenCppCoverage のソース指定オプションを生成
        SOURCES_OPTS=()
        # カレント ディレクトリの絶対パスを Windows 形式で取得 (スラッシュをバックスラッシュに変換)
        # PDB には長い形式のパスが記録されるため、8.3 形式の短い名前 (RUNNER~1 など) を含む
        # パスのままでは --sources が一致しない。cygpath -l で長い形式へ展開する。
        # see: https://www.cygwin.com/cygwin-ug-net/cygpath.html
        local current_dir=$(cygpath -l -w "$(pwd)" 2>/dev/null || pwd -W 2>/dev/null)
        current_dir=${current_dir//\//\\}
        local src_index src src_dir
        for src_index in "${!TEST_SOURCE_FILES[@]}"; do
            src=${TEST_SOURCE_FILES[$src_index]}
            # パスからファイル名のみを抽出 (basename 相当)
            local src_basename=${src##*/}
            # テスト対象のソースは、TEST_SRCS を指定した makefile のディレクトリへ取り込まれて
            # コンパイルされ、PDB にはその取り込み先のパスが記録される。取り込み先で指定する。
            src_dir=${TEST_SOURCE_DIRS[$src_index]:-.}
            src_dir=${src_dir#./}
            local src_fullpath="$current_dir\\$src_basename"
            if [ -n "$src_dir" ] && [ "$src_dir" != "." ]; then
                src_fullpath="$current_dir\\${src_dir//\//\\}\\$src_basename"
            fi
            SOURCES_OPTS+=(--sources "$src_fullpath")
        done
    fi

    # google test は、GTEST_FILTER が定義されている場合は空文字でもフィルターを行う
    # そのため、指定があるかどうかは環境変数の有無をチェックする必要がある
    if [[ "${GTEST_FILTER+x}" ]]; then
        echo -e "\e[33m"
            echo "Note: GTEST_FILTER = $GTEST_FILTER"
        echo -e "\e[0m"
    fi

    # テスト対象ソースの md5 を取得
    printf '@executed_at\t%s\n' "$(bash "$SCRIPT_DIR/local_time.sh")" >> "$SUMMARY_JOURNAL"
    echo -e "Test start on $(export LANG=C && date)." | tee -a "$SUMMARY_JOURNAL"
    echo -e "----" | tee -a "$SUMMARY_JOURNAL"
    if [ -n "$TEST_SRCS" ]; then
        # TEST_SRCS が指定されている場合のみ MD5 チェックサムを表示

        safe_tput cr
        echo -e "MD5 checksums of files in TEST_SRCS:" | tee -a "$SUMMARY_JOURNAL"
        safe_tput cr
        for src in "${TEST_SOURCE_FILES[@]}"; do
            local checksum
            local display_src

            checksum=$(get_md5_checksum "$src")
            if [ -z "$checksum" ]; then
                echo -e "\e[31mError: Failed to calculate MD5: $src\e[0m" | tee -a "$SUMMARY_JOURNAL"
                bash "$SCRIPT_DIR/banner.sh" FAILED "\e[31m"
                rm -f "$test_stamp_file" "$test_signature_file"
                return 1
            fi

            display_src=$(format_src_path_for_display "$src")
            printf '%s  %s\n' "$checksum" "$display_src" | tee -a "$SUMMARY_JOURNAL"
            safe_tput cr
        done
        echo "----" | tee -a "$SUMMARY_JOURNAL"
        safe_tput cr
    fi

    # TEST_BINARY の存在チェック
    if [ ! -f "$TEST_BINARY" ]; then
        echo -e "\e[31mError: Test binary not found: $TEST_BINARY\e[0m" | tee -a "$SUMMARY_JOURNAL"
        bash "$SCRIPT_DIR/banner.sh" FAILED "\e[31m"
        rm -f "$test_stamp_file" "$test_signature_file"
        return 1
    fi

    tests=$(list_tests)
    local list_exit_code=$?
    #tests=$(echo "$tests" | sort)
    if [ $list_exit_code -ne 0 ]; then
        echo -e "\e[31mError: Failed to execute test binary: $TEST_BINARY (exit code: $list_exit_code)\e[0m" | tee -a "$SUMMARY_JOURNAL"
        bash "$SCRIPT_DIR/banner.sh" FAILED "\e[31m"
        echo ""
        rm -f "$test_stamp_file" "$test_signature_file"
        return 1
    fi
    # テスト数をカウント (wc -l 相当)
    if [[ -z "$tests" ]]; then
        test_count=0
    else
        IFS=$'\n' read -d '' -r -a test_array <<< "$tests"
        test_count=${#test_array[@]}
    fi
    echo "Found $test_count test(s)."
    safe_tput cr

    # IFS を大域へ設定したままにすると、run_test の内側で $TEST_SRCS が単語分割されず、
    # 複数ソースを指定したテストのカバレッジ集計が空になる。
    # テスト名の行分割は read の一時的な IFS で行い、大域の IFS は既定のままにする。
    if [[ "${GTEST_FILTER+x}" ]]; then
        echo -e "Note: GTEST_FILTER = $GTEST_FILTER\n" >> "$SUMMARY_JOURNAL"
    fi
    #echo "Test results:" >> "$SUMMARY_JOURNAL"

    # フィルター適用前の一覧で PARAM を確定し、全体件数を重複掲載しない。
    local all_tests full_test_list selected_test_list group_manifest
    if [ -z "${GTEST_FILTER+x}" ]; then
        all_tests="$tests"
    else
        all_tests=$(list_tests all)
        if [ $? -ne 0 ]; then
            echo "Error: Failed to get full test list: $TEST_BINARY" | tee -a "$SUMMARY_JOURNAL"
            rm -f "$test_stamp_file" "$test_signature_file"
            return 1
        fi
    fi
    full_test_list=$(mktemp)
    selected_test_list=$(mktemp)
    group_manifest=$(mktemp)
    printf '%s\n' "$all_tests" > "$full_test_list"
    printf '%s\n' "$tests" > "$selected_test_list"
    if ! python3 "$SCRIPT_DIR/gtest_summary_groups.py" prepare "$group_manifest" \
        --full-list "$full_test_list" --selected-list "$selected_test_list" \
        --is-windows "$IS_WINDOWS" --encoding "${FILES_LANG#*.}" 2> "$REPORT_STATE/group_error"; then
        cat "$REPORT_STATE/group_error" >&2
        record_utf8_file "$REPORT_STATE/group_error"
        rm -f "$full_test_list" "$selected_test_list" "$group_manifest" "$test_stamp_file" "$test_signature_file"
        return 1
    fi
    rm -f "$full_test_list"

    if [ "${TESTFW_QUICKTEST:-0}" = "1" ] && [ "$test_count" -gt 0 ]; then
        run_all_tests_quick "$selected_test_list" "$test_count"
    else
        # テスト バイナリが標準入力を消費しないように、専用の記述子から読み取る。
        while IFS= read -r test_name_w_comment <&3; do
            if [ -z "$test_name_w_comment" ]; then
                continue
            fi
            run_test "$test_name_w_comment"
            # すべてのテストをやり切ったほうが使い勝手が良い
            # 失敗しない前提であれば、以下を活かしても良い
            #local result=$?
            #if [ "$result" -ne 0 ]; then
            #    return 1
            #fi
        done 3<<< "$tests"
    fi
    rm -f "$selected_test_list"

    if ! python3 "$SCRIPT_DIR/gtest_summary_groups.py" finish "$group_manifest" --counts-dir "$REPORT_STATE/counts" --encoding "${FILES_LANG#*.}"; then
        FAILURE_COUNT=$((FAILURE_COUNT + 1))
    fi
    rm -f "$group_manifest"

    printf '@test\t\n' >> "$SUMMARY_JOURNAL"

    # 全体結果を出力
    printf '\n----\n%s' "$test_summary"

    filtered=""
    if [[ "${GTEST_FILTER+x}" ]]; then
        filtered=" (filtered, $GTEST_FILTER)"
    fi

    echo -e "----\nTotal tests\t$test_count\e[33m$filtered\e[0m\nPassed\t\t$SUCCESS_COUNT\nWarning(s)\t$WARNING_COUNT\nFailed\t\t$FAILURE_COUNT"
    echo -e "----\nTotal tests\t$test_count$filtered\nPassed\t\t$SUCCESS_COUNT\nWarning(s)\t$WARNING_COUNT\nFailed\t\t$FAILURE_COUNT" >> "$SUMMARY_JOURNAL"

    # 再テスト スキップ判定用スタンプの更新
    # GTEST_FILTER によるフィルター実行ではなく、かつ全件失敗なし (クリーン) の場合のみ
    # スタンプを更新する。それ以外は、次回必ず再実行されるようスタンプを削除する。
    if [ $test_signature_ok -eq 1 ] && [ -s "$test_signature_file" ] \
        && [ -z "${GTEST_FILTER+x}" ] && [ $FAILURE_COUNT -eq 0 ]; then
        cp "$test_signature_file" "$test_stamp_file"
    else
        rm -f "$test_stamp_file"
    fi
    rm -f "$test_signature_file"

    if [ $IS_WINDOWS -ne 1 ] && [ -f coverage/accumulated_coverage.json ]; then
        gcovr --root "$WORKSPACE_DIR" --add-tracefile coverage/accumulated_coverage.json \
            --cobertura-pretty --output coverage/accumulated_coverage.xml 1> /dev/null 2>&1
    fi

    if [ -n "$TEST_SRCS" ] && [ -f coverage/accumulated_coverage.xml ]; then
        # TEST_SRCS が指定されている場合のみカバレッジ レポートを生成
        # 全体版 gcov の生成 (Linux でも cobertura2gcov.py を使用して出力)
        # 個別テストの gcov を残したままにせず、累積 XML から生成したファイルだけをコピーする
        rm -rf gcov/*
        python "$SCRIPT_DIR/cobertura2gcov.py" coverage/accumulated_coverage.xml gcov/ --encoding "${FILES_LANG#*.}" 1> /dev/null 2>&1

        if ls gcov/*.gcov 1> /dev/null 2>&1; then
            python3 "$SCRIPT_DIR/results_markdown.py" gcov --input gcov --encoding "${FILES_LANG#*.}" \
                --workspace "$WORKSPACE_DIR" --output "results/all_tests"
        fi

        if [ $IS_WINDOWS -ne 1 ]; then
            # Linux

            # lcov で生成したファイルを削除する
            # Delete any existing info files generated by lcov
            rm -rf obj/*.info lcov/*
            mkdir -p lcov

            # coverage/accumulated_coverage.xml をもとに、lcov の出力と互換性がある .info を生成する
            python "$SCRIPT_DIR/cobertura2lcov.py" coverage/accumulated_coverage.xml "obj/$TEST_BINARY.info" 1> /dev/null 2>&1

            # genhtml は空のファイルを指定するとエラーを出力して終了するため
            # lcov の出力ファイルが空でないか確認してから genhtml を実行する
            # genhtml fails on empty files; verify that .info is not empty first
            if [ -s "obj/$TEST_BINARY.info" ]; then
                genhtml --function-coverage -o lcov "obj/$TEST_BINARY.info" 1> /dev/null 2>&1
            fi
        else
            # Windows
            ReportGenerator -reports:./coverage/accumulated_coverage.xml -targetdir:results/all_tests/lcov -reporttypes:Html 1> /dev/null 2>&1
        fi

        # lcov の文字コード パッチ処理
        if [ $IS_WINDOWS -ne 1 ]; then
            # Linux
            if ls lcov/* 1> /dev/null 2>&1; then
                cp -rp lcov results/all_tests/.

                # FILES_LANG が utf-8 でない場合の処理
                if [[ ! "${FILES_LANG}" =~ [Uu][Tt][Ff][-+_]*8 ]]; then
                    find results/all_tests/lcov -name "*.gcov.html" | while read -r file; do
                        sed -i "s/charset=UTF-8/charset=${FILES_LANG#*.}/" "$file"
                    done
                fi
            fi
        fi

        echo "" | tee -a "$SUMMARY_JOURNAL"

        # Code Coverage Report
        python "$SCRIPT_DIR/cobertura2gcovr.py" coverage/accumulated_coverage.xml

        python3 "$SCRIPT_DIR/cobertura2gcovr.py" coverage/accumulated_coverage.xml --markdown > "$COVERAGE_MARKDOWN"

        # 全体カバレッジ計測用に、カバレッジ xml を保持
        cp -p coverage/accumulated_coverage.xml results/all_tests/coverage.xml
        if [ -f coverage/accumulated_coverage.json ]; then
            cp -p coverage/accumulated_coverage.json results/all_tests/coverage.json
        fi
    elif [ -n "$TEST_SRCS" ] && [ "$test_count" -gt 0 ]; then
        echo -e "\e[33m[ WARNING ]\e[0m Accumulated coverage file was not generated: coverage/accumulated_coverage.xml" | tee -a "$SUMMARY_JOURNAL"
    fi

    # Clean (サブディレクトリを含めて gcda ファイルをクリア)
    find . -name "*.gcda" -delete 2>/dev/null
    rm -rf obj/*.info gcov lcov coverage

    # Banner
    echo ""
    if [ $FAILURE_COUNT -eq 0 ]; then
        if [ $WARNING_COUNT -eq 0 ]; then
            bash "$SCRIPT_DIR/banner.sh" PASSED "\e[32m"
            echo ""
        else
            bash "$SCRIPT_DIR/banner.sh" WARNING "\e[33m"
            echo ""
            #return 1
        fi
    else
        bash "$SCRIPT_DIR/banner.sh" FAILED "\e[31m"
        echo ""
        return 1
    fi

    return 0
}

# 実行
main
exit $?
