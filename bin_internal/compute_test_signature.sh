#!/bin/bash

# テストの実行の省略判定と、テストのビルド時の入力の記録が共有する、入力の署名を計算する。
#   - 署名の出力: bash compute_test_signature.sh
#   - 取り込み対象のソースの一覧の出力: bash compute_test_signature.sh --list-test-sources
#     (ソースとそのディレクトリを、NUL 区切りで交互に出力する)
# テスト ディレクトリ (カレント ディレクトリ) で、make が exec_test_c_cpp.sh へ渡すのと同じ環境変数
# TEST_SRCS、ADD_SRCS、MAKEFW_TEST_LIBS を指定して実行する。
# 呼び出し元は次の 2 つ。
#   - exec_test_c_cpp.sh (test.stamp の署名)
#   - makefw の makesrc_c_cpp.mk (テストの実行ファイルのリンク後に、obj/build_input.signature へ記録)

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

# make が渡す空白区切りのリストを配列へ読み、共通配置先の空白を保護する。
# 改行区切りの明示指定も受け付ける。
# 保護する接頭辞は最初に必要になったときに 1 回だけ求め、cygpath の起動を抑える。
# cygpath -w の結果は cygpath -m の区切り文字を逆斜線にしたものと同じため、-m だけを起動する。
declare -a PATH_LIST_PREFIXES=()
function parse_path_list() {
    local -n destination="$1"
    local value="$2"
    local prefix token mixed_path
    destination=()
    if [ -z "${value//[[:space:]]/}" ]; then
        return
    fi
    if [[ "$value" == *$'\n'* ]]; then
        mapfile -t destination <<< "$value"
        return
    fi
    if [ ${#PATH_LIST_PREFIXES[@]} -eq 0 ]; then
        PATH_LIST_PREFIXES=("$WORKSPACE_DIR" "$PWD")
        if [ "$IS_WINDOWS" -eq 1 ]; then
            mixed_path=$(cygpath -m "$WORKSPACE_DIR")
            PATH_LIST_PREFIXES+=("$mixed_path" "${mixed_path//\//\\}")
        fi
    fi
    for prefix in "${PATH_LIST_PREFIXES[@]}"; do
        [ -n "$prefix" ] || continue
        value=${value//"$prefix"/"${prefix// /__MAKEFW_SPACE__}"}
    done
    IFS=$' \t\n' read -r -a destination <<< "$value"
    for token in "${!destination[@]}"; do
        destination[$token]=${destination[$token]//__MAKEFW_SPACE__/ }
    done
}
declare -a TEST_SOURCE_FILES TEST_SOURCE_DIRS ADD_SOURCE_FILES TEST_LIBRARY_FILES
parse_path_list TEST_SOURCE_FILES "${TEST_SRCS:-}"
parse_path_list ADD_SOURCE_FILES "${ADD_SRCS:-}"
parse_path_list TEST_LIBRARY_FILES "${MAKEFW_TEST_LIBS:-}"

# ソース ファイルのエンコード指定から LANG を得る
FILES_LANG=$(bash "$WORKSPACE_DIR/framework/makefw/bin_internal/get_files_lang.sh" "$WORKSPACE_DIR")

# サブディレクトリの makefile が TEST_SRCS に指定したソースを加え、
# TEST_SOURCE_FILES と TEST_SOURCE_DIRS を完成させる。
# 全体のカバレッジの対象は、起点とサブディレクトリの TEST_SRCS を合わせたものとする。
# 起点の指定順を先に保ち、サブディレクトリの分はパスの昇順で続け、重複は除く。
# テスト対象のソースは TEST_SRCS を指定した makefile のディレクトリへ取り込まれて
# コンパイルされるため、そのディレクトリを TEST_SOURCE_DIRS に記録する
# (Windows の OpenCppCoverage の --sources に使う)。
# 子の設定は makefw 自身に解釈させる。引用した配置先を文字列分割しない。
function collect_test_sources() {
    TEST_SOURCE_DIRS=()
    local source_file
    local -A seen_sources=()
    for source_file in "${TEST_SOURCE_FILES[@]}"; do
        TEST_SOURCE_DIRS+=(".")
        seen_sources["$source_file"]=1
    done
    local child_makefile child_dir source report_file
    local -A child_source_dirs=()
    local make_command="${MAKEFW_SUBDIR_MAKE:-make}"
    report_file=$(mktemp)
    while IFS= read -r -d '' child_makefile; do
        child_dir=${child_makefile%/*}
        if ! MAKEFLAGS= MFLAGS= "$make_command" --no-print-directory -s \
            -C "$child_dir" -f makefile -f "$SCRIPT_DIR/query_test_sources.mk" \
            MAKEFW_BUILD=0 SUBDIRS= "MAKEFW_TEST_SRC_REPORT_FILE=$report_file" \
            __testfw_query_sources; then
            rm -f "$report_file"
            return 1
        fi
        while IFS= read -r -d '' source; do
            [ -n "$source" ] || continue
            # makefw は、Windows でワークスペースのパスが空白を含まない場合、TEST_SRCS を絶対パスで返す。
            case "$source" in
                /* | [A-Za-z]:/*) ;;
                *) source="$child_dir/$source" ;;
            esac
            source_file=$(realpath -m --relative-to="$PWD" "$source") || {
                rm -f "$report_file"
                return 1
            }
            if [ -z "${child_source_dirs[$source_file]+x}" ]; then
                child_source_dirs["$source_file"]=$child_dir
            fi
        done < "$report_file"
    done < <(find . -mindepth 2 -type f -name makefile -print0 2>/dev/null | LC_ALL=C sort -z)
    rm -f "$report_file"
    if [ ${#child_source_dirs[@]} -gt 0 ]; then
        local -a child_sources=()
        mapfile -d '' -t child_sources < <(printf '%s\0' "${!child_source_dirs[@]}" | LC_ALL=C sort -z)
        for source_file in "${child_sources[@]}"; do
            [ -z "${seen_sources[$source_file]+x}" ] || continue
            seen_sources["$source_file"]=1
            TEST_SOURCE_FILES+=("$source_file")
            TEST_SOURCE_DIRS+=("${child_source_dirs[$source_file]}")
        done
    fi
    return 0
}

# leaf ディレクトリの再テスト スキップ判定に使うシグネチャを生成する。
# 次の入力の MD5 チェックサムを計算し、ソート済みの "<hash>  <相対パス>" 形式で出力する。
#   - テスト ソース (TEST_SRCS、ADD_SRCS、このディレクトリ直下の *.c/*.cc/*.cpp)
#   - このディレクトリ直下の makepart.mk・makelocal.mk
#   - リンクするライブラリ (MAKEFW_TEST_LIBS)
#   - サブ手順の抜粋元のソースと、相対 include のヘッダー (test_subprocedures.py --list-inputs)
#   - testfw のスクリプト (範囲は list_signature_scripts.sh で定義)
#   - makefw の入力 (範囲は makefw の list_signature_inputs.sh で定義)
# テスト ソース・make ファイル・ライブラリが 1 つも無い場合、入力の一覧の取得に失敗した場合、
# またはいずれかの MD5 計算に失敗した場合は
# 何も出力せず終了コード 1 を返す (呼び出し側はスキップ判定・スタンプ書き込みの
# 両方を諦め、必ずテストを実行する)。
function compute_test_signature() {
    local -a sig_srcs=()
    local src

    for src in "${TEST_SOURCE_FILES[@]}" "${ADD_SOURCE_FILES[@]}"; do
        [ -n "$src" ] && sig_srcs+=("$src")
    done
    for src in makepart.mk makelocal.mk; do
        [ -f "$src" ] && sig_srcs+=("$src")
    done
    for src in "${TEST_LIBRARY_FILES[@]}"; do
        [ -n "$src" ] && [ -f "$src" ] && sig_srcs+=("$src")
    done
    # このディレクトリ直下で自動収集・コンパイルされる *.c/*.cc/*.cpp も対象に含める。
    # TEST_SRCS/ADD_SRCS には現れないテスト コード自体 (gtest の *Test.cc 等) の変更を
    # 検出するため。*.inject.* も対象ソースへ結合されて実際の挙動に影響するため含める。
    for src in *.c *.cc *.cpp; do
        [ -f "$src" ] && sig_srcs+=("$src")
    done

    if [ ${#sig_srcs[@]} -eq 0 ]; then
        return 1
    fi

    # 抜粋する共通ソースと相対 include のヘッダーも変更検出に含める。
    local evidence_sources
    if ! evidence_sources=$(python3 "$SCRIPT_DIR/test_subprocedures.py" \
        --list-inputs --is-windows "$IS_WINDOWS" --encoding "${FILES_LANG#*.}"); then
        return 1
    fi
    while IFS= read -r src; do
        [ -n "$src" ] && sig_srcs+=("$src")
    done <<< "$evidence_sources"

    # 集計処理を変更した場合も古いエビデンスを再利用しない。
    # 対象のスクリプトの範囲は、app 直下の判定と共有する list_signature_scripts.sh で定義する。
    local signature_scripts
    if ! signature_scripts=$(bash "$SCRIPT_DIR/list_signature_scripts.sh") || [ -z "$signature_scripts" ]; then
        return 1
    fi
    while IFS= read -r src; do
        [ -n "$src" ] && sig_srcs+=("$src")
    done <<< "$signature_scripts"

    # makefw のテンプレートとスクリプトを変えると、テスト ソースに変更がなくても
    # テストの実行ファイルが作り直されるため、makefw の入力も含める。
    # 範囲は makefw の list_signature_inputs.sh で定義し、app 直下の判定と共有する。
    local makefw_inputs
    if ! makefw_inputs=$(bash "$WORKSPACE_DIR/framework/makefw/bin_internal/list_signature_inputs.sh") \
        || [ -z "$makefw_inputs" ]; then
        return 1
    fi
    while IFS= read -r src; do
        [ -n "$src" ] && sig_srcs+=("$src")
    done <<< "$makefw_inputs"

    # 入力ごとに realpath / cygpath / md5sum を起動すると、Windows ではプロセス生成の時間が
    # 入力の数だけかかる。MSYS パスの変換 (cygpath -m) と Python による MD5 計算・
    # ワークスペース相対パス正規化・ソートをそれぞれ 1 回の起動でまとめて行う。
    local ws_for_py="$WORKSPACE_DIR"
    local -a srcs_for_py=("${sig_srcs[@]}")
    if [ "$IS_WINDOWS" -eq 1 ]; then
        local cygpath_out
        if ! cygpath_out=$(cygpath -m -- "$WORKSPACE_DIR" "${sig_srcs[@]}" 2>/dev/null); then
            return 1
        fi
        local -a converted_paths=()
        mapfile -t converted_paths <<< "$cygpath_out"
        if [ "${#converted_paths[@]}" -ne $(( ${#sig_srcs[@]} + 1 )) ]; then
            return 1
        fi
        ws_for_py="${converted_paths[0]}"
        srcs_for_py=("${converted_paths[@]:1}")
    fi

    python3 -c '
import hashlib, os, sys
if hasattr(sys.stdout, "reconfigure"):
    sys.stdout.reconfigure(encoding="utf-8", newline="\n")
is_win = sys.argv[1] == "1"
ws = os.path.realpath(sys.argv[2]).replace("\\", "/").rstrip("/")
if is_win and len(ws) >= 2 and ws[1] == ":":
    ws = ws[0].upper() + ws[1:]
prefix = (ws + "/") if ws else "/"
entries = []
for p in sys.argv[3:]:
    try:
        # 大きな mock のライブラリ (数 GB) でもメモリの使用量を一定にするため、1 MiB ごとのブロックで読む。
        h = hashlib.md5()
        with open(p, "rb") as f:
            for chunk in iter(lambda: f.read(1 << 20), b""):
                h.update(chunk)
        digest = h.hexdigest()
    except OSError:
        sys.exit(1)
    norm = os.path.realpath(p).replace("\\", "/")
    if is_win and len(norm) >= 2 and norm[1] == ":":
        norm = norm[0].upper() + norm[1:]
    if norm.startswith(prefix):
        rel = norm[len(prefix):]
    elif is_win and len(norm) >= 3 and norm[1] == ":" and norm[2] == "/":
        rel = "/" + norm[0].lower() + norm[2:]
    else:
        rel = norm
    entries.append(f"{digest}  {rel}\n")
entries.sort()
sys.stdout.write("".join(entries))
' "$IS_WINDOWS" "$ws_for_py" "${srcs_for_py[@]}"
}

case "${1:-}" in
    --list-test-sources)
        collect_test_sources || exit 1
        for index in "${!TEST_SOURCE_FILES[@]}"; do
            printf '%s\0%s\0' "${TEST_SOURCE_FILES[$index]}" "${TEST_SOURCE_DIRS[$index]:-.}"
        done
        ;;
    "")
        collect_test_sources || exit 1
        compute_test_signature
        exit $?
        ;;
    *)
        echo "Usage: $0 [--list-test-sources]" >&2
        exit 2
        ;;
esac
