"""テスト 1 件あたりの上限時間 (TESTFW_TEST_TIMEOUT_SEC) を検証する。

C/C++ は、指定した秒数だけ眠るテストを含む Google Test の実行ファイルを作り、
exec_test_c_cpp.sh の個別実行と一括実行で確かめる。
.NET は、応答しない偽の dotnet を DOTNET で指定し、exec_test_dotnet.sh で確かめる。
"""

import ctypes
import os
from pathlib import Path
import re
import shutil
import signal
import subprocess
import sys
import tempfile
import time
import unittest

# 埋め込み版 Python (._pth) はスクリプトのディレクトリを sys.path に入れないため、明示的に追加する。
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from test_results_markdown import assert_results

# Windows の subprocess は System32 を PATH より先に探すため、名前だけで起動すると
# WSL の bash.exe を選ぶことがある。PATH 上の bash (Git Bash など) を明示して使う。
# see: https://learn.microsoft.com/en-us/windows/win32/api/processthreadsapi/nf-processthreadsapi-createprocessw
BASH = shutil.which("bash") or "bash"

TESTFW = Path(__file__).resolve().parents[1]
MAKEFW = TESTFW.parent / "makefw"

# 上限時間を超えさせるテストの上限時間 (秒)。上限時間を超えないテストの所要時間に対して余裕を取る。
# Windows の Git Bash はプロセスの起動が遅いため、Linux の所要時間より大きく取る。
LIMIT = 10
# 止められなかった場合にだけ到達する眠りの秒数。
HANG = 3600
# 子プロセスの待ち時間。停止の検出に使う。
PROCESS_TIMEOUT = 600

ANSI = re.compile(r"\x1b\[[0-9;]*m")

SAMPLE_TEST = r'''#include <gtest/gtest.h>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <thread>
#ifdef _WIN32
#include <process.h>
#define TIMEOUT_GETPID _getpid
#else
#include <unistd.h>
#define TIMEOUT_GETPID getpid
#endif
TEST(Timeout, Before) {
    EXPECT_TRUE(true);
}
TEST(Timeout, Sleep) {
    const char *pid_file = std::getenv("TIMEOUT_PID_FILE");
    if (pid_file != nullptr) {
        FILE *fp = std::fopen(pid_file, "w");
        if (fp != nullptr) {
            std::fprintf(fp, "%d\n", static_cast<int>(TIMEOUT_GETPID()));
            std::fclose(fp);
        }
    }
    const char *seconds = std::getenv("TIMEOUT_SLEEP_SEC");
    std::this_thread::sleep_for(std::chrono::seconds(seconds != nullptr ? std::atoi(seconds) : 0));
    EXPECT_TRUE(true);
}
TEST(Timeout, After) {
    EXPECT_TRUE(true);
}
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
'''

# 偽の dotnet。一覧の取得には 3 行 (重複を除くと 2 件) を返し、実行では FAKE_SLEEP_SEC 秒だけ応答しない。
# 実行では、自身と子の sleep の PID を FAKE_PID_FILE へ書き、最後まで動いた場合は FAKE_CALL_LOG へ記録する。
# Windows では Windows の PID を書く。
FAKE_DOTNET = r'''#!/bin/bash
function native_pid() {
    if [ -r "/proc/$1/winpid" ]; then
        cat "/proc/$1/winpid"
    else
        printf '%s\n' "$1"
    fi
}
printf '%s\n' "$*" >> "$FAKE_CALL_LOG"
case "$1" in
    build)
        mkdir -p bin
        : > "bin/${PWD##*/}.dll"
        exit 0
        ;;
    test)
        if [ "$2" = "--list-tests" ]; then
            printf 'The following Tests are available:\n'
            printf '    Fake.Tests.Single\n'
            printf '    Fake.Tests.Param(1)\n'
            printf '    Fake.Tests.Param(2)\n'
            exit 0
        fi
        sleep "${FAKE_SLEEP_SEC:-0}" &
        child=$!
        { native_pid "$$"; native_pid "$child"; } > "$FAKE_PID_FILE"
        wait "$child"
        printf 'finished\n' >> "$FAKE_CALL_LOG"
        exit 0
        ;;
esac
exit 1
'''


def process_alive(pid):
    """PID のプロセスが動いているかを返す。終了して回収を待つプロセス (zombie) は止まったものとする。"""
    if os.name == "nt":
        kernel32 = ctypes.WinDLL("kernel32", use_last_error=True)
        process_query_limited_information = 0x1000
        still_active = 259
        handle = kernel32.OpenProcess(process_query_limited_information, False, pid)
        if not handle:
            return False
        try:
            code = ctypes.c_ulong()
            if not kernel32.GetExitCodeProcess(handle, ctypes.byref(code)):
                return False
            return code.value == still_active
        finally:
            kernel32.CloseHandle(handle)
    try:
        stat = Path(f"/proc/{pid}/stat").read_text(encoding="utf-8", errors="replace")
    except OSError:
        return False
    return stat.rsplit(") ", 1)[-1][:1] != "Z"


def read_pids(path):
    if not path.exists():
        return []
    return [int(line) for line in path.read_text(encoding="utf-8").split()]


def assert_stopped(test, pids):
    """プロセスが残らないことを確かめる。残った場合は、後始末として止めてから失敗にする。"""
    deadline = time.monotonic() + 30
    alive = [pid for pid in pids if process_alive(pid)]
    while alive and time.monotonic() < deadline:
        time.sleep(0.2)
        alive = [pid for pid in alive if process_alive(pid)]
    for pid in alive:
        try:
            os.kill(pid, signal.SIGTERM if os.name == "nt" else signal.SIGKILL)
        except OSError:
            pass
    test.assertEqual(alive, [], "processes remain after the timeout")


def plain(text):
    return ANSI.sub("", text)


class CppTimeoutTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.temp = tempfile.TemporaryDirectory(prefix="testfw timeout ")
        cls.addClassCleanup(cls.temp.cleanup)
        cls.root = Path(cls.temp.name)
        cls.leaf = cls.root / "timeout leaf"
        (cls.leaf / "bin").mkdir(parents=True)
        (cls.root / "tmp").mkdir()
        cls.script = cls.root / "framework/testfw/bin_internal/exec_test_c_cpp.sh"
        shutil.copytree(TESTFW / "bin_internal", cls.script.parent)
        for directory in ("makefiles", "bin_internal"):
            shutil.copytree(MAKEFW / directory, cls.root / "framework/makefw" / directory)
        (cls.root / ".workspaceRoot").touch()
        (cls.leaf / "timeoutTest.cc").write_text(SAMPLE_TEST, encoding="utf-8")
        cls.env = dict(os.environ, TMPDIR=(cls.root / "tmp").as_posix())
        for key in ("TEST_SRCS", "ADD_SRCS", "MAKEFW_TEST_LIBS", "WORKSPACE_DIR", "GTEST_FILTER",
                    "TESTFW_QUICKTEST", "TESTFW_TEST_TIMEOUT_SEC"):
            cls.env.pop(key, None)
        cls.env["MAKEFW_HOME"] = (cls.root / "framework/makefw").as_posix()
        cls.env["TESTFW_HOME"] = (cls.root / "framework/testfw").as_posix()
        if os.name == "nt":
            libs = TESTFW / "gtest/lib/windows_x64/md"
            command = [
                "cl", "/nologo", "/EHsc", "/MD", "/Od", "/std:c++17",
                "/I" + str(TESTFW / "gtest/include"), "timeoutTest.cc",
                "/Febin/timeout leaf.exe", "/link", "/INCREMENTAL:NO",
                "/SUBSYSTEM:CONSOLE", str(libs / "gtest.lib"),
            ]
        else:
            # 古い glibc 向けの配布物は新しい Linux でもリンクできる。
            # ディレクトリ名の辞書順では el10 が el8 より先になるため、世代を数値で比較する。
            libraries = sorted(
                TESTFW.glob("gtest/lib/linux_*/libgtest.a"),
                key=lambda path: int(re.search(r"linux_el(\d+)_", path.parent.name).group(1)),
            )
            if not libraries:
                raise RuntimeError("Linux Google Test library not found")
            command = [
                "g++", "-std=c++17", "-pthread", "-I" + str(TESTFW / "gtest/include"),
                "timeoutTest.cc", str(libraries[0]), "-o", "bin/timeout leaf",
            ]
        result = subprocess.run(
            command, cwd=cls.leaf, env=cls.env, stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT, encoding="utf-8", timeout=480,
        )
        if result.returncode:
            raise RuntimeError(result.stdout)

    def setUp(self):
        self.pid_file = self.root / "test.pid"
        self.pid_file.unlink(missing_ok=True)

    def run_tests(self, timeout_value, sleep_sec, test_filter="Timeout.*", quicktest=False):
        env = dict(self.env, GTEST_FILTER=test_filter, MAKEFW_TEST_FORCE="1",
                   TIMEOUT_PID_FILE=str(self.pid_file), TIMEOUT_SLEEP_SEC=str(sleep_sec))
        if timeout_value is not None:
            env["TESTFW_TEST_TIMEOUT_SEC"] = timeout_value
        if quicktest:
            env["TESTFW_QUICKTEST"] = "1"
        started = time.monotonic()
        result = subprocess.run(
            [BASH, str(self.script)], cwd=self.leaf, env=env,
            stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
            encoding="utf-8", errors="replace", timeout=PROCESS_TIMEOUT,
        )
        self.elapsed = time.monotonic() - started
        return result

    def read(self, relative):
        return (self.leaf / "results" / relative).read_text(encoding="utf-8")

    def test_individual_run_stops_only_the_timed_out_test(self):
        result = self.run_tests(str(LIMIT), HANG)
        assert_stopped(self, read_pids(self.pid_file))
        self.assertEqual(result.returncode, 1, result.stdout)
        self.assertLess(self.elapsed, HANG)
        output = plain(result.stdout)
        message = f"[  FAILED  ] Timed out after {LIMIT} seconds (TESTFW_TEST_TIMEOUT_SEC)."
        self.assertIn(message, output)
        self.assertIn("- 判定: FAILED", self.read("Timeout.Sleep/results.md"))
        self.assertIn(message, self.read("Timeout.Sleep/results.md"))
        # 後続のテストは、そのまま実行される。
        self.assertIn("- 判定: PASSED", self.read("Timeout.Before/results.md"))
        self.assertIn("- 判定: PASSED", self.read("Timeout.After/results.md"))
        summary = self.read("all_tests/summary.md")
        self.assertIn(message, summary)
        self.assertRegex(summary, r"Failed \| 1 \|")
        assert_results(self, self.leaf / "results")

    def test_batch_run_stops_and_records_remaining_tests(self):
        result = self.run_tests(str(LIMIT), HANG, quicktest=True)
        assert_stopped(self, read_pids(self.pid_file))
        self.assertEqual(result.returncode, 1, result.stdout)
        message = (f"[  FAILED  ] Batch run timed out after {LIMIT + 3} seconds "
                   f"(TESTFW_TEST_TIMEOUT_SEC={LIMIT}, 3 tests).")
        self.assertIn(message, plain(result.stdout))
        self.assertIn("- 判定: PASSED", self.read("Timeout.Before/results.md"))
        sleep_log = self.read("Timeout.Sleep/results.md")
        self.assertIn("- 判定: FAILED", sleep_log)
        self.assertIn("Terminated abnormally during the batch run", sleep_log)
        after_log = self.read("Timeout.After/results.md")
        self.assertIn("- 判定: FAILED", after_log)
        self.assertIn("Not executed", after_log)
        summary = self.read("all_tests/summary.md")
        self.assertIn(message, summary)
        self.assertRegex(summary, r"Failed \| 2 \|")
        assert_results(self, self.leaf / "results")

    def test_zero_disables_the_limit(self):
        for quicktest in (False, True):
            with self.subTest(quicktest=quicktest):
                result = self.run_tests("0", 2, test_filter="Timeout.Sleep", quicktest=quicktest)
                self.assertEqual(result.returncode, 0, result.stdout)
                self.assertNotIn("timed out", plain(result.stdout).lower())
                self.assertIn("- 判定: PASSED", self.read("Timeout.Sleep/results.md"))

    def test_unset_and_empty_use_the_default(self):
        for value in (None, ""):
            with self.subTest(value=value):
                result = self.run_tests(value, 0)
                self.assertEqual(result.returncode, 0, result.stdout)
                self.assertNotIn("timed out", plain(result.stdout).lower())

    def test_invalid_values_stop_before_running_tests(self):
        for value in ("abc", "-1", "1.5", " 5"):
            with self.subTest(value=value):
                result = self.run_tests(value, 0, test_filter="Timeout.Sleep")
                self.assertNotEqual(result.returncode, 0, result.stdout)
                self.assertIn("TESTFW_TEST_TIMEOUT_SEC must be a non-negative integer", result.stdout)
                self.assertFalse(self.pid_file.exists(), result.stdout)


class DotnetTimeoutTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.temp = tempfile.TemporaryDirectory(prefix="dotnet timeout ")
        cls.addClassCleanup(cls.temp.cleanup)
        cls.root = Path(cls.temp.name)
        cls.leaf = cls.root / "framework/fixture/test/src/FakeTests"
        cls.leaf.mkdir(parents=True)
        (cls.root / ".workspaceRoot").touch()
        (cls.root / "tmp").mkdir()
        for directory in ("makefiles", "bin_internal"):
            shutil.copytree(MAKEFW / directory, cls.root / "framework/makefw" / directory)
        shutil.copytree(TESTFW / "bin_internal", cls.root / "framework/testfw/bin_internal")
        cls.script = cls.root / "framework/testfw/bin_internal/exec_test_dotnet.sh"
        with open(cls.leaf / "makefile", "w", encoding="utf-8", newline="\n") as handle:
            handle.write((MAKEFW / "makefiles/__template.mk").read_text(encoding="utf-8"))
        (cls.leaf / "FakeTests.csproj").write_text('<Project Sdk="Microsoft.NET.Sdk" />\n', encoding="utf-8")
        cls.fake = cls.root / "fake dotnet.sh"
        with open(cls.fake, "w", encoding="utf-8", newline="\n") as handle:
            handle.write(FAKE_DOTNET)
        cls.fake.chmod(0o755)
        cls.call_log = cls.root / "calls.log"
        cls.env = {
            key: value for key, value in os.environ.items()
            if not key.startswith("MAKEFW_")
            and key not in ("MAKEFLAGS", "MFLAGS", "WORKSPACE_DIR", "MYAPP_DIR", "APP_DIR",
                            "TESTFW_TEST_TIMEOUT_SEC")
        }
        cls.env.update(
            MAKEFW_HOME=(cls.root / "framework/makefw").as_posix(),
            TESTFW_HOME=(cls.root / "framework/testfw").as_posix(),
            TMPDIR=(cls.root / "tmp").as_posix(), DOTNET=cls.fake.as_posix(),
            FAKE_CALL_LOG=cls.call_log.as_posix(), CONFIG="Debug",
        )

    def setUp(self):
        self.pid_file = self.root / "dotnet.pid"
        self.pid_file.unlink(missing_ok=True)
        self.call_log.unlink(missing_ok=True)

    def run_script(self, timeout_value, sleep_sec):
        env = dict(self.env, FAKE_PID_FILE=self.pid_file.as_posix(), FAKE_SLEEP_SEC=str(sleep_sec),
                   TESTFW_TEST_TIMEOUT_SEC=timeout_value)
        return subprocess.run(
            [BASH, str(self.script)], cwd=self.leaf, env=env,
            stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
            encoding="utf-8", errors="replace", timeout=PROCESS_TIMEOUT,
        )

    def test_dotnet_test_is_stopped(self):
        result = self.run_script(str(LIMIT), HANG)
        pids = read_pids(self.pid_file)
        self.assertEqual(len(pids), 2, result.stdout)
        assert_stopped(self, pids)
        self.assertNotEqual(result.returncode, 0, result.stdout)
        # 件数は、パラメーター付きテストの重複を除く前の 3 行である。
        message = (f"Error: dotnet test timed out after {LIMIT + 3} seconds "
                   f"(TESTFW_TEST_TIMEOUT_SEC={LIMIT}, 3 tests).")
        self.assertIn(message, result.stdout)
        summary = (self.leaf / "results/all_tests/summary.md").read_text(encoding="utf-8")
        self.assertIn(message, summary)
        self.assertIn("Error: dotnet test failed with exit code", summary)

    def test_zero_disables_the_limit(self):
        # 上限時間を 1 秒にすると止まる長さ (1 + 3 秒より長い) の実行が、0 では最後まで動く。
        stopped = self.run_script("1", 8)
        assert_stopped(self, read_pids(self.pid_file))
        self.assertIn("timed out after 4 seconds", stopped.stdout)
        result = self.run_script("0", 8)
        self.assertNotIn("timed out", result.stdout)
        # 偽の dotnet は最後まで動き、TRX を書かないため、TRX がないことで失敗する。
        self.assertRegex(self.call_log.read_text(encoding="utf-8"), r"(?m)^finished$")
        self.assertIn("TRX file not found", result.stdout)

    def test_invalid_value_stops_before_running_tests(self):
        result = self.run_script("abc", 0)
        self.assertNotEqual(result.returncode, 0, result.stdout)
        self.assertIn("TESTFW_TEST_TIMEOUT_SEC must be a non-negative integer", result.stdout)
        self.assertFalse(self.call_log.exists(), result.stdout)

    def test_makepart_export_reaches_the_script(self):
        makepart = self.leaf / "makepart.mk"
        try:
            makepart.write_text("export TESTFW_TEST_TIMEOUT_SEC := not-a-number\n", encoding="utf-8")
            env = dict(self.env, FAKE_PID_FILE=self.pid_file.as_posix())
            result = subprocess.run(
                ["make", "--no-print-directory", "test", "JOBS=1"],
                cwd=self.leaf, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                encoding="utf-8", errors="replace", timeout=PROCESS_TIMEOUT,
            )
        finally:
            makepart.unlink()
        self.assertNotEqual(result.returncode, 0, result.stdout)
        self.assertIn("must be a non-negative integer (seconds): 'not-a-number'", result.stdout)
        calls = self.call_log.read_text(encoding="utf-8") if self.call_log.exists() else ""
        self.assertNotRegex(calls, r"(?m)^test", result.stdout)


if __name__ == "__main__":
    unittest.main()
