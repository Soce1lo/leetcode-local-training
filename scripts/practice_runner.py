"""Run local builds and examples for a resolved practice problem."""

import os
from pathlib import Path
import shutil
import subprocess
import sys


def _check_path(base: Path, path: Path) -> None:
    relative = path.relative_to(base)
    for part in relative.parts:
        if part == "..":
            raise ValueError(f"路径超出允许范围：{path}")
        base = base / part
        if base.is_symlink():
            raise ValueError(f"不支持符号链接：{base}")


def _source(language_dir: Path, name: str) -> Path:
    path = language_dir / name
    _check_path(language_dir, path)
    if not path.is_file() or not path.read_bytes().strip():
        raise ValueError(f"缺少源码或源码为空：{path}")
    return path


def _output(build_dir: Path, name: str) -> Path:
    path = build_dir / name
    _check_path(build_dir, path)
    if path.exists() and (not path.is_file() or path.stat().st_nlink != 1):
        raise ValueError(f"产物路径必须是普通的独立文件：{path}")
    return path


def _samples(directory: Path) -> list[tuple[Path, Path]]:
    sample_dir = directory / "samples"
    _check_path(directory, sample_dir)
    inputs = sorted(path for path in sample_dir.glob("*.in") if not path.name.startswith("."))
    if not inputs:
        raise ValueError(f"没有找到样例输入：{sample_dir}/*.in")

    samples = []
    for input_path in inputs:
        expected = input_path.with_suffix(".out")
        for path in (input_path, expected):
            _check_path(sample_dir, path)
            if not path.is_file():
                raise ValueError(f"样例文件缺失或无法读取：{path}")
        samples.append((input_path, expected))
    return samples


def _compiler(setting: str, default: str) -> str:
    name = os.environ.get(setting) or default
    compiler = shutil.which(name)
    if compiler is None:
        raise ValueError(f"找不到编译器：{name}（可用 {setting} 指定）")
    return compiler


def _test_rust_samples(binary: Path, samples: list[tuple[Path, Path, Path]]) -> int:
    passed = 0
    program_status = 0
    for sample_input, expected, actual in samples:
        with sample_input.open("rb") as stdin, actual.open("wb") as stdout:
            status = subprocess.run([binary], stdin=stdin, stdout=stdout).returncode
        if status:
            program_status = program_status or status
            print(f"失败：{sample_input.stem}（程序退出状态 {status}）", file=sys.stderr)
        elif expected.read_bytes() != actual.read_bytes():
            print(f"失败：{sample_input.stem}（输出不匹配）：{actual}", file=sys.stderr)
        else:
            passed += 1
            print(f"通过：{sample_input.stem}")

    total = len(samples)
    if passed != total:
        print(f"外部题目样例失败：{passed}/{total} 通过。", file=sys.stderr)
        return program_status or 1
    print(f"外部题目样例通过：{passed}/{total}。")
    return 0


def _test_leetcode(binary: Path, language: str, directory: Path) -> int:
    if language == "rust":
        listed = subprocess.run([binary, "--list", "--format", "terse"], stdout=subprocess.PIPE)
        if listed.returncode:
            return listed.returncode
        if not any(line.endswith(b": test") for line in listed.stdout.splitlines()):
            raise ValueError(f"没有找到 Rust 测试：{directory / 'rust' / 'test.rs'}")
    print(f"运行 LeetCode Example：{directory.name}", flush=True)
    return subprocess.run([binary]).returncode


def run(root: Path, directory: Path, language: str, *, test: bool, sanitize: bool) -> int:
    """Run the selected language using only the workspace's local files."""
    _check_path(root, directory)
    external = directory.relative_to(root).parts[0] == "external-problems"
    if language == "rust" and sanitize:
        raise ValueError("Rust 构建和测试不支持 --sanitize")

    language_dir = directory / language
    build_dir = language_dir / ".build"
    _check_path(directory, build_dir)
    if build_dir.exists() and not build_dir.is_dir():
        raise ValueError(f"产物目录不可用：{build_dir}")

    extension = "rs" if language == "rust" else language
    if external:
        source = _source(language_dir, f"main.{extension}")
        binary_name = f"main-{language}"
    else:
        _source(language_dir, f"solution.{extension}")
        source = _source(language_dir, f"test.{extension}")
        binary_name = f"test-{language}"

    if sanitize and (external or language == "cpp"):
        binary_name += "-sanitize"
    binary = _output(build_dir, binary_name)
    samples = []
    if external and test:
        samples = [
            (sample_input, expected, _output(build_dir, f"{sample_input.stem}.actual"))
            for sample_input, expected in _samples(directory)
        ]

    if language == "c" or (external and language == "cpp"):
        action = "test" if test else "build"
        variant = "external-c" if external else "c"
        arguments = [root / "scripts" / f"{action}-{variant}"]
        if language == "cpp":
            arguments.append("--cpp")
        if sanitize:
            arguments.append("--sanitize")
        return subprocess.run([*arguments, directory]).returncode

    if language == "cpp":
        arguments = [_compiler("CXX", "clang++"), "-std=c++17", "-Wall", "-Wextra", "-Wpedantic",
                     "-g", "-O0"]
        if sanitize:
            arguments.extend(["-fsanitize=address,undefined", "-fno-omit-frame-pointer"])
    else:
        arguments = [_compiler("RUSTC", "rustc"), "--edition=2021", "-g"]
        if not external:
            arguments.append("--test")

    build_dir.mkdir(exist_ok=True)
    status = subprocess.run([*arguments, source, "-o", binary]).returncode
    if status:
        return status
    print(f"编译通过：{binary}", flush=True)
    if not test:
        return 0
    if external:
        return _test_rust_samples(binary, samples)
    return _test_leetcode(binary, language, directory)
