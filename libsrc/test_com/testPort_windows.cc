#ifdef _WIN32

/* テスト用ポートの払い出しの Windows 固有の実装。 */

    #include "testPort_impl.h"

    #include <cstddef>
    #include <cstdio>
    #include <mutex>
    #include <string>

    /* iphlpapi.h と windows.h は、winsock2.h と ws2tcpip.h の後に include する。 */
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #include <iphlpapi.h>
    #include <windows.h>
    #pragma comment(lib, "ws2_32.lib")
    #pragma comment(lib, "iphlpapi.lib")

namespace testing
{
namespace test_port_internal
{
namespace
{

/** Windows の既定の動的ポートの範囲。 */
constexpr port_range DEFAULT_DYNAMIC_RANGE = {49152U, 65535U};

/** 使用中の一覧の取得を、大きさの不足で取り直す回数を含めて試みる上限。 */
constexpr int TABLE_MAX_ATTEMPTS = 5;

bool get_registry_wide_path(std::wstring &path, unsigned long &error);
bool start_winsock(const char *caller);
bool check_tables(const char *caller, uint16_t port, probe_result &result);
bool get_table(const char *caller, bool tcp, ULONG family, std::vector<DWORD> &buffer);
template <typename Table> bool table_has_port(const std::vector<DWORD> &buffer, uint16_t port);
bool try_bind(const char *caller, int type, int protocol, uint16_t port, probe_result &result);
std::string to_utf8(const std::wstring &text);
void report_error(const char *caller, const char *function, unsigned long error);

} // namespace

/* Doxygen コメントは、宣言に記載 */

port_range get_ephemeral_range()
{
    /* 既定の動的ポートの範囲の外から払い出す。
     * OS や Hyper-V などが予約した除外範囲は bind の確認で避ける。
     * see: https://learn.microsoft.com/en-us/troubleshoot/windows-server/networking/default-dynamic-port-range-tcpip-chang */
    return DEFAULT_DYNAMIC_RANGE;
}

/* Doxygen コメントは、宣言に記載 */

std::string registry_path()
{
    std::wstring path;
    unsigned long error = 0U;

    if (!get_registry_wide_path(path, error))
    {
        return std::string();
    }

    return to_utf8(path);
}

/* Doxygen コメントは、宣言に記載 */

bool registry_open(const char *caller, registry_file &file)
{
    std::wstring path;
    unsigned long error = 0U;

    if (!get_registry_wide_path(path, error))
    {
        report_error(caller, "GetTempPathW", error);
        return false;
    }

    HANDLE handle = CreateFileW(path.c_str(), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                                OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);

    if (handle == INVALID_HANDLE_VALUE)
    {
        report_error(caller, "CreateFileW", GetLastError());
        return false;
    }

    OVERLAPPED overlapped = {};

    if (!LockFileEx(handle, LOCKFILE_EXCLUSIVE_LOCK, 0U, MAXDWORD, MAXDWORD, &overlapped))
    {
        report_error(caller, "LockFileEx", GetLastError());
        CloseHandle(handle);
        return false;
    }

    file.value = reinterpret_cast<intptr_t>(handle);

    return true;
}

/* Doxygen コメントは、宣言に記載 */

bool registry_read(const char *caller, registry_file &file, std::vector<uint8_t> &bytes)
{
    HANDLE handle = reinterpret_cast<HANDLE>(file.value);
    LARGE_INTEGER size = {};

    if (!GetFileSizeEx(handle, &size))
    {
        report_error(caller, "GetFileSizeEx", GetLastError());
        return false;
    }

    if (size.QuadPart != static_cast<LONGLONG>(REGISTRY_SIZE))
    {
        /* 大きさが違う記録は読まずに初期化の対象とする。 */
        bytes.clear();
        return true;
    }

    bytes.assign(REGISTRY_SIZE, 0U);

    OVERLAPPED overlapped = {};
    DWORD read_size = 0U;

    if (!ReadFile(handle, bytes.data(), static_cast<DWORD>(bytes.size()), &read_size, &overlapped))
    {
        report_error(caller, "ReadFile", GetLastError());
        return false;
    }

    bytes.resize(read_size);

    return true;
}

/* Doxygen コメントは、宣言に記載 */

bool registry_write(const char *caller, registry_file &file, const std::vector<uint8_t> &bytes)
{
    HANDLE handle = reinterpret_cast<HANDLE>(file.value);
    OVERLAPPED overlapped = {};
    DWORD written = 0U;

    if (!WriteFile(handle, bytes.data(), static_cast<DWORD>(bytes.size()), &written, &overlapped))
    {
        report_error(caller, "WriteFile", GetLastError());
        return false;
    }

    if (written != bytes.size())
    {
        fprintf(stderr, "%s: WriteFile wrote %lu of %zu bytes.\n", caller, static_cast<unsigned long>(written),
                bytes.size());
        return false;
    }

    LARGE_INTEGER end = {};

    end.QuadPart = static_cast<LONGLONG>(bytes.size());

    if (!SetFilePointerEx(handle, end, nullptr, FILE_BEGIN) || !SetEndOfFile(handle))
    {
        report_error(caller, "SetEndOfFile", GetLastError());
        return false;
    }

    return true;
}

/* Doxygen コメントは、宣言に記載 */

void registry_close(registry_file &file)
{
    if (file.value == -1)
    {
        return;
    }

    HANDLE handle = reinterpret_cast<HANDLE>(file.value);
    OVERLAPPED overlapped = {};

    /* 閉じればロックは解放されるため、失敗しても続ける。 */
    (void)UnlockFileEx(handle, 0U, MAXDWORD, MAXDWORD, &overlapped);
    CloseHandle(handle);
    file.value = -1;
}

/* Doxygen コメントは、宣言に記載 */

/**
 * @details 使用中の一覧の照合と、127.0.0.1 への bind の確認が、どちらも空きを示した場合だけ AVAILABLE を返す。
 * 待ち受け中または接続中の TCP の番号、使用中の UDP の番号 (IPv4 と IPv6)、ループバックで使用中の番号、
 * OS や Hyper-V などが予約した除外範囲の番号は IN_USE になる。
 * 管理者が netsh で追加した除外範囲の番号は bind が成功し、待ち受けにも使えるため、AVAILABLE のままとする
 * (Windows 11 ビルド 26100 で確認)。
 * 別のプログラムが TCP で bind だけを行い、まだ待ち受けていない番号は一覧に現れないため検出できない。
 *
 * 0.0.0.0 への bind は、新しい実行ファイルごとに Firewall の確認画面を出させるため行わない。
 * 127.0.0.1 への bind は、ワイルドカードのアドレス (0.0.0.0 など) で使用中の番号と衝突しないため、
 * その番号を検出できない。そのため、TCP と UDP の使用中の一覧を照合する。
 * see: https://learn.microsoft.com/en-us/windows/win32/winsock/using-so-reuseaddr-and-so-exclusiveaddruse
 * see: https://learn.microsoft.com/en-us/windows/win32/api/iphlpapi/nf-iphlpapi-getextendedtcptable
 * see: https://learn.microsoft.com/en-us/windows/win32/api/iphlpapi/nf-iphlpapi-getextendedudptable
 */
probe_result probe_port(const char *caller, uint16_t port)
{
    if (!start_winsock(caller))
    {
        return probe_result::FAILED;
    }

    probe_result result = probe_result::AVAILABLE;

    if (!check_tables(caller, port, result) || result != probe_result::AVAILABLE)
    {
        return result;
    }

    if (!try_bind(caller, SOCK_STREAM, IPPROTO_TCP, port, result) || result != probe_result::AVAILABLE)
    {
        return result;
    }

    (void)try_bind(caller, SOCK_DGRAM, IPPROTO_UDP, port, result);

    return result;
}

namespace
{

/**
 * %TEMP% (GetTempPathW の結果) の下の記録のファイルのパスを返す。
 */
bool get_registry_wide_path(std::wstring &path, unsigned long &error)
{
    constexpr DWORD kTempDirWcharCount = MAX_PATH + 1U;
    wchar_t dir[kTempDirWcharCount] = {};
    DWORD dir_wchar_len = GetTempPathW(kTempDirWcharCount, dir);

    if (dir_wchar_len == 0U)
    {
        error = GetLastError();
        return false;
    }

    if (dir_wchar_len > MAX_PATH)
    {
        error = ERROR_INSUFFICIENT_BUFFER;
        return false;
    }

    path = std::wstring(dir, dir_wchar_len) + L"testfw-port-registry.bin";

    return true;
}

/**
 * プロセスで 1 回だけ WSAStartup を呼ぶ。WSACleanup は呼ばず、プロセスの終了で解放する。
 */
bool start_winsock(const char *caller)
{
    static std::once_flag s_once;
    static int s_result = 0;

    std::call_once(s_once,
                   []()
                   {
                       WSADATA data = {};
                       s_result = WSAStartup(MAKEWORD(2, 2), &data);
                   });
    if (s_result != 0)
    {
        report_error(caller, "WSAStartup", static_cast<unsigned long>(s_result));
        return false;
    }

    return true;
}

/**
 * TCP と UDP の、IPv4 と IPv6 の使用中の一覧に、ローカルの番号が port の項目があるかを確かめる。
 * TCP は状態 (待ち受け、接続、TIME_WAIT など) を問わない。
 * 項目があれば result を IN_USE にして true を返す。一覧の取得の失敗は result を FAILED にして false を返す。
 */
bool check_tables(const char *caller, uint16_t port, probe_result &result)
{
    std::vector<DWORD> buffer;

    if (!get_table(caller, true, AF_INET, buffer))
    {
        result = probe_result::FAILED;
        return false;
    }

    bool found = table_has_port<MIB_TCPTABLE_OWNER_PID>(buffer, port);

    if (!found)
    {
        if (!get_table(caller, true, AF_INET6, buffer))
        {
            result = probe_result::FAILED;
            return false;
        }

        found = table_has_port<MIB_TCP6TABLE_OWNER_PID>(buffer, port);
    }

    if (!found)
    {
        if (!get_table(caller, false, AF_INET, buffer))
        {
            result = probe_result::FAILED;
            return false;
        }

        found = table_has_port<MIB_UDPTABLE_OWNER_PID>(buffer, port);
    }

    if (!found)
    {
        if (!get_table(caller, false, AF_INET6, buffer))
        {
            result = probe_result::FAILED;
            return false;
        }

        found = table_has_port<MIB_UDP6TABLE_OWNER_PID>(buffer, port);
    }

    if (found)
    {
        result = probe_result::IN_USE;
    }

    return true;
}

/**
 * TCP (tcp が true) または UDP の、family (AF_INET または AF_INET6) の使用中の一覧を buffer へ取得する。
 * 必要な大きさを問い合わせてから確保し、ERROR_INSUFFICIENT_BUFFER の場合は TABLE_MAX_ATTEMPTS 回まで取り直す。
 * 失敗時は関数名とエラーの値を標準エラー出力へ出し、false を返す。
 */
bool get_table(const char *caller, bool tcp, ULONG family, std::vector<DWORD> &buffer)
{
    const char *function = tcp ? "GetExtendedTcpTable" : "GetExtendedUdpTable";
    DWORD size = 0U;

    buffer.clear();

    for (int attempt = 0; attempt < TABLE_MAX_ATTEMPTS; attempt++)
    {
        PVOID data = buffer.empty() ? nullptr : static_cast<PVOID>(buffer.data());
        DWORD ret = tcp ? GetExtendedTcpTable(data, &size, FALSE, family, TCP_TABLE_OWNER_PID_ALL, 0U)
                        : GetExtendedUdpTable(data, &size, FALSE, family, UDP_TABLE_OWNER_PID, 0U);

        if (ret == NO_ERROR)
        {
            return true;
        }

        if (ret != ERROR_INSUFFICIENT_BUFFER)
        {
            report_error(caller, function, ret);
            return false;
        }

        /* DWORD の配列で確保し、一覧の構造体の境界を揃える。 */
        buffer.assign((static_cast<size_t>(size) + sizeof(DWORD) - 1U) / sizeof(DWORD), 0U);
    }

    report_error(caller, function, ERROR_INSUFFICIENT_BUFFER);

    return false;
}

/**
 * 取得した一覧 (Table は MIB_TCPTABLE_OWNER_PID などの型) に、ローカルの番号が port の項目があれば true を返す。
 * dwLocalPort は下位 16 ビットにネットワーク バイト オーダーで番号を持つ。
 */
template <typename Table> bool table_has_port(const std::vector<DWORD> &buffer, uint16_t port)
{
    size_t bytes = buffer.size() * sizeof(DWORD);

    if (bytes < offsetof(Table, table))
    {
        return false;
    }

    const Table *table = reinterpret_cast<const Table *>(buffer.data());
    size_t capacity = (bytes - offsetof(Table, table)) / sizeof(table->table[0]);
    size_t entries = static_cast<size_t>(table->dwNumEntries);
    size_t count = (entries < capacity) ? entries : capacity;

    for (size_t index = 0U; index < count; index++)
    {
        if (ntohs(static_cast<u_short>(table->table[index].dwLocalPort & 0xFFFFU)) == port)
        {
            return true;
        }
    }

    return false;
}

/**
 * type のソケットを作り、アドレスの再利用の指定なしで 127.0.0.1 の port へ bind して閉じる。
 * bind の失敗は result を IN_USE にして true を返す。それ以外の失敗は result を FAILED にして false を返す。
 */
bool try_bind(const char *caller, int type, int protocol, uint16_t port, probe_result &result)
{
    SOCKET sock = socket(AF_INET, type, protocol);

    if (sock == INVALID_SOCKET)
    {
        report_error(caller, "socket", static_cast<unsigned long>(WSAGetLastError()));
        result = probe_result::FAILED;
        return false;
    }

    sockaddr_in addr = {};

    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    addr.sin_port = htons(port);

    if (::bind(sock, reinterpret_cast<sockaddr *>(&addr), static_cast<int>(sizeof(addr))) == SOCKET_ERROR)
    {
        /* WSAEADDRINUSE のほか、OS や Hyper-V などが予約した除外範囲は WSAEACCES になる。
         * どちらも使用できない番号として扱う。 */
        result = probe_result::IN_USE;
    }

    closesocket(sock);

    return true;
}

std::string to_utf8(const std::wstring &text)
{
    int size =
        WideCharToMultiByte(CP_UTF8, 0, text.c_str(), static_cast<int>(text.size()), nullptr, 0, nullptr, nullptr);

    if (size <= 0)
    {
        return std::string();
    }

    std::string utf8(static_cast<size_t>(size), '\0');

    WideCharToMultiByte(CP_UTF8, 0, text.c_str(), static_cast<int>(text.size()), &utf8[0], size, nullptr, nullptr);

    return utf8;
}

void report_error(const char *caller, const char *function, unsigned long error)
{
    fprintf(stderr, "%s: %s failed: error=%lu\n", caller, function, error);
}

} // namespace
} // namespace test_port_internal
} // namespace testing

#endif /* _WIN32 */
