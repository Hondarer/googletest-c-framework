"""空白を含む配置先で実際の Google Test バイナリとカバレッジ処理を検証する。"""

import os
from pathlib import Path
import re
import shutil
import subprocess
import tempfile
import unittest
import sys

# 埋め込み版 Python (._pth) はスクリプトのディレクトリを sys.path に入れないため、明示的に追加する。
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from test_results_markdown import assert_results

# Windows の subprocess は System32 を PATH より先に探すため、名前だけで起動すると
# WSL の bash.exe を選ぶことがある。PATH 上の bash (Git Bash など) を明示して使う。
# see: https://learn.microsoft.com/en-us/windows/win32/api/processthreadsapi/nf-processthreadsapi-createprocessw
BASH = shutil.which("bash") or "bash"


TESTFW = Path(__file__).resolve().parents[1]
MAKEFW = TESTFW.parent / "makefw"


class PathSpacesTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.temp = tempfile.TemporaryDirectory(prefix="testfw space ")
        cls.addClassCleanup(cls.temp.cleanup)
        cls.root = Path(cls.temp.name)
        cls.leaf = cls.root / "test leaf"
        cls.leaf.mkdir()
        (cls.leaf / "bin").mkdir()
        (cls.root / "tmp space").mkdir()
        cls.script = cls.root / "framework/testfw/bin_internal/exec_test_c_cpp.sh"
        shutil.copytree(TESTFW / "bin_internal", cls.script.parent)
        for directory in ("makefiles", "bin_internal"):
            shutil.copytree(MAKEFW / directory, cls.root / "framework/makefw" / directory)
        (cls.root / ".workspaceRoot").touch()
        source = 'int sample(int value) { return value + 1; }\n'
        (cls.root / "source").mkdir()
        (cls.root / "source/sample.c").write_text(source, encoding="utf-8")
        (cls.leaf / "sample.c").write_text(source, encoding="utf-8")
        (cls.leaf / "subprocedure helper.h").write_text('''#include <gtest/gtest.h>
class EvidenceFixture : public ::testing::Test {
    // [サブ手順 名前=EvidenceFixture.SetUp]
    void SetUp() override {
        EXPECT_TRUE(true); // [確認_正常系] - 初期値が true であること。
    }
    // [サブ手順終了]
    // [サブ手順 名前=EvidenceFixture.TearDown]
    void TearDown() override {
        EXPECT_TRUE(true); // [確認_正常系] - 後処理が完了すること。
    }
    // [サブ手順終了]
protected:
    // [サブ手順 名前=EvidenceFixture.Check]
    void Check() {
        EXPECT_TRUE(true); // [確認_正常系] - 結果が true であること。
    }
    // [サブ手順終了]
};
class EvidenceParams : public EvidenceFixture, public ::testing::WithParamInterface<int> {};
''', encoding="utf-8")
        (cls.leaf / "sampleTest.cc").write_text('''#include <gtest/gtest.h>
#include "subprocedure helper.h"
extern "C" int sample(int value);
TEST(PathSpaces, Pass) {
    // Arrange
    int value = 1;
    // Act
    int actual = sample(value);
    // Assert
    EXPECT_EQ(actual, 2);
}
TEST(PathSpaces, Fail) {
    EXPECT_EQ(sample(1), 3);
}
class Repeats : public ::testing::TestWithParam<int> {};
TEST_P(Repeats, Uniform) {
    // Arrange
    int value = GetParam();
    ASSERT_GT(value, 0); // [状態確認] - 正の値であること。
    // Assert
    for (int i = 0; i < 3; ++i) {
        EXPECT_GT(value, 0); // [確認_正常系 回数=PARAM*3] - 正の値であること。
    }
}
TEST_P(Repeats, Branch) {
    // Arrange
    int value = GetParam();
    // Assert
    if (value < 3) {
        EXPECT_LT(value, 3); // [確認_正常系 回数=1+1] - 3 未満であること。
    } else {
        EXPECT_EQ(value, 3); // [確認_異常系] - 3 であること。
    }
}
INSTANTIATE_TEST_SUITE_P(A, Repeats, ::testing::Values(1, 2));
INSTANTIATE_TEST_SUITE_P(B, Repeats, ::testing::Values(3));
struct RawParam {
    int value;
};
class RawParams : public ::testing::TestWithParam<RawParam> {};
TEST_P(RawParams, Bytes) {
    EXPECT_GT(GetParam().value, 0); // [確認_正常系 回数=PARAM] - 正の値であること。
}
INSTANTIATE_TEST_SUITE_P(, RawParams, ::testing::Values(RawParam{1}));
TEST(InvalidComment, Case) {
    EXPECT_TRUE(true); // [確認_正常系 回数=1+] - true であること。
}

// [サブ手順参照 名前=EvidenceFixture.SetUp]
TEST_F(EvidenceFixture, ReportsSubprocedures) {
    for (int i = 0; i < 2; ++i) {
        Check(); // [サブ手順参照 名前=EvidenceFixture.Check 回数=2]
    }
}
// [サブ手順参照 名前=EvidenceFixture.TearDown]

// [サブ手順参照 名前=EvidenceFixture.SetUp 回数=PARAM]
TEST_P(EvidenceParams, ReportsSubprocedures) {
    for (int i = 0; i < 2; ++i) {
        Check(); // [サブ手順参照 名前=EvidenceFixture.Check 回数=PARAM*2]
    }
}
// [サブ手順参照 名前=EvidenceFixture.TearDown 回数=PARAM]

INSTANTIATE_TEST_SUITE_P(Records, EvidenceParams, ::testing::Values(1, 2));
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
''', encoding="utf-8")
        cls.env = dict(os.environ, TMPDIR=(cls.root / "tmp space").as_posix())
        for key in ("TEST_SRCS", "ADD_SRCS", "MAKEFW_TEST_LIBS", "WORKSPACE_DIR"):
            cls.env.pop(key, None)
        cls.env["MAKEFW_HOME"] = (cls.root / "framework/makefw").as_posix()
        cls.env["TESTFW_HOME"] = (cls.root / "framework/testfw").as_posix()
        if os.name == "nt":
            libs = TESTFW / "gtest/lib/windows_x64/md"
            command = [
                "cl", "/nologo", "/EHsc", "/MD", "/Od", "/Zi", "/std:c++17",
                "/I" + str(TESTFW / "gtest/include"), "sampleTest.cc", "sample.c",
                "/Febin/test leaf.exe", "/link", "/DEBUG", "/INCREMENTAL:NO",
                "/SUBSYSTEM:CONSOLE", str(libs / "gtest.lib"),
            ]
        else:
            (cls.leaf / "obj").mkdir()
            subprocess.run(
                ["gcc", "--coverage", "-c", "sample.c", "-o", "obj/sample.o"],
                cwd=cls.leaf, check=True,
            )
            # 古い glibc 向けの配布物は新しい Linux でもリンクできる。
            # ディレクトリ名の辞書順では el10 が el8 より先になるため、世代を数値で比較する。
            libraries = sorted(
                TESTFW.glob("gtest/lib/linux_*/libgtest.a"),
                key=lambda path: int(re.search(r"linux_el(\d+)_", path.parent.name).group(1)),
            )
            if not libraries:
                raise RuntimeError("Linux Google Test library not found")
            command = [
                "g++", "--coverage", "-std=c++17", "-pthread",
                "-I" + str(TESTFW / "gtest/include"), "-I" + str(TESTFW / "gtest"),
                "sampleTest.cc", "obj/sample.o", str(libraries[0]), "-o", "bin/test leaf",
            ]
        result = subprocess.run(
            command, cwd=cls.leaf, env=cls.env, stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT, encoding="utf-8", timeout=480,
        )
        if result.returncode:
            raise RuntimeError(result.stdout)

    def run_tests(self, test_filter, coverage=False, source_path=None, quicktest=False):
        env = dict(
            self.env, GTEST_FILTER=test_filter, MAKEFW_TEST_FORCE="1",
            TEST_SRCS="../source/sample.c" if coverage else "", ADD_SRCS="",
        )
        if quicktest:
            env["TESTFW_QUICKTEST"] = "1"
        else:
            env.pop("TESTFW_QUICKTEST", None)
        if source_path is not None:
            env["TEST_SRCS"] = source_path
        # Shift_JIS のテストは、テスト対象のプログラムが Shift_JIS の文字をそのまま出力する。
        # 出力は失敗時の表示にだけ使うため、デコードの失敗は置き換えて表示する。
        result = subprocess.run(
            [BASH, str(self.script)], cwd=self.leaf, env=env,
            stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
            encoding="utf-8", errors="replace", timeout=480,
        )
        if (self.leaf / "results/all_tests/summary.md").exists():
            assert_results(self, self.leaf / "results")
        return result

    def test_success_without_coverage(self):
        result = self.run_tests("PathSpaces.Pass")
        self.assertEqual(result.returncode, 0, result.stdout)
        log = (self.leaf / "results/PathSpaces.Pass/results.md").read_text(encoding="utf-8")
        self.assertRegex(log, r"- 判定: PASSED\n- 実施日時: \d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2} \S+")
        self.assertNotIn("テスト バイナリ:", log)
        self.assertIn("Test start on ", result.stdout)
        self.assertNotIn("実施日時:", result.stdout)
        self.assertIn("TEST(PathSpaces, Pass)", log)
        self.assertIn("// Arrange", log)
        self.assertIn("[       OK ] PathSpaces.Pass", log)
        self.assertNotIn("No such file or directory", result.stdout)
        self.assertNotIn("cannot open", result.stdout)
        self.assertRegex(re.sub(r"\x1b\[[0-9;]*m", "", result.stdout), r"\[  PASSED  \] 1 test\.\n```\n")
        self.assertNotRegex(re.sub(r"\x1b\[[0-9;]*m", "", result.stdout), r"\[  PASSED  \] 1 test\.\n\n```")

    @unittest.skipUnless(os.name == "nt", "[Windows] Linux 成果物との共存を検証する")
    def test_windows_ignores_extensionless_linux_binary(self):
        linux_binary = self.leaf / "bin/test leaf"
        linux_binary.write_bytes(b"\x7fELF\x02\x01\x01\x00")
        try:
            result = self.run_tests("PathSpaces.Pass")
            self.assertEqual(result.returncode, 0, result.stdout)
            self.assertIn("test leaf.exe", result.stdout)
        finally:
            linux_binary.unlink()

    def test_failure_is_reported(self):
        result = self.run_tests("PathSpaces.Fail")
        self.assertEqual(result.returncode, 1, result.stdout)
        log = (self.leaf / "results/PathSpaces.Fail/results.md").read_text(encoding="utf-8")
        self.assertIn("[  FAILED  ] PathSpaces.Fail", log)
        self.assertFalse((self.leaf / "test.stamp").exists())

    def test_parameter_records_have_one_definition_summary(self):
        result = self.run_tests("*/Repeats.*/*")
        self.assertEqual(result.returncode, 0, result.stdout)
        log = (self.leaf / "results/Repeats.Uniform/results.md").read_text(encoding="utf-8")
        self.assertEqual(log.count("### 確認"), 1)
        self.assertIn("### 確認 (正常系:9)", log)
        self.assertIn("PARAM=3", log)
        for name, value in (("Repeats.Uniform/A/0", 1), ("Repeats.Uniform/A/1", 2), ("Repeats.Uniform/B/0", 3)):
            record = (self.leaf / "results" / name / "results.md").read_text(encoding="utf-8")
            self.assertRegex(record, r"- 判定: PASSED\n- 実施日時: \d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2} \S+")
            self.assertNotIn("テスト バイナリ:", record)
            stamp = next(line for line in record.splitlines() if line.startswith("- 実施日時:"))
            parameter = f"- パラメーター: `{value}`"
            self.assertIn(stamp + "\n" + parameter + "\n", record)
            self.assertIn("- 判定: PASSED\n" + stamp + "\n" + parameter + "\n- 詳細:", log)
            self.assertNotIn("### 確認", record)
        summary = (self.leaf / "results/all_tests/summary.md").read_text(encoding="utf-8")
        self.assertIn("| テスト ID | 結果 | パラメーター |", summary)
        self.assertNotIn("GetParam", summary)
        branch = (self.leaf / "results/Repeats.Branch/results.md").read_text(encoding="utf-8")
        self.assertIn("### 確認 (正常系:2, 異常系:1)", branch)

    def test_parameter_printed_as_bytes_is_warned(self):
        result = self.run_tests("RawParams.Bytes/*")
        self.assertEqual(result.returncode, 0, result.stdout)
        record = (self.leaf / "results/RawParams.Bytes/0/results.md").read_text(encoding="utf-8")
        self.assertIn("- 判定: WARNING", record)
        self.assertRegex(record, r"- パラメーター: `\d+-byte object <")
        self.assertIn("[ WARNING ] パラメーターがバイト列で印字されています。", record)
        log = (self.leaf / "results/RawParams.Bytes/results.md").read_text(encoding="utf-8")
        self.assertIn("- 総合判定: WARNING", log)
        self.assertIn("INSTANTIATE_TEST_SUITE_P(, RawParams, ::testing::Values(RawParam{1}));", log)
        summary = (self.leaf / "results/all_tests/summary.md").read_text(encoding="utf-8")
        self.assertRegex(summary, r"Warning\(s\) \| 1 \|")
        self.assertIn("パラメーターがバイト列で印字されています。", summary.split("## 警告とエラー", 1)[1])

    def test_fixture_and_header_subprocedures_are_included(self):
        result = self.run_tests("EvidenceFixture.ReportsSubprocedures")
        self.assertEqual(result.returncode, 0, result.stdout)
        log = (self.leaf / "results/EvidenceFixture.ReportsSubprocedures/results.md").read_text(encoding="utf-8")
        self.assertIn("確認 (正常系:4)", log)
        self.assertEqual(log.count("// サブ手順: EvidenceFixture.Check\n"), 1)
        self.assertIn("subprocedure helper.h:", log)
        self.assertIn("\nvoid Check()", log)

    def test_parameter_subprocedures_are_aggregated_once(self):
        result = self.run_tests("Records/EvidenceParams.ReportsSubprocedures/*")
        self.assertEqual(result.returncode, 0, result.stdout)
        log = (self.leaf / "results/EvidenceParams.ReportsSubprocedures/results.md").read_text(encoding="utf-8")
        self.assertIn("確認 (正常系:8)", log)
        self.assertEqual(log.count("### 確認"), 1)
        self.assertEqual(log.count("// サブ手順: EvidenceFixture.Check\n"), 1)
        for n in (0, 1):
            record = (self.leaf / f"results/EvidenceParams.ReportsSubprocedures/Records/{n}/results.md").read_text(encoding="utf-8")
            self.assertNotIn("### 確認", record)

    def test_partial_parameter_filter_leaves_counts_unevaluated(self):
        result = self.run_tests("A/Repeats.Uniform/0")
        self.assertEqual(result.returncode, 0, result.stdout)
        log = (self.leaf / "results/Repeats.Uniform/results.md").read_text(encoding="utf-8")
        self.assertIn("### 確認 (未評価)", log)
        self.assertNotIn("正常系:9", log)
        self.assertIn("[       OK ] A/Repeats.Uniform/0", log)
        self.assertNotIn("[       OK ] B/Repeats.Uniform/0", log)

    def test_shiftjis_source_and_evidence(self):
        settings = self.root / ".vscode/settings.json"
        settings.parent.mkdir(exist_ok=True)
        source = self.leaf / "sampleTest.cc"
        original = source.read_bytes()
        header = self.leaf / "subprocedure helper.h"
        original_header = header.read_bytes()
        try:
            settings.write_text('{"files.encoding": "shiftjis"}', encoding="utf-8")
            source.write_bytes(original.decode("utf-8").encode("cp932"))
            header.write_bytes(original_header.decode("utf-8").encode("cp932"))
            result = self.run_tests("*/Repeats.Uniform/*")
            self.assertEqual(result.returncode, 0, result.stdout)
            log = (self.leaf / "results/Repeats.Uniform/results.md").read_text(encoding="utf-8")
            self.assertIn("### 確認 (正常系:9)", log)
            self.assertIn("正の値であること。", log)
        finally:
            source.write_bytes(original)
            header.write_bytes(original_header)
            settings.unlink()

    @unittest.skipIf(os.name == "nt", "[Linux] gcovr の診断は Linux 経路で記録する")
    def test_shiftjis_journal_preserves_runtime_and_utf8_evidence_errors(self):
        settings = self.root / ".vscode/settings.json"
        settings.parent.mkdir(exist_ok=True)
        paths = [self.leaf / "sampleTest.cc", self.leaf / "subprocedure helper.h"]
        originals = [p.read_bytes() for p in paths]
        tools = self.root / "diagnostic tools"
        tools.mkdir(exist_ok=True)
        gcovr = tools / "gcovr"
        gcovr.write_bytes("#!/bin/bash\nprintf 'Error: 日本語のカバレッジエラー\\n' >&2\nexit 1\n".encode("cp932"))
        gcovr.chmod(0o755)
        original_path = self.env["PATH"]
        try:
            settings.write_text('{"files.encoding": "shiftjis"}', encoding="utf-8")
            for path, original in zip(paths, originals):
                path.write_bytes(original.decode("utf-8").encode("cp932"))
            self.env["PATH"] = str(tools) + os.pathsep + original_path
            result = self.run_tests("PathSpaces.Pass:InvalidComment.Case", coverage=True)
            self.assertEqual(result.returncode, 1, result.stdout)
            summary = (self.leaf / "results/all_tests/summary.md").read_text(encoding="utf-8")
            self.assertIn("日本語のカバレッジエラー", summary)
            self.assertIn("InvalidComment.Case:抽出コード:", summary)
            self.assertNotIn("\ufffd", summary)
        finally:
            self.env["PATH"] = original_path
            for path, original in zip(paths, originals):
                path.write_bytes(original)
            settings.unlink(missing_ok=True)
            gcovr.unlink()

    def test_summary_changes_invalidate_stamp(self):
        source = self.leaf / "sampleTest.cc"
        original = source.read_text(encoding="utf-8")
        summary_script = self.script.parent / "test_summary.py"
        original_script = summary_script.read_text(encoding="utf-8")
        env = dict(self.env, TEST_SRCS="", ADD_SRCS="")
        env.pop("GTEST_FILTER", None)
        env.pop("MAKEFW_TEST_FORCE", None)
        env.pop("TESTFW_QUICKTEST", None)
        # テスト本体の失敗は別テストで検証し、ここでは成功する定義だけを展開する。
        wrapper = self.leaf / "bin/only pass.sh"
        binary = "test leaf.exe" if os.name == "nt" else "test leaf"
        wrapper.write_text('#!/bin/bash\nexec "./bin/' + binary + '" --gtest_filter=PathSpaces.Pass "$@"\n', encoding="utf-8")
        wrapper.chmod(0o755)
        # 実行スクリプトが使うバイナリ名はカレント ディレクトリで決まるため、
        # テスト用にコピーしたスクリプトだけでラッパーを指定する。
        script_text = self.script.read_text(encoding="utf-8")
        try:
            binary_selection = 'TEST_BINARY=bin/${PWD##*/}\nif [ "$IS_WINDOWS" -eq 1 ]; then\n    TEST_BINARY+=.exe\nfi'
            self.script.write_text(script_text.replace(binary_selection, "TEST_BINARY='bin/only pass.sh'"), encoding="utf-8")
            source.write_text(original.replace("回数=1+]", "回数=1]"), encoding="utf-8")
            def run():
                return subprocess.run([BASH, str(self.script)], cwd=self.leaf, env=env,
                                      stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                                      encoding="utf-8", timeout=480)
            first = run()
            self.assertEqual(first.returncode, 0, first.stdout)
            second = run()
            self.assertIn("Skipping test", second.stdout)
            quick_env = dict(env, TESTFW_QUICKTEST="1")
            quick_first = subprocess.run([BASH, str(self.script)], cwd=self.leaf, env=quick_env,
                                         stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                                         encoding="utf-8", timeout=480)
            # スタンプは通常実行と一括実行で共通であり、どちらの成功後も他方を省略する。
            self.assertEqual(quick_first.returncode, 0, quick_first.stdout)
            self.assertIn("Skipping test", quick_first.stdout)
            (self.leaf / "test.stamp").unlink()
            quick_second = subprocess.run([BASH, str(self.script)], cwd=self.leaf, env=quick_env,
                                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                                          encoding="utf-8", timeout=480)
            self.assertEqual(quick_second.returncode, 0, quick_second.stdout)
            self.assertNotIn("Skipping test", quick_second.stdout)
            after_quick = run()
            self.assertEqual(after_quick.returncode, 0, after_quick.stdout)
            self.assertIn("Skipping test", after_quick.stdout)
            summary_script.write_text(original_script + "\n", encoding="utf-8")
            third = run()
            self.assertEqual(third.returncode, 0, third.stdout)
            self.assertNotIn("Skipping test", third.stdout)
            header = self.leaf / "subprocedure helper.h"
            original_header = header.read_text(encoding="utf-8")
            try:
                header.write_text(original_header + "\n", encoding="utf-8")
                fourth = run()
                self.assertEqual(fourth.returncode, 0, fourth.stdout)
                self.assertNotIn("Skipping test", fourth.stdout)
            finally:
                header.write_text(original_header, encoding="utf-8")
            # makefw のテンプレートとスクリプトの変更でも、テストを省略しない。
            for relative in ("makefiles/_flags.mk", "bin_internal/normalize_paths.sh"):
                with self.subTest(makefw=relative):
                    run()
                    self.assertIn("Skipping test", run().stdout)
                    makefw_input = self.root / "framework/makefw" / relative
                    original_input = makefw_input.read_bytes()
                    try:
                        makefw_input.write_bytes(original_input + b"\n")
                        changed = run()
                        self.assertEqual(changed.returncode, 0, changed.stdout)
                        self.assertNotIn("Skipping test", changed.stdout)
                    finally:
                        makefw_input.write_bytes(original_input)
        finally:
            self.script.write_text(script_text, encoding="utf-8")
            summary_script.write_text(original_script, encoding="utf-8")
            source.write_text(original, encoding="utf-8")

    def test_invalid_comment_fails_runner(self):
        result = self.run_tests("InvalidComment.Case")
        self.assertEqual(result.returncode, 1, result.stdout)
        log = (self.leaf / "results/InvalidComment.Case/results.md").read_text(encoding="utf-8")
        self.assertRegex(log, r"- 判定: FAILED\n- 実施日時: \d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2} \S+")
        self.assertIn("InvalidComment.Case:抽出コード:", log)
        self.assertNotIn("[       OK ] InvalidComment.Case", log)
        self.assertFalse((self.leaf / "test.stamp").exists())

    def test_missing_binary_writes_summary_before_test(self):
        binary = self.leaf / "bin" / (self.leaf.name + (".exe" if os.name == "nt" else ""))
        backup = binary.with_suffix(".backup")
        binary.rename(backup)
        try:
            result = self.run_tests("PathSpaces.Pass")
            self.assertEqual(result.returncode, 1, result.stdout)
            summary = (self.leaf / "results/all_tests/summary.md").read_text(encoding="utf-8")
            self.assertIn("Error: Test binary not found", summary)
            self.assertIn("> [!CAUTION]", summary)
        finally:
            backup.rename(binary)

    def test_coverage_is_saved(self):
        result = self.run_tests("PathSpaces.Pass", coverage=True)
        self.assertEqual(result.returncode, 0, result.stdout)
        output = self.leaf / "results/all_tests/coverage.xml"
        self.assertTrue(output.exists(), result.stdout)
        self.assertIn("sample.c", output.read_text(encoding="utf-8"))
        self.assertTrue((self.leaf / "results/PathSpaces.Pass/sample.c.gcov.md").exists(), result.stdout)
        self.assertNotIn("No such file or directory", result.stdout)
        self.assertNotIn("cannot open", result.stdout)
        self.assertRegex(re.sub(r"\x1b\[[0-9;]*m", "", result.stdout), r"\[  PASSED  \] 1 test\.\n```\n")
        self.assertNotRegex(re.sub(r"\x1b\[[0-9;]*m", "", result.stdout), r"\[  PASSED  \] 1 test\.\n\n```")

    def test_absolute_source_with_spaces(self):
        result = self.run_tests(
            "PathSpaces.Pass", source_path=(self.root / "source/sample.c").as_posix()
        )
        self.assertEqual(result.returncode, 0, result.stdout)
        self.assertTrue((self.leaf / "results/all_tests/coverage.xml").exists(), result.stdout)
        self.assertIn("source/sample.c", result.stdout)
        self.assertNotIn("Failed to calculate MD5", result.stdout)

    def test_quicktest_batch(self):
        result = self.run_tests(
            "PathSpaces.Pass:*/Repeats.*/*:RawParams.Bytes/*:EvidenceFixture.ReportsSubprocedures:Records/EvidenceParams.ReportsSubprocedures/*",
            coverage=True, quicktest=True,
        )
        self.assertEqual(result.returncode, 0, result.stdout)
        self.assertTrue((self.leaf / "results/all_tests/coverage.xml").exists(), result.stdout)
        self.assertTrue((self.leaf / "results/all_tests/sample.c.gcov.md").exists(), result.stdout)
        self.assertFalse((self.leaf / "results/PathSpaces.Pass/sample.c.gcov.md").exists(), result.stdout)
        pass_log = (self.leaf / "results/PathSpaces.Pass/results.md").read_text(encoding="utf-8")
        self.assertIn("- 判定: PASSED", pass_log)
        self.assertIn("[       OK ] PathSpaces.Pass", pass_log)
        # 一括実行の結果は、個別の結果、テスト定義の実行レコード、サマリーで識別できる。
        self.assertRegex(pass_log, r"- 実施日時: [^\n]+\n- 実行方式: 一括実行 \(quicktest\)\n")
        self.assertIn("- 実行方式: 一括実行 (quicktest)",
                      (self.leaf / "results/all_tests/summary.md").read_text(encoding="utf-8"))
        uniform_log = (self.leaf / "results/Repeats.Uniform/results.md").read_text(encoding="utf-8")
        self.assertIn("### 確認 (正常系:9)", uniform_log)
        raw_log = (self.leaf / "results/RawParams.Bytes/0/results.md").read_text(encoding="utf-8")
        self.assertIn("- 判定: WARNING", raw_log)
        self.assertIn("[ WARNING ] パラメーターがバイト列で印字されています。", raw_log)

        failed = self.run_tests("PathSpaces.Pass:PathSpaces.Fail", quicktest=True)
        self.assertEqual(failed.returncode, 1, failed.stdout)
        fail_log = (self.leaf / "results/PathSpaces.Fail/results.md").read_text(encoding="utf-8")
        self.assertIn("- 判定: FAILED", fail_log)
        self.assertIn("[  FAILED  ] PathSpaces.Fail", fail_log)
        # 失敗しても個別実行へはやり直さず、合格したテストは一括実行の結果を残す。
        kept_log = (self.leaf / "results/PathSpaces.Pass/results.md").read_text(encoding="utf-8")
        self.assertIn("- 判定: PASSED", kept_log)

        invalid = self.run_tests("InvalidComment.Case", quicktest=True)
        self.assertEqual(invalid.returncode, 1, invalid.stdout)
        invalid_log = (self.leaf / "results/InvalidComment.Case/results.md").read_text(encoding="utf-8")
        self.assertIn("InvalidComment.Case:抽出コード:", invalid_log)
        self.assertNotIn("[       OK ] InvalidComment.Case", invalid_log)


class SubdirectorySourcesTest(unittest.TestCase):
    """起点とサブディレクトリの TEST_SRCS を、全体のカバレッジの対象として集めることを検証する。

    テスト対象のソースは、TEST_SRCS を指定した makefile のディレクトリでコンパイルする
    (makefw のサブフォルダー コンパイル構成と同じ配置)。
    """

    @classmethod
    def setUpClass(cls):
        cls.temp = tempfile.TemporaryDirectory(prefix="testfw subdir ")
        cls.addClassCleanup(cls.temp.cleanup)
        cls.root = Path(cls.temp.name)
        cls.leaf = cls.root / "test leaf"
        cls.child = cls.leaf / "child dir"
        cls.child.mkdir(parents=True)
        (cls.leaf / "bin").mkdir()
        (cls.root / "tmp space").mkdir()
        cls.script = cls.root / "framework/testfw/bin_internal/exec_test_c_cpp.sh"
        shutil.copytree(TESTFW / "bin_internal", cls.script.parent)
        for directory in ("makefiles", "bin_internal"):
            shutil.copytree(MAKEFW / directory, cls.root / "framework/makefw" / directory)
        (cls.root / ".workspaceRoot").touch()
        sources = {
            "sample.c": "int sample(int value) { return value + 1; }\n",
            "other.c": "int other(int value) { return value + 2; }\n",
        }
        (cls.root / "source").mkdir()
        for name, text in sources.items():
            (cls.root / "source" / name).write_text(text, encoding="utf-8")
        # 取り込み先 (TEST_SRCS を指定した makefile のディレクトリ) に置いたソースをコンパイルする。
        (cls.leaf / "sample.c").write_text(sources["sample.c"], encoding="utf-8")
        (cls.child / "other.c").write_text(sources["other.c"], encoding="utf-8")
        with open(cls.child / "makefile", "w", encoding="utf-8", newline="\n") as handle:
            handle.write((cls.root / "framework/makefw/makefiles/__template.mk").read_text(encoding="utf-8"))
        (cls.child / "makelocal.mk").write_text(
            "TEST_SRCS := $(WORKSPACE_DIR)/source/other.c\n", encoding="utf-8"
        )
        (cls.leaf / "subdirTest.cc").write_text('''#include <gtest/gtest.h>
extern "C" int sample(int value);
extern "C" int other(int value);
TEST(Subdir, Pass) {
    // Arrange
    int value = 1;
    // Act
    int root_actual = sample(value);
    int child_actual = other(value);
    // Assert
    EXPECT_EQ(root_actual, 2); // [確認_正常系] - 起点のソースの結果が 2 であること。
    EXPECT_EQ(child_actual, 3); // [確認_正常系] - サブディレクトリのソースの結果が 3 であること。
}
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
''', encoding="utf-8")
        cls.env = dict(os.environ, TMPDIR=(cls.root / "tmp space").as_posix())
        for key in ("TEST_SRCS", "ADD_SRCS", "MAKEFW_TEST_LIBS", "WORKSPACE_DIR"):
            cls.env.pop(key, None)
        cls.env["MAKEFW_HOME"] = (cls.root / "framework/makefw").as_posix()
        cls.env["TESTFW_HOME"] = (cls.root / "framework/testfw").as_posix()
        if os.name == "nt":
            # /Z7 でデバッグ情報をオブジェクトへ埋め込み、コンパイルしたディレクトリのパスを PDB へ残す。
            commands = [(cls.child, ["cl", "/nologo", "/c", "/MD", "/Od", "/Z7", "other.c"])]
            libs = TESTFW / "gtest/lib/windows_x64/md"
            link = [
                "cl", "/nologo", "/EHsc", "/MD", "/Od", "/Zi", "/std:c++17",
                "/I" + str(TESTFW / "gtest/include"), "subdirTest.cc", "sample.c",
                str(cls.child / "other.obj"), "/Febin/test leaf.exe", "/link", "/DEBUG",
                "/INCREMENTAL:NO", "/SUBSYSTEM:CONSOLE", str(libs / "gtest.lib"),
            ]
        else:
            commands = [
                (cls.leaf, ["gcc", "--coverage", "-c", "sample.c", "-o", "obj/sample.o"]),
                (cls.child, ["gcc", "--coverage", "-c", "other.c", "-o", "obj/other.o"]),
            ]
            (cls.leaf / "obj").mkdir()
            (cls.child / "obj").mkdir()
            libraries = sorted(
                TESTFW.glob("gtest/lib/linux_*/libgtest.a"),
                key=lambda path: int(re.search(r"linux_el(\d+)_", path.parent.name).group(1)),
            )
            if not libraries:
                raise RuntimeError("Linux Google Test library not found")
            link = [
                "g++", "--coverage", "-std=c++17", "-pthread",
                "-I" + str(TESTFW / "gtest/include"), "-I" + str(TESTFW / "gtest"),
                "subdirTest.cc", "obj/sample.o", str(cls.child / "obj/other.o"), str(libraries[0]),
                "-o", "bin/test leaf",
            ]
        for directory, command in [*commands, (cls.leaf, link)]:
            result = subprocess.run(
                command, cwd=directory, env=cls.env, stdout=subprocess.PIPE,
                stderr=subprocess.STDOUT, encoding="utf-8", timeout=480,
            )
            if result.returncode:
                raise RuntimeError(result.stdout)

    def run_tests(self, root_sources):
        env = dict(self.env, GTEST_FILTER="Subdir.Pass", MAKEFW_TEST_FORCE="1",
                   TEST_SRCS=root_sources, ADD_SRCS="")
        result = subprocess.run(
            [BASH, str(self.script)], cwd=self.leaf, env=env,
            stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
            encoding="utf-8", timeout=480,
        )
        if (self.leaf / "results/all_tests/summary.md").exists():
            assert_results(self, self.leaf / "results")
        return result

    def assert_covered(self, result, names):
        all_tests = self.leaf / "results/all_tests"
        coverage = (all_tests / "coverage.xml").read_text(encoding="utf-8")
        for name in names:
            self.assertIn(name, coverage, result.stdout)
            self.assertTrue((all_tests / (name + ".gcov.md")).exists(), result.stdout)

    def md5_sources(self, result):
        """MD5 の表に並んだソースの名前を、表の順に返す。"""
        output = re.sub(r"\x1b\[[0-9;]*m", "", result.stdout)
        table = output.split("MD5 checksums of files in TEST_SRCS:", 1)[1].split("----", 1)[0]
        return re.findall(r"source/(\w+\.c)", table)

    def test_root_and_child_sources_are_merged(self):
        result = self.run_tests("../source/sample.c")
        self.assertEqual(result.returncode, 0, result.stdout)
        # 起点のソースが先、サブディレクトリのソースが後に並ぶ。
        self.assertEqual(self.md5_sources(result), ["sample.c", "other.c"], result.stdout)
        self.assert_covered(result, ["sample.c", "other.c"])
        summary = (self.leaf / "results/all_tests/summary.md").read_text(encoding="utf-8")
        self.assertIn("other.c", summary)
        self.assertIn("sample.c", summary)

    def test_child_sources_only(self):
        result = self.run_tests("")
        self.assertEqual(result.returncode, 0, result.stdout)
        self.assertEqual(self.md5_sources(result), ["other.c"], result.stdout)
        self.assert_covered(result, ["other.c"])


if __name__ == "__main__":
    unittest.main()
