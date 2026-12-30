"""リンクするライブラリの MD5 の記録 (obj/library_digests/) を、一時的なワークスペースで確認する。

compute_test_signature.sh を直接実行し、出力した一覧と記録の内容を確かめる。
記録を使ったかどうかは、記録に書いた偽の MD5 が出力に現れるかどうかで見分ける。
"""

import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import tempfile
import time
import unittest

# Windows の subprocess は System32 を PATH より先に探すため、名前だけで起動すると
# WSL の bash.exe を選ぶことがある。PATH 上の bash (Git Bash など) を明示して使う。
# see: https://learn.microsoft.com/en-us/windows/win32/api/processthreadsapi/nf-processthreadsapi-createprocessw
BASH = shutil.which("bash") or "bash"

TESTFW = Path(__file__).resolve().parents[1]
MAKEFW = TESTFW.parent / "makefw"

FAKE_MD5 = "0123456789abcdef" * 2
TIMEOUT_SEC = 300

# 子プロセスの Python の時計と open() を差し替える (Linux だけで使う)。
SITE_CUSTOMIZE = """import builtins, os, time
original_time_ns = time.time_ns
shift_ns = int(os.environ.get("LIBRARY_DIGESTS_TEST_CLOCK_SHIFT_SEC", "0")) * 1_000_000_000
time.time_ns = lambda: original_time_ns() + shift_ns
changed_library = os.environ.get("LIBRARY_DIGESTS_TEST_CHANGED_LIBRARY")
original_open = builtins.open
def open_and_change(file, mode="r", *arguments, **keywords):
    if changed_library and mode == "rb" and os.fspath(file) == changed_library:
        with original_open(file, "ab") as library:
            library.write(b"changed while reading")
    return original_open(file, mode, *arguments, **keywords)
builtins.open = open_and_change
"""


def md5_of(path):
    return hashlib.md5(Path(path).read_bytes()).hexdigest()


class LibraryDigestsTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        """テストごとのライブラリを先に作り、記録の対象になる古さ (2 秒) になるまで 1 回だけ待つ。"""
        temp = tempfile.TemporaryDirectory(prefix="testfw library digests ")
        cls.addClassCleanup(temp.cleanup)
        cls.root = Path(temp.name).resolve() / "workspace"
        cls.testfw = cls.root / "framework/testfw"
        for source in (TESTFW, MAKEFW):
            shutil.copytree(source / "bin_internal", cls.root / "framework" / source.name / "bin_internal",
                            ignore=shutil.ignore_patterns("__pycache__"))
        shutil.copytree(MAKEFW / "makefiles", cls.root / "framework/makefw/makefiles")
        (cls.root / ".workspaceRoot").touch()
        cls.library_dir = cls.root / "app/sample/test/lib"
        cls.library_dir.mkdir(parents=True)
        for name in unittest.TestLoader().getTestCaseNames(cls):
            (cls.library_dir / (name + ".a")).write_bytes(b"library of " + name.encode("ascii"))
        time.sleep(2.5)

    def setUp(self):
        self.digests_dir = self.testfw / "obj/library_digests"
        self.addCleanup(shutil.rmtree, self.testfw / "obj", ignore_errors=True)
        self.library = self.library_dir / (self._testMethodName + ".a")
        self.leaf = self.root / "app/sample/test/src" / self._testMethodName
        self.leaf.mkdir(parents=True)
        (self.leaf / "sampleTest.cc").write_bytes(b"int sample;\n")
        (self.leaf / "makepart.mk").write_bytes(b"LINK_TEST = 1\n")
        self.env = {
            key: value for key, value in os.environ.items()
            if key not in ("TEST_SRCS", "ADD_SRCS", "WORKSPACE_DIR", "MAKEFLAGS", "MFLAGS")
        }
        self.env["MAKEFW_HOME"] = (self.root / "framework/makefw").as_posix()
        self.env["TESTFW_HOME"] = self.testfw.as_posix()
        self.env["MAKEFW_TEST_LIBS"] = "../../lib/" + self.library.name

    def start(self, **variables):
        return subprocess.Popen(
            [BASH, str(self.testfw / "bin_internal/compute_test_signature.sh")],
            cwd=self.leaf, env=dict(self.env, **variables),
            stdout=subprocess.PIPE, stderr=subprocess.PIPE, encoding="utf-8",
        )

    def finish(self, process):
        output, errors = process.communicate(timeout=TIMEOUT_SEC)
        self.assertEqual(process.returncode, 0, errors)
        # 記録の読み書きに失敗しても、メッセージを出さない。
        self.assertEqual(errors, "")
        return output

    def signature(self, **variables):
        return self.finish(self.start(**variables))

    def listed_md5(self, output, path=None):
        relative = (path or self.library).relative_to(self.root).as_posix()
        # テスト コードは、サブ手順の抜粋元としても一覧に載り、同じ行が 2 回現れる。
        digests = {line[:32] for line in output.splitlines() if line[34:] == relative}
        self.assertEqual(len(digests), 1, (relative, digests))
        return digests.pop()

    def record_path(self, path=None):
        """記録の名前は、実際のパスの MD5 に .json を付けたもの。"""
        real_path = os.path.realpath(path or self.library)
        return self.digests_dir / (hashlib.md5(real_path.encode("utf-8")).hexdigest() + ".json")

    def expected_record(self, digest, path=None):
        path = path or self.library
        status = os.stat(path)
        record = {
            "version": 1, "path": os.path.realpath(path), "size": status.st_size,
            "mtime_ns": status.st_mtime_ns, "device": status.st_dev, "inode": status.st_ino,
        }
        if os.name != "nt":
            record["ctime_ns"] = status.st_ctime_ns
        record["md5"] = digest
        return record

    @staticmethod
    def encode_record(record):
        return (json.dumps(record, ensure_ascii=False) + "\n").encode("utf-8")

    def write_record(self, record, path=None):
        self.digests_dir.mkdir(parents=True, exist_ok=True)
        self.record_path(path).write_bytes(self.encode_record(record))

    def read_record(self):
        content = self.record_path().read_bytes()
        record = json.loads(content.decode("utf-8"))
        # 書式が違うと、write_record() の記録が使われない理由が、確かめたい違いではなくなる。
        self.assertEqual(content, self.encode_record(record))
        return record

    def assert_no_temporary_files(self):
        self.assertEqual([path.name for path in self.digests_dir.iterdir() if path.suffix != ".json"], [])

    def python_hook(self, **variables):
        """子プロセスの Python に SITE_CUSTOMIZE を読ませる環境変数を返す。"""
        hook_dir = tempfile.TemporaryDirectory(prefix="testfw_library_digests_hook_")
        self.addCleanup(hook_dir.cleanup)
        (Path(hook_dir.name) / "sitecustomize.py").write_text(SITE_CUSTOMIZE, encoding="utf-8")
        return dict(variables, PYTHONPATH=hook_dir.name)

    def test_output_is_same_with_and_without_record(self):
        without_record = self.signature()
        self.assertEqual(self.listed_md5(without_record), md5_of(self.library))
        self.assertEqual(self.listed_md5(without_record, self.leaf / "sampleTest.cc"),
                         md5_of(self.leaf / "sampleTest.cc"))
        self.assertEqual(self.read_record(), self.expected_record(md5_of(self.library)))
        self.assert_no_temporary_files()
        self.assertEqual(self.signature(), without_record)
        shutil.rmtree(self.digests_dir)
        self.assertEqual(self.signature(), without_record)

    def test_recorded_md5_is_used_while_library_is_unchanged(self):
        self.signature()
        self.write_record(dict(self.read_record(), md5=FAKE_MD5))
        self.assertEqual(self.listed_md5(self.signature()), FAKE_MD5)
        # 絶対パスで指定しても、同じ記録を使う。
        self.assertEqual(self.listed_md5(self.signature(MAKEFW_TEST_LIBS=self.library.as_posix())), FAKE_MD5)

    def test_any_difference_in_information_recomputes(self):
        # ライブラリを変えると複数の情報が同時に変わるため、記録の側を 1 つずつ変えて、それぞれを比べることを確かめる。
        fields = ["size", "mtime_ns", "device", "inode"]
        if os.name != "nt":
            fields.append("ctime_ns")
        for field in fields:
            with self.subTest(field=field):
                record = self.expected_record(FAKE_MD5)
                record[field] += 1
                self.write_record(record)
                self.assertEqual(self.listed_md5(self.signature()), md5_of(self.library))
                self.assertEqual(self.read_record(), self.expected_record(md5_of(self.library)))

    def test_changed_library_is_read_again(self):
        original = self.library.read_bytes()
        status = os.stat(self.library)

        def restore_mtime():
            os.utime(self.library, ns=(status.st_atime_ns, status.st_mtime_ns))

        def change_size():
            self.library.write_bytes(original + b"!")
            restore_mtime()

        def change_mtime():
            self.library.write_bytes(original.swapcase())
            os.utime(self.library, ns=(status.st_atime_ns, status.st_mtime_ns + 1_000_000_000))

        def replace_file():
            replacement = self.library.with_suffix(".new")
            replacement.write_bytes(original.swapcase())
            os.replace(replacement, self.library)
            restore_mtime()

        for change in (change_size, change_mtime, replace_file):
            with self.subTest(change=change.__name__):
                self.library.write_bytes(original)
                restore_mtime()
                self.write_record(self.expected_record(FAKE_MD5))
                change()
                self.assertEqual(self.listed_md5(self.signature()), md5_of(self.library))

    @unittest.skipIf(os.name == "nt", "[Linux] Windows の st_ctime は作成時刻のため、この書き換えを見つけられない")
    def test_rewrite_with_restored_mtime_is_read_again(self):
        self.write_record(self.expected_record(FAKE_MD5))
        before = os.stat(self.library)
        self.library.write_bytes(self.library.read_bytes().swapcase())
        os.utime(self.library, ns=(before.st_atime_ns, before.st_mtime_ns))
        after = os.stat(self.library)
        self.assertEqual((after.st_size, after.st_mtime_ns, after.st_ino),
                         (before.st_size, before.st_mtime_ns, before.st_ino))
        self.assertEqual(self.listed_md5(self.signature()), md5_of(self.library))

    def test_broken_record_is_recomputed_and_rewritten(self):
        valid = self.expected_record(FAKE_MD5)
        without_md5 = {key: value for key, value in valid.items() if key != "md5"}
        contents = {
            "empty": b"",
            "truncated": self.encode_record(valid)[:-10],
            "invalid utf-8": b"\xff\xfe\x00",
            "not an object": b"[1, 2]",
            "string": b'"md5"',
            "other version": self.encode_record(dict(valid, version=2)),
            "other path": self.encode_record(dict(valid, path=valid["path"] + ".other")),
            "trailing data": self.encode_record(valid) + b"x",
            "no md5": self.encode_record(without_md5),
            "short md5": self.encode_record(dict(valid, md5=FAKE_MD5[:-1])),
            "invalid md5": self.encode_record(dict(valid, md5=FAKE_MD5[:16] + "Z" + FAKE_MD5[17:])),
            "md5 is not a string": self.encode_record(dict(valid, md5=1)),
        }
        self.digests_dir.mkdir(parents=True)
        for name, content in contents.items():
            with self.subTest(content=name):
                self.record_path().write_bytes(content)
                self.assertEqual(self.listed_md5(self.signature()), md5_of(self.library))
                self.assertEqual(self.read_record(), self.expected_record(md5_of(self.library)))

    def test_unwritable_record_does_not_fail(self):
        expected = self.signature()
        shutil.rmtree(self.testfw / "obj")
        # 権限による失敗は、root での実行と Windows で再現できないため、両 OS で必ず失敗する配置を使う。
        with self.subTest("ディレクトリを作れない"):
            (self.testfw / "obj").write_bytes(b"")
            self.assertEqual(self.signature(), expected)
            (self.testfw / "obj").unlink()
        with self.subTest("記録を置き換えられない"):
            self.record_path().mkdir(parents=True)
            self.assertEqual(self.signature(), expected)
            self.assertTrue(self.record_path().is_dir())
            self.assert_no_temporary_files()

    def test_concurrent_runs_return_same_output(self):
        expected = self.signature()
        shutil.rmtree(self.digests_dir)
        for state in ("記録なし", "記録あり", "壊れた記録"):
            with self.subTest(state):
                if state == "壊れた記録":
                    self.record_path().write_bytes(b"{")
                processes = [self.start() for _ in range(6)]
                outputs = [self.finish(process) for process in processes]
                self.assertEqual(outputs, [expected] * len(processes))
                self.assert_no_temporary_files()
        # Windows では置き換えがすべて失敗することもあり得るため、単独で 1 回動かした後の記録を確かめる。
        self.assertEqual(self.signature(), expected)
        self.assertEqual(self.read_record(), self.expected_record(md5_of(self.library)))

    def test_recently_modified_library_is_not_recorded(self):
        # 起動の遅い環境でも計算を始める時刻より新しくなるように、更新時刻を未来にする。
        future = time.time() + 3600
        os.utime(self.library, (future, future))
        variables = {}
        if os.name != "nt":
            # Linux では os.utime() が st_ctime も更新する。子プロセスの時計を 30 分進めて、更新時刻だけを新しくする。
            variables = self.python_hook(LIBRARY_DIGESTS_TEST_CLOCK_SHIFT_SEC="1800")
        self.assertEqual(self.listed_md5(self.signature(**variables)), md5_of(self.library))
        self.assertFalse(self.record_path().exists())

    @unittest.skipIf(os.name == "nt", "[Linux] st_ctime を状態の変更時刻として使う OS だけで検証する")
    def test_recent_status_change_is_not_recorded(self):
        # st_ctime は任意の値にできないため、子プロセスの時計を 1 時間戻し、更新時刻はさらに古くする。
        old = time.time() - 7200
        os.utime(self.library, (old, old))
        variables = self.python_hook(LIBRARY_DIGESTS_TEST_CLOCK_SHIFT_SEC="-3600")
        self.assertEqual(self.listed_md5(self.signature(**variables)), md5_of(self.library))
        self.assertFalse(self.record_path().exists())
        # 時計を進めると記録する。記録しなかった理由が、ほかの失敗ではないことを確かめる。
        variables["LIBRARY_DIGESTS_TEST_CLOCK_SHIFT_SEC"] = "3600"
        self.signature(**variables)
        self.assertEqual(self.read_record(), self.expected_record(md5_of(self.library)))

    @unittest.skipIf(os.name == "nt", "[Linux] 埋め込み版 Python は PYTHONPATH を使わず、open() を差し替えられない")
    def test_library_changed_while_reading_is_not_recorded(self):
        before = md5_of(self.library)
        variables = self.python_hook(LIBRARY_DIGESTS_TEST_CHANGED_LIBRARY="../../lib/" + self.library.name)
        listed = self.listed_md5(self.signature(**variables))
        self.assertNotEqual(listed, before)
        self.assertEqual(listed, md5_of(self.library))
        self.assertFalse(self.record_path().exists())

    def test_only_libraries_use_records(self):
        for name in ("sampleTest.cc", "makepart.mk"):
            self.write_record(self.expected_record(FAKE_MD5, self.leaf / name), self.leaf / name)
        output = self.signature()
        for name in ("sampleTest.cc", "makepart.mk"):
            self.assertEqual(self.listed_md5(output, self.leaf / name), md5_of(self.leaf / name))

    def test_make_clean_removes_records(self):
        shutil.copyfile(TESTFW / "makefile", self.testfw / "makefile")
        for name in ("libsrc", "test"):
            (self.testfw / name).mkdir()
            (self.testfw / name / "makefile").write_bytes(b".PHONY: clean\nclean: ;\n")
        self.signature()
        self.assertTrue(self.record_path().is_file())
        result = subprocess.run(
            ["make", "--no-print-directory", "-C", str(self.testfw), "clean"], env=self.env,
            stdout=subprocess.PIPE, stderr=subprocess.STDOUT, encoding="utf-8", timeout=TIMEOUT_SEC,
        )
        self.assertEqual(result.returncode, 0, result.stdout)
        self.assertFalse(self.digests_dir.exists())


if __name__ == "__main__":
    unittest.main()
