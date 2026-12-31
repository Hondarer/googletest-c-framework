"""libsrc/makefile がディレクトリを進める順番を、一時的なワークスペースで確認する。

実際の libsrc/makefile と makefw を使い、各ディレクトリには、呼ばれたことを記録するだけの makefile を置く。
ソースの多いディレクトリ (mock_libc) のほかは同時に進み、それがすべて成功した後に mock_libc が始まることを確かめる。
"""

import os
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest

TESTFW = Path(__file__).resolve().parents[1]
MAKEFW = TESTFW.parent / "makefw"

LARGE = "mock_libc"
SMALL = sorted(path.parent.name for path in (TESTFW / "libsrc").glob("*/makefile") if path.parent.name != LARGE)
# CPU 予算 8 の半分が、同時に動くコンパイラの数の上限になる。
BUDGET = 8
JOBS = 4
VARIANTS = ["RelWithDebInfo-shared", "Debug-shared", "RelWithDebInfo-static", "Debug-static"]

# 始まりと終わりを order.log へ書く。小さいディレクトリは、同時に動く数だけ始まるまで待つ。
LEAF = r"""SHELL := /bin/bash
.PHONY: default clean test quicktest
default clean test quicktest:
	@name="$${PWD##*/}"; variant="$$CONFIG-$$MSVC_CRT"; \
	echo "start $$name $@ $$variant $${JOBS_EFFECTIVE:-none}" >> ../order.log; \
	if [ "$$name" = "$$FAIL_IN" ]; then exit 3; fi; \
	if [ "$$name" != mock_libc ] && [ -z "$$FAIL_IN" ]; then \
		for i in {1..600}; do \
			[ "$$(grep -c "^start .* $$variant 1$$" ../order.log)" -ge "$$MEET" ] && break; \
			sleep 0.05; \
		done; \
	fi; \
	echo "end $$name $@ $$variant $${JOBS_EFFECTIVE:-none}" >> ../order.log
"""


class LibsrcOrderTest(unittest.TestCase):
    def run_make(self, platform, target, fail_in=""):
        """libsrc で make を実行し、終了コード、記録、出力を返す。"""
        with tempfile.TemporaryDirectory(prefix="testfw libsrc order ") as temp:
            libsrc = Path(temp).resolve() / "framework/testfw/libsrc"
            libsrc.mkdir(parents=True)
            shutil.copy(TESTFW / "libsrc/makefile", libsrc)
            for name in (*SMALL, LARGE):
                (libsrc / name).mkdir()
                (libsrc / name / "makefile").write_text(LEAF, encoding="utf-8", newline="\n")
            environment = {key: value for key, value in os.environ.items() if key not in {
                "MAKEFLAGS", "MFLAGS", "MAKELEVEL", "JOBS", "JOBS_EFFECTIVE", "CONFIG", "MSVC_CRT", "OS",
                "MAKEFW_CL_MP_JOBS", "MAKEFW_APP_COMPILE_BUDGET", "MAKEFW_APP_COMPILE_BUDGET_FILE",
                "TESTFW_WINDOWS_VARIANTS"}}
            environment.update(
                MAKEFW_HOME=MAKEFW.as_posix(), MAKEFW_CPU_BUDGET=str(BUDGET), MEET=str(JOBS), FAIL_IN=fail_in)
            if platform == "Windows":
                environment["OS"] = "Windows_NT"
            result = subprocess.run(
                ["make", target], cwd=libsrc, env=environment, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                encoding="utf-8", errors="backslashreplace", timeout=300)
            log = (libsrc / "order.log").read_text(encoding="utf-8").splitlines()
            return result.returncode, [line.split() for line in log], result.stdout

    def assert_order(self, records, target, variant, output):
        """1 種類の記録が、小さいディレクトリ、mock_libc の順であることを確かめる。"""
        self.assertEqual(sorted(name for event, name, *_ in records if event == "start"), sorted([*SMALL, LARGE]), output)
        self.assertEqual({tuple(record[2:4]) for record in records}, {(target, variant)}, output)
        self.assertEqual([record[:2] for record in records[-2:]], [["start", LARGE], ["end", LARGE]], output)
        running = 0
        peak = 0
        for event, *_ in records:
            running += 1 if event == "start" else -1
            peak = max(peak, running)
        self.assertEqual(peak, JOBS, output)
        # 小さいディレクトリの中は 1 つずつ、mock_libc の中は計算した並列度で進める。
        self.assertEqual({(name == LARGE, jobs) for _, name, _, _, jobs in records}, {(False, "1"), (True, str(JOBS))})

    def platforms(self):
        return ("Windows",) if os.name == "nt" else ("Linux", "Windows")

    def test_small_directories_run_before_large_directory(self):
        for platform in self.platforms():
            for target in ("default", "clean", "test", "quicktest"):
                with self.subTest(platform=platform, target=target):
                    status, records, output = self.run_make(platform, target)
                    self.assertEqual(status, 0, output)
                    # Windows の default と clean は、ランタイム ライブラリの種類ごとに繰り返す。
                    variants = VARIANTS if platform == "Windows" and target in ("default", "clean") else ["-"]
                    size = (len(SMALL) + 1) * 2
                    self.assertEqual(len(records), size * len(variants), output)
                    for index, variant in enumerate(variants):
                        self.assert_order(records[size * index:size * (index + 1)], target, variant, output)

    def test_failure_stops_before_next_step(self):
        for platform in self.platforms():
            for target in ("default", "clean"):
                for name in (SMALL[-1], LARGE):
                    with self.subTest(platform=platform, target=target, name=name):
                        status, records, output = self.run_make(platform, target, fail_in=name)
                        self.assertNotEqual(status, 0, output)
                        self.assertIn(name, {record[1] for record in records}, output)
                        if name != LARGE:
                            self.assertNotIn(LARGE, {record[1] for record in records}, output)
                        # 次の種類へ進まない。
                        self.assertEqual(len({record[3] for record in records}), 1, output)


if __name__ == "__main__":
    unittest.main()
