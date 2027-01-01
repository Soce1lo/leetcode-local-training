"""Map one source problem to its skills and methods. No editor or network state."""

from dataclasses import dataclass
import json
from pathlib import Path
import re
from urllib.parse import quote


@dataclass(frozen=True)
class Problem:
    key: str
    title: str
    directory: Path
    skills: tuple[str, ...]
    algorithms: tuple[str, ...]
    question: str

    @property
    def external(self):
        return not self.key.startswith("lc:")


def unique_object(pairs):
    obj = {}
    for key, value in pairs:
        if key in obj:
            raise ValueError(f"JSON 键重复：{key}")
        obj[key] = value
    return obj


def read_json(path):
    if path.is_symlink():
        raise ValueError(f"配置或题目元数据不支持符号链接：{path}")
    obj = json.loads(path.read_text(encoding="utf-8"), object_pairs_hook=unique_object)
    if not isinstance(obj, dict):
        raise ValueError(f"需要 JSON 对象：{path}")
    return obj


def single_line(value):
    return isinstance(value, str) and value.strip() == value and len(value.splitlines()) == 1


def mapping(root):
    rows = read_json(root / "config/training.json")
    for key, row in rows.items():
        if not isinstance(row, dict) or set(row) != {"skills", "algorithms", "question"}:
            raise ValueError(f"{key} 需要 skills、algorithms 和 question")
        for field in ("skills", "algorithms"):
            tags = row[field]
            if (not isinstance(tags, list) or not tags or not all(map(single_line, tags))
                    or len(set(tags)) != len(tags)):
                raise ValueError(f"{key} 的 {field} 必须是非空、无重复的名称列表")
        if not single_line(row["question"]):
            raise ValueError(f"{key} 缺少验收问题")
    return rows


def lc_identity(directory, readme):
    number, slug = directory.name.split("-", 1)
    heading = readme.read_text(encoding="utf-8").strip().split("\n", 1)[0]
    # Hand-written README and the upstream CLI's original first line.
    match = re.match(r"^(?:#+\s*|\[)(\d+)(?:[.、]|\])\s*(.*)", heading)
    if match and int(match[1]) != int(number):
        raise ValueError(f"题号与目录不符：{readme}")
    title = match[2].removesuffix(" is on the run...") if match else heading.lstrip("# ")
    return f"lc:{int(number)}", title or slug


def external_identity(directory, strict):
    meta = read_json(directory / "metadata.json")
    source = meta.get("source")
    if source != directory.parent.parent.name or meta.get("collection") != directory.parent.name:
        raise ValueError(f"外部来源或课程与目录不符：{directory}")
    namespace = "kama" if source == "kamacoder" else source
    number = str(meta.get("problem_id"))
    if (namespace == "lc" or not re.fullmatch(r"[a-z0-9_-]+", namespace)
            or not re.fullmatch(r"[1-9]\d*", number) or not single_line(meta.get("title"))):
        raise ValueError(f"外部题目标识或标题无效：{directory}")
    if strict:
        samples = directory / "samples"
        inputs = {p.stem for p in samples.glob("*.in") if p.is_file() and not p.is_symlink()}
        outputs = {p.stem for p in samples.glob("*.out") if p.is_file() and not p.is_symlink()}
        if (samples.is_symlink() or not inputs or inputs != outputs
                or meta.get("sample_count") != len(inputs) or meta.get("io_mode") != "stdin-stdout"):
            raise ValueError(f"样例配对、数量或输入输出协议错误：{directory}")
    return f"{namespace}:{number}", meta["title"]


def discover(root, *, strict=False):
    rows = mapping(root)
    problems = {}
    for pattern in ("problems/*", "external-problems/*/*/*"):
        for directory in sorted(root.glob(pattern)):
            if not directory.is_dir() or directory.name.startswith("."):
                continue
            if not re.fullmatch(r"[0-9]{4,}-[a-zA-Z0-9._-]+", directory.name):
                if strict or (directory / "metadata.json").exists():
                    raise ValueError(f"题目目录应为四位题号和短名：{directory}")
                continue
            readme = directory / "README.md"
            if directory.resolve() != directory or readme.is_symlink() or not readme.is_file():
                raise ValueError(f"目录或 README 不可用：{directory}")
            if pattern.startswith("problems/"):
                key, title = lc_identity(directory, readme)
                if strict and not (directory / "examples.txt").is_file():
                    raise ValueError(f"缺少官方样例：{directory}/examples.txt")
            else:
                key, title = external_identity(directory, strict)
            if key in problems:
                raise ValueError(f"题号重复：{key}，请合并到同一题目目录")
            row = rows.get(key, {})
            problems[key] = Problem(key, title, directory, tuple(row.get("skills", [])),
                                    tuple(row.get("algorithms", [])), row.get("question", ""))
    if strict:
        missing = sorted(problems.keys() - rows.keys())
        extra = sorted(rows.keys() - problems.keys())
        if missing or extra:
            raise ValueError(f"请核对 config/training.json，未分类 {missing}，找不到题目 {extra}")
    return problems


def resolve(root, problems, target):
    match = re.fullmatch(r"(?:([a-z0-9_-]+):)?([0-9]+)", target)
    if match:
        key = f"{match[1] or 'lc'}:{int(match[2])}"
        if key not in problems:
            raise ValueError(f"未找到 {key}。卡码网使用原站编号，如 kama:1076")
        return problems[key], None
    original = Path(target).absolute()
    path = original.resolve(strict=True)
    for problem in problems.values():
        if path.is_relative_to(problem.directory):
            # Resolve aliases above the workspace (e.g. macOS /tmp), not between problems.
            part = original
            while part != part.parent and part.resolve() != root:
                if part.is_symlink():
                    raise ValueError(f"请选择真实的题目路径：{target}")
                part = part.parent
            relative = path.relative_to(problem.directory)
            return problem, relative.parts[0] if relative.parts else None
    raise ValueError(f"路径不属于已识别的题目：{target}")


MARKER = "<!-- Generated by scripts/practice index -->"


def cell(text):
    return text.replace("|", r"\|")


def index_text(root, problems):
    def link(p):
        path = quote(str(p.directory.relative_to(root) / "README.md"))
        return f"[{p.key} · {cell(p.title)}]({path})"

    skills = sorted({tag for p in problems.values() for tag in p.skills})
    algorithms = sorted({tag for p in problems.values() for tag in p.algorithms})
    lines = [MARKER, "# 编程训练题库", "",
             f"共 {len(problems)} 道题，覆盖 {len(skills)} 个能力点和 {len(algorithms)} 种算法与设计方法。"
             "从能力点选题，或在[方法索引](#按算法和设计方法查找)中找同类题。", "",
             "同一题可以练多项能力。下方按首个能力点放置一次，其他关联可通过 "
             "`./scripts/practice list --skill 能力点` 查询。"
             "在 [训练配置](config/training.json) 中调整分类后，用 `./scripts/practice index` 更新本页。",
             "", " · ".join(f"[{name}](#{quote(name)})" for name in skills)]
    for skill in skills:
        lines.extend(["", f"## {skill}", "", "| 练习 | 算法或设计方法 | 做完能回答什么 |",
                      "| --- | --- | --- |"])
        for p in problems.values():
            if p.skills[0] == skill:
                lines.append(f"| {link(p)} | {cell('、'.join(p.algorithms))} | {cell(p.question)} |")
    lines.extend(["", "## 按算法和设计方法查找", "", "| 方法 | 相关题目 |", "| --- | --- |"])
    for algorithm in algorithms:
        related = "、".join(link(p) for p in problems.values() if algorithm in p.algorithms)
        lines.append(f"| {cell(algorithm)} | {related} |")
    return "\n".join(lines) + "\n"
