/* DLL/SO のエクスポート シンボル検証と、公開ヘッダーの export マクロ付け忘れ検出の共通処理。
 * app 固有のエクスポート テーブル定義 (EXPORT_ENTRY マクロ) やパス組み立てはこのファイルに置かない。 */

#include <export_check.h>

#include <processController.h>
#include <test_com.h>

#include <cctype>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <regex>
#include <sstream>

#ifndef _WIN32
    #include <unistd.h>
#endif /* _WIN32 */

namespace testing
{

string joinNames(const vector<string> &names)
{
    string joined;

    for (size_t i = 0; i < names.size(); ++i)
    {
        if (i > 0)
        {
            joined += ", ";
        }

        joined += names[i];
    }

    return joined;
}

namespace
{

#ifdef _WIN32
// dumpbin /exports (Windows) の出力からエクスポート シンボル名を抽出する。
// 例: "          1    0 0001D370 ChangeServiceConfig2U = ChangeServiceConfig2U"
set<string> parseDumpbinExportNames(const string &stdout_text)
{
    set<string> names;
    static const regex line_pattern(R"(^\s*\d+\s+[0-9A-Fa-f]+\s+[0-9A-Fa-f]+\s+(\S+))");
    istringstream iss(stdout_text);
    string line;

    while (getline(iss, line))
    {
        smatch m;

        if (regex_search(line, m, line_pattern))
        {
            names.insert(m[1].str());
        }
    }

    return names;
}
#endif /* _WIN32 */

#ifndef _WIN32
// nm -D --defined-only (Linux) の出力からエクスポート シンボル名を抽出する。
// 例: "0000000000012340 T mylib_open"
set<string> parseNmExportNames(const string &stdout_text)
{
    set<string> names;
    static const regex line_pattern(R"(^[0-9A-Fa-f]+\s+\S\s+(\S+)\s*$)");
    istringstream iss(stdout_text);
    string line;

    while (getline(iss, line))
    {
        smatch m;

        if (regex_search(line, m, line_pattern))
        {
            names.insert(m[1].str());
        }
    }

    return names;
}
#endif /* _WIN32 */

#ifndef _WIN32
// startProcess (Linux) は execv で子プロセスを起動するため PATH 探索を行わず、
// 絶対パスの指定を要求する (see: framework/testfw/docs/process-control-api.md)。
// "nm" のような裸のコマンド名を PATH から解決し、絶対パスへ変換する。
// 見つからない場合は command をそのまま返し、startProcess 側の失敗として扱う。
string resolveOnPath(const string &command)
{
    const char *path_env = getenv("PATH");
    if (path_env == nullptr)
    {
        return command;
    }

    istringstream iss(path_env);
    string dir;

    while (getline(iss, dir, ':'))
    {
        if (dir.empty())
        {
            continue;
        }

        string candidate = dir + "/" + command;
        if (access(candidate.c_str(), X_OK) == 0)
        {
            return candidate;
        }
    }

    return command;
}
#endif /* _WIN32 */

} // namespace

set<string> getActualExportNames(const string &dll_or_so_path)
{
    ProcessOptions opts;

    printf("  > getActualExportNames 対象=\"%s\"\n", dll_or_so_path.c_str());

#ifndef _WIN32
    string nm_path = resolveOnPath("nm");
    printf("  > getActualExportNames 実行コマンド: %s -D --defined-only \"%s\"\n", nm_path.c_str(),
           dll_or_so_path.c_str());
    ProcessResult res = startProcess(nm_path, {"-D", "--defined-only", dll_or_so_path}, opts);
    if (res.exit_code != 0)
    {
        ADD_FAILURE() << "nm -D --defined-only の実行に失敗しました (exit_code=" << res.exit_code
                      << "): " << res.stderr_out;
        return {};
    }

    set<string> names = parseNmExportNames(res.stdout_out);
#else
    printf("  > getActualExportNames 実行コマンド: dumpbin /exports \"%s\"\n", dll_or_so_path.c_str());
    ProcessResult res = startProcess("dumpbin", {"/exports", dll_or_so_path}, opts);
    if (res.exit_code != 0)
    {
        ADD_FAILURE() << "dumpbin /exports の実行に失敗しました (exit_code=" << res.exit_code
                      << "): " << res.stderr_out;
        return {};
    }

    set<string> names = parseDumpbinExportNames(res.stdout_out);
#endif

    if (names.empty())
    {
        ADD_FAILURE() << "エクスポート シンボルを 1 件も取得できませんでした。対象: " << dll_or_so_path
                      << " 出力: " << res.stdout_out;
    }

    printf("  > getActualExportNames 実際のエクスポート シンボル数=%zu\n", names.size());

    for (const auto &name : names)
    {
        printf("  >   actual: %s\n", name.c_str());
    }

    return names;
}

namespace
{

#ifndef _WIN32
// Linux の nm -D --defined-only が返すリンカー合成シンボル。
// 公開 API のアンダースコア始まり (_cplat_* 等) は除外しない。
bool isLinkerSyntheticSymbol(const string &name)
{
    return name == "__bss_start" || name == "_edata" || name == "_end";
}
#endif /* _WIN32 */

} // namespace

// [サブ手順 名前=testing.expectExportNamesMatch]
void expectExportNamesMatch(const set<string> &expected, const set<string> &actual,
                            const map<string, string> &signatures)
{
    set<string> actual_for_match;

    for (const auto &name : actual)
    {
#ifndef _WIN32
        if (isLinkerSyntheticSymbol(name))
        {
            printf("  >   actual (ignored linker synthetic): %s\n", name.c_str());
            continue;
        }
#endif /* _WIN32 */
        actual_for_match.insert(name);
    }

    printf("  > expectExportNamesMatch 期待シンボル数=%zu 実際のシンボル数=%zu (検査対象=%zu)\n", expected.size(),
           actual.size(), actual_for_match.size());

    vector<string> missing;

    for (const auto &name : expected)
    {
        bool found = actual_for_match.find(name) != actual_for_match.end();
        auto sig_it = signatures.find(name);
        if (sig_it != signatures.end())
        {
            printf("  >   expected: %s [%s] sig=%s\n", name.c_str(), found ? "OK" : "MISSING", sig_it->second.c_str());
        }
        else
        {
            printf("  >   expected: %s [%s]\n", name.c_str(), found ? "OK" : "MISSING");
        }

        if (!found)
        {
            missing.push_back(name);
        }
    }

    EXPECT_TRUE(missing.empty()) << "不足しているエクスポート: " << joinNames(missing);

    // [確認_正常系] - missing.empty() の戻り値が true であること。

    // Windows (明示 dllexport) と Linux (-fvisibility=hidden + 公開印 default) の双方で、
    // 期待テーブルとの過不足なし完全一致を要求する。
    vector<string> extra;

    for (const auto &name : actual_for_match)
    {
        if (expected.find(name) == expected.end())
        {
            printf("  >   extra: %s [EXTRA]\n", name.c_str());
            extra.push_back(name);
        }
    }

    EXPECT_TRUE(extra.empty()) << "想定外のエクスポート: " << joinNames(extra);

    // [確認_正常系] - extra.empty() の戻り値が true であること。
}
// [サブ手順終了]

vector<string> findUndecoratedExternVariables(const string &include_dir, const string &export_macro_name)
{
    vector<string> undecorated;
    static const regex extern_c_pattern(R"(^\s*extern\s+"C")");
    static const regex extern_var_pattern(R"(^\s*extern\s+[^()]+;\s*(//.*)?$)");

    printf("  > findUndecoratedExternVariables include_dir=\"%s\" export_macro_name=\"%s\"\n", include_dir.c_str(),
           export_macro_name.c_str());

    namespace fs = std::filesystem;
    if (!fs::exists(include_dir))
    {
        printf("  > findUndecoratedExternVariables include_dir が存在しないため走査対象なし\n");
        return undecorated;
    }

    size_t header_count = 0;

    for (const auto &entry : fs::recursive_directory_iterator(include_dir))
    {
        if (!entry.is_regular_file() || entry.path().extension() != ".h")
        {
            continue;
        }

        ++header_count;
        printf("  >   header: %s\n", entry.path().string().c_str());

        ifstream ifs(entry.path());
        string line;

        while (getline(ifs, line))
        {
            if (regex_search(line, extern_c_pattern))
            {
                continue;
            }

            if (!regex_search(line, extern_var_pattern))
            {
                continue;
            }

            bool decorated = line.find(export_macro_name) != string::npos;
            printf("  >     variable: %s [%s]\n", line.c_str(), decorated ? "OK" : "MISSING_EXPORT");

            if (!decorated)
            {
                undecorated.push_back(entry.path().string() + ": " + line);
            }
        }
    }

    printf("  > findUndecoratedExternVariables 走査したヘッダー数=%zu %s を伴わない extern 変数宣言=%zu 件\n",
           header_count, export_macro_name.c_str(), undecorated.size());

    return undecorated;
}

string identManifestSymbolName(const string &target)
{
    // gen_ident_manifest.py の sanitize_symbol() と同じ規則: [^A-Za-z0-9_] を '_' に置換する。
    string sanitized = target;
    for (char &c : sanitized)
    {
        if (!isalnum(static_cast<unsigned char>(c)) && c != '_')
        {
            c = '_';
        }
    }

    if (!sanitized.empty() && isdigit(static_cast<unsigned char>(sanitized[0])))
    {
        sanitized = "_" + sanitized;
    }

    return "_ident_manifest_" + sanitized;
}

} // namespace testing
