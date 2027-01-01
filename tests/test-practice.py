"""Offline CLI contracts. Fixtures live outside both real problem trees."""

import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import unittest


ROOT = Path(__file__).resolve().parents[1]


class PracticeTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory(prefix="practice tests ")
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name).resolve()
        scripts = self.root / "scripts"
        scripts.mkdir()
        for pattern in ("practice*", "*external*.sh", "*-external-c"):
            for file in (ROOT / "scripts").glob(pattern):
                shutil.copy(file, scripts)
        self.lc = self.root / "problems/0001-fixture"
        self.ext = self.root / "external-problems/kamacoder/test/0001-fixture"
        self.lc.mkdir(parents=True)
        (self.ext / "samples").mkdir(parents=True)
        self.put(self.lc / "README.md", "# 0001. 接口\n")
        self.put(self.lc / "examples.txt", "1\n")
        self.put(self.ext / "README.md", "# 输入输出\n")
        self.put(self.ext / "metadata.json", json.dumps({
            "source": "kamacoder", "collection": "test", "problem_id": 1076, "title": "输入输出",
            "sample_count": 1, "io_mode": "stdin-stdout"}))
        self.put(self.ext / "samples/01.in", "1\n")
        self.put(self.ext / "samples/01.out", "1\n")
        self.config = self.root / "config/training.json"
        self.config.parent.mkdir()
        self.put(self.config, json.dumps({
            "lc:1": {"skills": ["索引", "边界"], "algorithms": ["哈希表"], "question": "哪些边界？"},
            "kama:1076": {"skills": ["设计"], "algorithms": ["工厂方法模式"], "question": "哪些变化？"}
        }))

    @staticmethod
    def put(file, text):
        file.write_text(text, encoding="utf-8")

    def cli(self, *args, ok=True, **env):
        proc = subprocess.run([sys.executable, self.root / "scripts/practice", *args],
                              cwd=self.root, env={**os.environ, **env},
                              text=True, capture_output=True, timeout=35)
        self.assertEqual(proc.returncode == 0, ok, (args, proc.stdout, proc.stderr))
        self.assertNotIn("Traceback", proc.stderr)
        return proc.stdout + proc.stderr

    def test_offline_filter_and_source_identity(self):
        self.assertIn("接口", self.cli("list", "--skill", "边界", "--algorithm", "哈希"))
        self.assertNotIn("kama:", self.cli("list", "--algorithm", "哈希"))
        self.assertIn("lc:1", self.cli("show", "0001"))
        self.assertIn("kama:1076", self.cli("show", self.ext / "samples/01.in"))
        self.cli("show", "kama:1", ok=False)
        self.cli("show", self.config, ok=False)

    def test_index_and_drift(self):
        self.cli("index")
        self.cli("check")
        page = self.root / "TRAINING.md"
        self.assertIn("哈希表", page.read_text())
        self.put(page, "手写内容")
        self.cli("check", ok=False)
        self.cli("index", ok=False)
        self.assertEqual(page.read_text(), "手写内容")

    def test_missing_and_duplicate_entries(self):
        self.put(self.config, "{}")
        self.assertIn("未分类", self.cli("list"))
        self.assertIn("未分类", self.cli("check", ok=False))
        self.put(self.config, '{"lc:1": {}, "lc:1": {}}')
        self.assertIn("重复", self.cli("list", ok=False))

    def test_duplicate_directory_and_unpaired_samples(self):
        (self.ext / "samples/01.out").rename(self.ext / "samples/02.out")
        self.assertIn("样例", self.cli("index", ok=False))
        self.assertIn("样例", self.cli("test", "kama:1076", "--lang", "cpp", ok=False))
        shutil.copytree(self.lc, self.lc.with_name("0001-second"))
        self.assertIn("重复", self.cli("list", ok=False))

    def test_add_preserves_work_and_directory_is_shared(self):
        for lang in ("c", "cpp", "rust"):
            self.cli("add", "1", "--lang", lang)
        self.assertEqual(len(list(self.lc.parent.iterdir())), 1)
        self.assertEqual((self.lc / "examples.txt").read_text(), "1\n")
        cpp = self.lc / "cpp/solution.cpp"
        self.put(cpp, "// Existing work\n")
        self.cli("add", "1", "--lang", "cpp", ok=False)
        (self.lc / "cpp/test.cpp").unlink()
        self.cli("add", "1", "--lang", "cpp")
        self.assertEqual(cpp.read_text(), "// Existing work\n")
        self.assertIn("--lang", self.cli("test", "1", ok=False))
        self.assertIn("不同实现", self.cli("test", cpp, "--lang", "rust", ok=False))
        self.assertIn("rust/solution.rs", self.cli("show", "lc:1"))

    def test_refuse_symlinks(self):
        (self.lc / "cpp").symlink_to(self.ext)
        self.cli("add", "1", "--lang", "cpp", ok=False)
        self.assertFalse((self.ext / "solution.cpp").exists())
        self.cli("add", self.lc / "cpp", "--lang", "rust", ok=False)
        self.assertFalse((self.ext / "rust").exists())
        self.cli("add", "1", "--lang", "rust")
        (self.lc / "rust/.build").symlink_to(self.ext)
        self.assertIn("符号链接", self.cli("build", "1", "--lang", "rust", ok=False))

    def test_cpp_driver_build_test_and_status(self):
        self.cli("add", "1", "--lang", "cpp")
        self.cli("build", "1")
        self.cli("test", "1", ok=False)  # No green result for the untouched scaffold.
        self.put(self.lc / "cpp/solution.cpp", "constexpr int fixture = 1;\n")
        self.put(self.lc / "cpp/test.cpp", '#include "solution.cpp"\nint main() { return fixture != 1; }\n')
        self.cli("test", self.lc / "cpp/test.cpp", "--sanitize")
        self.assertTrue((self.lc / "cpp/.build/test-cpp-sanitize").is_file())

    def test_external_pair_is_shared(self):
        for lang in ("c", "cpp"):
            self.cli("add", "kama:1076", "--lang", lang)
            self.put(self.ext / lang / f"main.{lang}", "#include <stdio.h>\nint main(void) { return puts(\"1\") < 0; }\n")
            self.assertIn("1/1", self.cli("test", "kama:1076", "--lang", lang))
        self.put(self.ext / "samples/01.out", "different\n")
        self.cli("test", self.ext / "cpp/main.cpp", ok=False)
        self.cli("test", self.ext / "c/main.c", ok=False)

    def test_rust_toolchain_errors(self):
        self.cli("add", "1", "--lang", "rust")
        self.assertIn("RUSTC", self.cli("test", "1", ok=False, RUSTC="missing-rustc-test"))
        self.assertIn("--sanitize", self.cli("test", "1", "--sanitize", ok=False))

    def test_rust_dispatch_with_stub(self):
        # Test argument routing, zero-test rejection and output comparison, not Rust compilation.
        tool = self.root / "compiler"
        self.put(tool, """#!/usr/bin/env python3
import pathlib, sys
args = sys.argv[1:]
assert '--edition=2021' in args
binary = pathlib.Path(args[args.index('-o')+1])
if '--test' in args:
    assert binary.name == 'test-rust'
    script = 'if [ "$1" = "--list" ]; then echo "$TEST_LIST"; fi'
else:
    assert binary.name == 'main-rust'
    script = 'cat'
binary.write_text('#!/bin/sh\\n'+script+'\\n')
binary.chmod(0o755)
""")
        tool.chmod(0o755)
        for target in ("lc:1", "kama:1076"):
            self.cli("add", target, "--lang", "rust")
        self.cli("test", "lc:1", RUSTC=str(tool), TEST_LIST="fixture: test")
        self.assertIn("没有找到 Rust 测试", self.cli("test", "lc:1", ok=False, RUSTC=str(tool), TEST_LIST=""))
        self.assertIn("1/1", self.cli("test", "kama:1076", RUSTC=str(tool)))
        self.put(self.ext / "samples/01.out", "1")
        self.cli("test", "kama:1076", ok=False, RUSTC=str(tool))

    @unittest.skipUnless(shutil.which(os.environ.get("RUSTC", "rustc")), "rustc 未安装")
    def test_native_rust(self):
        self.cli("add", "1", "--lang", "rust")
        self.put(self.lc / "rust/solution.rs", "pub const VALUE: i32 = 1;\n")
        self.put(self.lc / "rust/test.rs", "mod solution;\n#[test] fn check() { assert_eq!(solution::VALUE, 1); }\n")
        self.cli("test", "1")
        self.cli("add", "kama:1076", "--lang", "rust")
        self.put(self.ext / "rust/main.rs", 'fn main() { println!("1"); }\n')
        self.assertIn("1/1", self.cli("test", "kama:1076"))


if __name__ == "__main__":
    unittest.main(verbosity=2)
