#ifndef _TEST_PORT_H
#define _TEST_PORT_H

#include <cstddef>
#include <cstdint>
#include <vector>

namespace testing
{

/**
 * テストが待ち受けに使うポートの番号を 1 つ払い出す。
 *
 * 20000 から 32767 のうち、OS の一時的なポートの範囲に重ならない番号を候補とする。
 * 一時ディレクトリの共有ファイルに直近の 1024 件を記録し、ほかのプロセスを含めて
 * 直近に払い出した番号を避ける。
 * Linux は、0.0.0.0 で TCP または UDP が使用中の番号 (bind だけで待ち受けていない TCP を含む) を避ける。
 * Windows は、待ち受け中または接続中の TCP の番号、使用中の UDP の番号 (IPv4 と IPv6)、
 * ループバックで使用中の番号、OS や Hyper-V などが予約した除外範囲の番号を避ける。
 * 管理者が netsh で追加した除外範囲の番号は避けない。この番号でも待ち受けられる (Windows 11 ビルド 26100 で確認)。
 * Windows では、別のプログラムが TCP で bind だけを行い、まだ待ち受けていない番号は検出できない。
 *
 * テストが EXPECT_CALL でソケットやファイルの関数を設定する前 (SetUp の先頭など) に呼び出す。
 *
 * @return  払い出した番号。失敗時は 0 を返し、理由を標準エラー出力へ出す。
 */
extern uint16_t allocateTestPort();

/**
 * 互いに異なるポートの番号を count 個払い出す。
 *
 * 払い出しの規則は allocateTestPort() と同じ。連続した番号になるとは限らない。
 *
 * @param count  払い出す個数 (1024 以下)。
 * @param ports  払い出した番号の格納先。失敗時は空にする。
 * @return       すべて払い出せた場合は true。1 つでも失敗した場合は false を返し、理由を標準エラー出力へ出す。
 */
extern bool allocateTestPorts(size_t count, std::vector<uint16_t> &ports);

} // namespace testing

#endif // _TEST_PORT_H
