"""テストのビルド時の入力の署名 (obj/build_input.signature) と test.stamp の判定を、一時的なワークスペースで確認する。

次の 3 つの場面を、実際の make test で再現する。
  1. ソースの内容を変えて更新時刻を実行ファイルより古くした場合に、make test が作り直して新しいテストを実行する。
  2. 実行ファイルを作り直した後の make test が、実行を省略しない。
  3. リンクするライブラリを作り直した後の make test が、新しいライブラリでテストを実行する。
"""

import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import time
import unittest

# 埋め込み版 Python (._pth) はスクリプトのディレクトリを sys.path に入れないため、明示的に追加する。
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

# Windows の subprocess は System32 を PATH より先に探すため、名前だけで起動すると
# WSL の bash.exe を選ぶことがある。PATH 上の bash (Git Bash など) を明示して使う。
# see: https://learn.microsoft.com/en-us/windows/win32/api/processthreadsapi/nf-processthreadsapi-createprocessw
BASH = shutil.which("bash") or "bash"

TESTFW = Path(__file__).resolve().parents[1]
MAKEFW = TESTFW.parent / "makefw"

SKIPPING = "INFO: Skipping test (dependencies are unchanged and clean)"
REBUILDING = "INFO: Rebuilding test"

TEST_SOURCE = """#include <gtest/gtest.h>
#include <cstdio>
TEST(BuildInput, Marker) {{
    std::printf("MARKER={marker}\\n");
#ifdef VARIANT
    std::printf("VARIANT=%d\\n", VARIANT);
#endif
    EXPECT_TRUE(true);
}}
int main(int argc, char **argv) {{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}}
"""


class BuildInputSignatureTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        """テスト ディレクトリが使う testfw のライブラリまで作ったワークスペースを、1 回だけ用意する。"""
        temp = tempfile.TemporaryDirectory(prefix="testfw build input template ")
        cls.addClassCleanup(temp.cleanup)
        cls.template = Path(temp.name).resolve() / "workspace"
        (cls.template / "framework/testfw").mkdir(parents=True)
        for directory in ("makefiles", "bin_internal"):
            shutil.copytree(MAKEFW / directory, cls.template / "framework/makefw" / directory)
        for directory in ("bin_internal", "include", "include_internal", "include_override", "libsrc"):
            shutil.copytree(TESTFW / directory, cls.template / "framework/testfw" / directory)
        # テスト ディレクトリの上位にある makepart.mk と makefile も、実際の配置のまま使う。
        for name in ("makepart.mk", "makefile"):
            shutil.copyfile(TESTFW / name, cls.template / "framework/testfw" / name)
        (cls.template / "framework/testfw/test/src").mkdir(parents=True)
        shutil.copyfile(TESTFW / "test/makefile", cls.template / "framework/testfw/test/makefile")
        shutil.copyfile(TESTFW / "test/src/makefile", cls.template / "framework/testfw/test/src/makefile")
        # Google Test の配布物は大きいため、可能ならシンボリック リンクで共有する。
        gtest = cls.template / "framework/testfw/gtest"
        try:
            os.symlink(TESTFW / "gtest", gtest, target_is_directory=True)
        except (OSError, NotImplementedError):
            shutil.copytree(TESTFW / "gtest", gtest)
        (cls.template / ".workspaceRoot").touch()
        cls.env = cls.base_env(cls.template)
        for library in ("test_com", "testfw_gtest_main"):
            result = subprocess.run(
                ["make", "--no-print-directory", "-C", str(cls.template / "framework/testfw/libsrc" / library)],
                env=cls.env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                encoding="utf-8", timeout=900,
            )
            if result.returncode:
                raise RuntimeError(result.stdout)

    @staticmethod
    def base_env(root):
        env = {
            key: value for key, value in os.environ.items()
            if key not in (
                "TEST_SRCS", "ADD_SRCS", "MAKEFW_TEST_LIBS", "WORKSPACE_DIR", "MAKEFW_WORKSPACE_DIR",
                "MAKEFW_HOME", "TESTFW_HOME", "GTEST_FILTER", "MAKEFW_TEST_FORCE", "TESTFW_QUICKTEST",
                "DEFINES", "BUILD_INPUT_TEST_DEFINE", "MAKEFLAGS", "MFLAGS",
            )
        }
        env["MAKEFW_HOME"] = (root / "framework/makefw").as_posix()
        env["TESTFW_HOME"] = (root / "framework/testfw").as_posix()
        return env

    def setUp(self):
        temp = tempfile.TemporaryDirectory(prefix="testfw build input ")
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name).resolve() / "workspace"
        shutil.copytree(self.template, self.root, symlinks=True)
        self.env = self.base_env(self.root)
        self.leaf = self.root / "framework/testfw/test/src/buildInputTest"
        self.leaf.mkdir(parents=True)
        # framework 配下のテストには app/makepart.mk が適用されないため、Google Test のリンクを明示する。
        shutil.copyfile(TESTFW / "test/src/mockSystemdTest/makefile", self.leaf / "makefile")
        self.write_source("one")
        with open(self.leaf / "makepart.mk", "w", encoding="utf-8", newline="\n") as handle:
            handle.write("LINK_TEST = 1\nDEFINES += $(BUILD_INPUT_TEST_DEFINE)\n")
            if os.name == "nt":
                handle.write("LIBSDIR += $(TESTFW_HOME)/lib/$(TARGET_ARCH)/$(MSVC_CRT_SUBDIR)\n")
            else:
                handle.write("LIBSDIR += $(TESTFW_HOME)/lib/$(TARGET_ARCH)\n")

    def write_source(self, marker):
        with open(self.leaf / "buildInputTest.cc", "w", encoding="utf-8", newline="\n") as handle:
            handle.write(TEST_SOURCE.format(marker=marker))

    def make(self, *arguments, env=None):
        return subprocess.run(
            ["make", "--no-print-directory", "-C", str(self.leaf), *arguments],
            env=env or self.env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
            encoding="utf-8", timeout=900,
        )

    def make_ok(self, *arguments, env=None):
        result = self.make(*arguments, env=env)
        self.assertEqual(result.returncode, 0, result.stdout)
        return result.stdout

    @property
    def executable(self):
        return self.leaf / "bin" / (self.leaf.name + (".exe" if os.name == "nt" else ""))

    @property
    def obj_dir(self):
        """makefw の OBJDIR。Windows は CRT ごとに obj を分ける (obj/md など) ため、make に問い合わせる。"""
        if not hasattr(self, "_obj_dir"):
            result = subprocess.run(
                ["make", "--no-print-directory", "-s", "-C", str(self.leaf),
                 "--eval=__print_objdir: ; @echo $(OBJDIR)", "__print_objdir"],
                env=self.env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                encoding="utf-8", timeout=300,
            )
            self.assertEqual(result.returncode, 0, result.stdout)
            self._obj_dir = self.leaf / result.stdout.strip().splitlines()[-1]
        return self._obj_dir

    @property
    def record(self):
        return self.obj_dir / "build_input.signature"

    def test_record_is_written_after_link(self):
        self.make_ok("build")
        self.assertTrue(self.executable.is_file())
        text = self.record.read_text(encoding="utf-8")
        self.assertIn("buildInputTest.cc", text)
        self.assertFalse((self.obj_dir / "build_input.signature.pending").exists())

    def test_record_is_not_touched_by_dry_run(self):
        self.make_ok("-n", "build")
        self.assertFalse(self.record.exists())
        self.make_ok("build")
        before = self.record.read_bytes()
        self.write_source("two")
        self.make_ok("-n", "build")
        self.assertEqual(self.record.read_bytes(), before)
        self.assertTrue(self.executable.is_file())
        self.make_ok("-n", "test")
        self.assertEqual(self.record.read_bytes(), before)
        self.assertTrue(self.executable.is_file())

    def test_link_failure_removes_record(self):
        self.make_ok("build")
        self.assertTrue(self.record.is_file())
        self.write_source("one")
        env = dict(self.env, LIBS="no_such_library_for_build_input_test")
        result = self.make("build", env=env)
        self.assertNotEqual(result.returncode, 0, result.stdout)
        self.assertFalse(self.record.exists(), result.stdout)

    def test_older_modified_source_rebuilds_and_runs_new_test(self):
        # 場面 1: 内容を変えたソースの更新時刻が実行ファイルより古い。
        first = self.make_ok("test")
        self.assertIn("MARKER=one", first)
        self.assertNotIn(REBUILDING, first)
        self.assertTrue(self.record.is_file())

        self.write_source("two")
        old = time.time() - 3600
        os.utime(self.leaf / "buildInputTest.cc", (old, old))
        self.assertLess((self.leaf / "buildInputTest.cc").stat().st_mtime, self.executable.stat().st_mtime)

        second = self.make_ok("test")
        self.assertIn(REBUILDING, second)
        self.assertIn("MARKER=two", second)
        self.assertNotIn("MARKER=one", second)
        self.assertNotIn(SKIPPING, second)

        # 作り直した後は、記録が現在の入力と一致し、再び作り直さずに省略する。
        third = self.make_ok("test")
        self.assertNotIn(REBUILDING, third)
        self.assertIn(SKIPPING, third)

    def test_missing_record_rebuilds(self):
        self.make_ok("test")
        self.record.unlink()
        second = self.make_ok("test")
        self.assertIn(REBUILDING, second)
        self.assertTrue(self.record.is_file())

    def test_unchanged_inputs_are_skipped(self):
        self.make_ok("test")
        second = self.make_ok("test")
        self.assertIn(SKIPPING, second)
        self.assertNotIn(REBUILDING, second)

    def test_rebuilt_executable_is_not_skipped(self):
        # 場面 2: 入力の署名が同じでも、実行ファイルを作り直した後の make test は省略しない。
        first = self.make_ok("test")
        self.assertIn("MARKER=one", first)
        self.assertIn(SKIPPING, self.make_ok("test"))
        record = self.record.read_bytes()

        shutil.rmtree(self.leaf / "obj")
        before = self.executable.read_bytes()
        self.executable.unlink()
        variant = dict(self.env, BUILD_INPUT_TEST_DEFINE="VARIANT=2")
        self.make_ok("build", env=variant)
        self.assertNotEqual(self.executable.read_bytes(), before)
        self.assertTrue(self.record.is_file())
        self.assertEqual(self.record.read_bytes(), record)

        # makepart.mk が参照する環境変数は入力の署名に含まれない。実行ファイルの内容の差だけが再実行の根拠になる。
        # 環境変数を元に戻すと、makefw が指定の変化を検出して元の実行ファイルに作り直すため、同じ値で実行する。
        third = self.make_ok("test", env=variant)
        self.assertNotIn(SKIPPING, third)
        self.assertNotIn(REBUILDING, third)
        self.assertIn("MARKER=one", third)
        self.assertIn("VARIANT=2", third)
        self.assertIn(SKIPPING, self.make_ok("test", env=variant))

    def build_library(self, value):
        """値を返す関数だけの静的ライブラリを、testfw の libsrc と同じテンプレートで作り、そのパスを返す。"""
        name = "build_input_value"
        directory = self.root / "framework/testfw/libsrc" / name
        directory.mkdir(exist_ok=True)
        shutil.copyfile(TESTFW / "libsrc/testfw_gtest_main/makefile", directory / "makefile")
        with open(directory / (name + ".c"), "w", encoding="utf-8", newline="\n") as handle:
            handle.write("int build_input_value(void);\nint build_input_value(void) { return %d; }\n" % value)
        result = subprocess.run(
            ["make", "--no-print-directory", "-C", str(directory)],
            env=self.env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
            encoding="utf-8", timeout=900,
        )
        self.assertEqual(result.returncode, 0, result.stdout)
        file_name = name + ".lib" if os.name == "nt" else "lib" + name + ".a"
        libraries = list((self.root / "framework/testfw/lib").rglob(file_name))
        self.assertEqual(len(libraries), 1, result.stdout)
        return libraries[0]

    def test_rebuilt_library_runs_test_again(self):
        # 場面 3: リンクするライブラリの中身が変わる。
        self.build_library(1)
        with open(self.leaf / "makepart.mk", "a", encoding="utf-8", newline="\n") as handle:
            handle.write("LIBS += build_input_value\n")
        with open(self.leaf / "buildInputTest.cc", "a", encoding="utf-8", newline="\n") as handle:
            handle.write(
                'extern "C" int build_input_value(void);\n'
                'TEST(BuildInput, Library) { std::printf("LIBRARY=%d\\n", build_input_value()); }\n'
            )
        self.assertIn("LIBRARY=1", self.make_ok("test"))
        self.assertIn(SKIPPING, self.make_ok("test"))

        self.build_library(2)
        rebuilt = self.make_ok("test")
        self.assertNotIn(SKIPPING, rebuilt)
        self.assertIn("LIBRARY=2", rebuilt)
        self.assertIn(SKIPPING, self.make_ok("test"))

        # ライブラリの更新時刻が実行ファイルより古いと、make は更新時刻では作り直しに気付かない。
        # 入力の署名に含まれるライブラリの MD5 だけが、作り直しの根拠になる。
        library = self.build_library(3)
        old = time.time() - 3600
        os.utime(library, (old, old))
        self.assertLess(library.stat().st_mtime, self.executable.stat().st_mtime)
        older = self.make_ok("test")
        self.assertIn(REBUILDING, older)
        self.assertIn("LIBRARY=3", older)
        self.assertIn(SKIPPING, self.make_ok("test"))

    def test_long_add_srcs_keeps_recipes_short(self):
        # ADD_SRCS が多いテストでも、レシピは入力の一覧を含まず、短いままにする。
        # MSYS の sh は、Windows のネイティブの make から渡された -c の文字列を約 8,186 文字で
        # 切り詰める (MSYS 3.6.10 で実測)。一覧をレシピに展開すると、引用符の対応が崩れて失敗するか、
        # 後ろのコマンドが実行されないまま成功する。
        # Windows では、コンパイル、.gitignore の生成、テストの実行、clean がそれぞれ通ることで確かめる。
        # see: https://sourceware.org/pipermail/cygwin/2014-May/215364.html
        inputs = self.root / "framework/testfw/test/src/longAddSrcsInputs"
        inputs.mkdir()
        names = []
        # ファイル名を短くしても、本数で一覧を 8,192 文字より長く保つ。
        # TEMP が長い Windows でも、ソースのパスが 260 文字の上限に達しないようにするため。
        for index in range(160):
            name = "long_add_srcs_input_for_recipe_%03d.c" % index
            names.append(name)
            function = name[:-2]
            with open(inputs / name, "w", encoding="utf-8", newline="\n") as handle:
                handle.write("int %s(void);\nint %s(void) { return %d; }\n" % (function, function, index))
        with open(self.leaf / "makepart.mk", "a", encoding="utf-8", newline="\n") as handle:
            handle.write("ADD_SRCS += $(wildcard ../longAddSrcsInputs/*.c)\n")
        # 一覧は 8,192 文字を超えるため、sh を通さず make の $(info) で表示する (sh の -c では切り詰められる)。
        listed = self.make_ok("-s", "--eval=__print_add_srcs: ; @:$(info $(ADD_SRCS))", "__print_add_srcs")
        # 正規化で語が消えると一覧が空や不足のまま進むため、件数を先に比べて原因を示す。
        self.assertEqual(len(listed.split()), len(names), listed[:400])
        self.assertGreater(len(listed.strip().splitlines()[-1]), 8192)

        arguments = ["--trace", "test"]
        env = None
        if os.name != "nt":
            # Linux の sh は切り詰めないため、make が sh へ渡す -c の文字列の長さを記録して確かめる。
            # Linux 専用の gcc のコンパイルの規則 (gcc_pch.py) は、同じ言語のソースを引数に並べるが、
            # Windows では使わず、Linux の引数の上限は十分に大きいため対象から外す。
            # ワークスペースのパスは空白を含むため、SHELL に指定するスクリプトは空白のない場所に置く。
            shell_dir = tempfile.TemporaryDirectory(prefix="testfw_record_shell_")
            self.addCleanup(shell_dir.cleanup)
            lengths = Path(shell_dir.name) / "lengths.txt"
            shell = Path(shell_dir.name) / "record_shell.sh"
            with open(shell, "w", encoding="utf-8", newline="\n") as handle:
                handle.write(
                    "#!/bin/bash\n"
                    'if [ "$1" = "-c" ]; then\n'
                    '    case "$2" in *gcc_pch.py*) kind=linux-compile ;; *) kind=common ;; esac\n'
                    '    printf \'%s %s\\n\' "$kind" "${#2}" >> "$MAKEFW_TEST_SHELL_LENGTHS"\n'
                    'fi\n'
                    'exec /bin/bash "$@"\n'
                )
            shell.chmod(0o755)
            arguments.append("SHELL=" + shell.as_posix())
            env = dict(self.env, MAKEFW_TEST_SHELL_LENGTHS=str(lengths))
        output = self.make_ok(*arguments, env=env)
        self.assertIn("MARKER=one", output)

        # --trace が表示する _test_main のレシピは、TESTSH の確認で始まり、exit $status で終わる。
        end = output.index("exit $status")
        start = output.rindex('if [ -z "', 0, end)
        recipe = output[start:end]
        # 失敗時の表示が長くならないよう、レシピの先頭だけを示す。
        self.assertFalse(names[0] in recipe, recipe[:400])
        self.assertLess(len(recipe), 4096, recipe[:400])
        if os.name != "nt":
            recorded = [
                int(length) for kind, length in
                (line.split() for line in lengths.read_text(encoding="utf-8").splitlines())
                if kind == "common"
            ]
            self.assertTrue(recorded)
            self.assertLess(max(recorded), 8000)

        # .gitignore は、引き込んだすべてのソースを含む。
        ignored = (self.leaf / ".gitignore").read_text(encoding="utf-8").split()
        for name in names:
            self.assertIn("/" + name, ignored)

        # clean は、引き込んだすべてのソースと .gitignore を削除する。
        self.assertTrue((self.leaf / names[-1]).exists() or (self.leaf / names[-1]).is_symlink())
        self.make_ok("clean")
        for name in names:
            self.assertFalse((self.leaf / name).exists() or (self.leaf / name).is_symlink(), name)
        self.assertFalse((self.leaf / ".gitignore").exists())

if __name__ == "__main__":
    unittest.main()
