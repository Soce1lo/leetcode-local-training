#!/usr/bin/env bash

set -euo pipefail

TEST_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
WORKSPACE_ROOT="$(cd "$TEST_DIR/.." && pwd)"
TEMP_ROOT="$(mktemp -d "${TMPDIR:-/tmp}/leetcode-languages-test.XXXXXX")"
trap 'rm -rf -- "$TEMP_ROOT"' EXIT

fail() {
    printf 'FAIL: %s\n' "$*" >&2
    exit 1
}

copy="$TEMP_ROOT/workspace"
mkdir -p "$copy/scripts" "$copy/problems" "$TEMP_ROOT/cache" "$TEMP_ROOT/tmp"
cp "$WORKSPACE_ROOT/scripts/"{leetcode,common.sh,check-leetcode-c-compat} "$copy/scripts/"

export LEETCODE_CLI_BIN="$TEMP_ROOT/fake-leetcode"
export LEETCODE_STATE_CODE="$TEMP_ROOT/cache"
# 显式留空使认证检查不读取真实账户配置。
export LEETCODE_CSRF='' LEETCODE_SESSION=''
export TMPDIR="$TEMP_ROOT/tmp"
export FAKE_LOG="$TEMP_ROOT/calls"
export FAKE_GATE_LOG="$TEMP_ROOT/gates"
export FAKE_SLUG='sample-problem' FAKE_TITLE='Sample Problem' FAKE_MODE='normal'
export FAKE_EXPECTED_C="$copy/problems/0042-sample-problem/c/solution.c"

cat > "$LEETCODE_CLI_BIN" <<'UPSTREAM'
#!/usr/bin/env bash
set -euo pipefail

printf '%s\n' "$*" >>"$FAKE_LOG"
case "$1" in
    pick)
        [[ $# == 2 ]] || exit 2
        case "$FAKE_MODE" in
            auth-error) printf 'ChromeNotLogin\n'; exit 0 ;;
            bad-id) printf '[%s] %s is on the run...\n' 43 "$FAKE_TITLE"; exit 0 ;;
            no-description) printf '[%s] %s is on the run...\n' "$2" "$FAKE_TITLE"; exit 0 ;;
            bad-title) printf '[%s]   is on the run...\n' "$2"; exit 0 ;;
        esac
        printf '[%s] %s is on the run...\n\nExample description\n' "$2" "$FAKE_TITLE"
        ;;
    edit)
        [[ $# == 4 && "$2" == --lang ]] || exit 2
        case "$3" in
            c|cpp) extension="$3" ;;
            rust) extension=rs ;;
            *) exit 2 ;;
        esac
        if [[ "$FAKE_MODE" == unsupported ]]; then
            printf "This question doesn't support %s, please try another\n" "$3" >&2
            exit 0
        fi
        mkdir -p "$LEETCODE_STATE_CODE"
        base="$LEETCODE_STATE_CODE/$4-$FAKE_SLUG.solution"
        printf 'generated template %s\n' "$3" >"$base.$extension"
        printf 'generated examples %s\n' "$3" >"$base.tests.dat"
        ;;
    exec)
        [[ $# == 2 && "$2" == 42 ]] || exit 2
        cmp -s "$FAKE_EXPECTED_C" "$LEETCODE_STATE_CODE/$2-$FAKE_SLUG.solution.c"
        printf 'FAKE_EXEC_OK\n'
        ;;
    *) exit 2 ;;
esac
UPSTREAM

cat > "$copy/scripts/test-c" <<'LOCAL_GATE'
#!/usr/bin/env bash
set -euo pipefail
printf '%s\n' "$*" >>"$FAKE_GATE_LOG"
LOCAL_GATE
chmod +x "$LEETCODE_CLI_BIN" "$copy/scripts/test-c"

cd "$copy"
cli="$copy/scripts/leetcode"
problem='problems/0042-sample-problem'
output="$TEMP_ROOT/output"

reject() {
    local expected="$1"
    shift
    if "$cli" "$@" >"$output" 2>&1; then
        fail "命令意外成功：$*"
    fi
    grep -Fq -- "$expected" "$output" || { cat "$output" >&2; fail "拒绝原因不符：$*"; }
}

"$cli" show 0042 >"$output"
grep -Fxq 'edit --lang c 42' "$FAKE_LOG" || fail '默认语言不再是 C'
[[ -s "$problem/README.md" && -s "$problem/c/solution.c" && -s "$problem/examples.txt" ]] || fail '默认导入未生成题面、C 模板和样例'
printf 'PASS 1/9: 默认 C 导入兼容\n'

printf 'authored readme\n' >"$problem/README.md"
printf 'int solution(void) { return 0; }\n' >"$problem/c/solution.c"
printf 'authored examples\n' >"$problem/examples.txt"
"$cli" show 42 --lang cpp >"$output"
"$cli" show 42 --lang rust >"$output"
grep -Fxq 'edit --lang cpp 42' "$FAKE_LOG" || fail '未请求 C++ 模板'
grep -Fxq 'edit --lang rust 42' "$FAKE_LOG" || fail '未请求 Rust 模板'
grep -Fxq 'generated template cpp' "$problem/cpp/solution.cpp" || fail 'C++ 模板写入位置错误'
grep -Fxq 'generated template rust' "$problem/rust/solution.rs" || fail 'Rust 模板写入位置错误'
grep -Fq './scripts/practice show lc:42' "$output" || fail '缺少查看本地练习的提示'
printf 'authored cpp\n' >"$problem/cpp/solution.cpp"
printf 'authored rust\n' >"$problem/rust/solution.rs"
"$cli" show 42 --lang cpp >/dev/null
"$cli" show 42 --lang rust >/dev/null
"$cli" show 42 >/dev/null
grep -Fxq 'authored readme' "$problem/README.md" || fail 'README 被覆盖'
grep -Fxq 'int solution(void) { return 0; }' "$problem/c/solution.c" || fail 'C 解答被覆盖'
grep -Fxq 'authored cpp' "$problem/cpp/solution.cpp" || fail 'C++ 解答被覆盖'
grep -Fxq 'authored rust' "$problem/rust/solution.rs" || fail 'Rust 解答被覆盖'
grep -Fxq 'authored examples' "$problem/examples.txt" || fail '共享样例被覆盖'
printf 'PASS 2/9: C++ 和 Rust 共用题目目录并保留已有文件\n'

: >"$FAKE_LOG"
reject '不支持的题目语言' show 42 --lang java
reject '用法' show 42 --lang
reject '用法' show 42 --lang rust extra
[[ ! -s "$FAKE_LOG" ]] || fail '非法参数触发了上游'
FAKE_MODE=auth-error reject '上游 pick 失败' show 42 --lang rust
FAKE_MODE=bad-id reject '题号与请求的 42 不符' show 42 --lang rust
FAKE_MODE=no-description reject '没有返回题面正文' show 42 --lang rust
FAKE_MODE=bad-title reject '有效标题' show 42 --lang rust
FAKE_MODE=unsupported reject '上游不支持' show 42 --lang rust
printf 'PASS 3/9: 拒绝无效参数、错误题面、认证失败与上游不支持\n'

FAKE_SLUG=other-problem reject '未生成唯一' show 42 --lang rust
rm -- "$LEETCODE_STATE_CODE/42-sample-problem.solution.rs"
FAKE_SLUG=other-problem reject '缓存 slug 与已有题目目录不符' show 42 --lang rust
[[ ! -e problems/0042-other-problem ]] || fail '重复创建同题目录'
FAKE_TITLE='Sample Problem https://leetcode.com/problems/expected-slug/' reject '原题链接不符' show 44 --lang rust
[[ ! -e problems/0044-sample-problem ]] || fail '缓存与题面链接不一致却写入题目'
mkdir -p problems/0045-outside-path "$TEMP_ROOT/outside"
ln -s "$TEMP_ROOT/outside" problems/0045-outside-path/rust
FAKE_SLUG=outside-path reject '不允许使用符号链接' show 45 --lang rust
[[ ! -e "$TEMP_ROOT/outside/solution.rs" ]] || fail '沿符号链接写出了题目目录'
printf 'PASS 4/9: 拒绝歧义缓存、题目 slug 冲突与越界导入\n'

: >"$FAKE_LOG"
reject '只支持提交 C' submit "$problem/cpp/solution.cpp"
reject '只支持提交 C' submit "$problem/rust"
reject '题目包含多种语言' submit 42
reject '题目包含多种语言' submit sample-problem
reject '题目包含多种语言' submit "$problem"
reject '题目包含多种语言' submit "$problem/c"
(cd "$problem/rust"; reject '只支持提交 C' submit)
(cd "$problem"; reject '题目包含多种语言' submit)
reject '用法' submit 42 --lang rust
reject '找不到题目' submit lc:42
mkdir -p "$problem/c/0043-not-a-problem"
reject '直接题目目录' submit "$problem/c/0043-not-a-problem"
[[ ! -s "$FAKE_LOG" && ! -e "$FAKE_GATE_LOG" ]] || fail '非法提交执行了上游或本地门禁'
printf 'PASS 5/9: 多语言题目的隐式路径和非 C 路径拒绝提交\n'

mv "$LEETCODE_STATE_CODE/42-sample-problem.solution.c" "$LEETCODE_STATE_CODE/42-wrong-cache.solution.c"
reject 'C 缓存与题目目录不符' submit "$problem/c/solution.c"
[[ ! -s "$FAKE_LOG" && ! -e "$FAKE_GATE_LOG" ]] || fail '缓存不一致仍触发了提交'
mv "$LEETCODE_STATE_CODE/42-wrong-cache.solution.c" "$LEETCODE_STATE_CODE/42-sample-problem.solution.c"
"$cli" submit "$problem/c/solution.c" >"$output"
grep -Fq 'EXACT_MATCH: yes' "$output" || fail '缺少逐字节确认'
grep -Fxq 'FAKE_EXEC_OK' "$output" || fail '显式 C 提交未通过假上游'
grep -Fq -- '--sanitize' "$FAKE_GATE_LOG" || fail '未调用 Sanitizer 门禁'
[[ "$(wc -l <"$FAKE_GATE_LOG" | tr -d ' ')" == 2 ]] || fail '未分别调用普通与 Sanitizer 门禁'
printf 'PASS 6/9: 显式 C 提交核对 slug 并执行原提交门禁\n'

rm -- "$problem/cpp/solution.cpp" "$problem/rust/solution.rs"
"$cli" submit 42 >"$output"
grep -Fxq 'FAKE_EXEC_OK' "$output" || fail '单一 C 题号提交失效'
(cd "$problem/c"; "$cli" submit >"$output")
grep -Fxq 'FAKE_EXEC_OK' "$output" || fail '单一 C 题目目录内的隐式提交失效'
printf 'PASS 7/9: 单一 C 保留题号和当前目录提交\n'

: >"$FAKE_LOG"
cache_base="$LEETCODE_STATE_CODE/49-cache-guard.solution"
for extension in cpp tests.dat; do
    cache_entry="$cache_base.$extension"
    protected_file="$copy/$problem/examples.txt"
    if [[ "$extension" == cpp ]]; then
        protected_file="$FAKE_EXPECTED_C"
    fi
    for link_kind in soft hard; do
        if [[ "$link_kind" == soft ]]; then
            ln -s "$protected_file" "$cache_entry"
        else
            ln "$protected_file" "$cache_entry"
        fi
        FAKE_SLUG=cache-guard reject '独立的普通文件' show 49 --lang cpp
        rm -- "$cache_entry"
    done
    mkdir "$cache_entry"
    FAKE_SLUG=cache-guard reject '独立的普通文件' show 49 --lang cpp
    rmdir "$cache_entry"
done
ln -s "$LEETCODE_STATE_CODE" "$TEMP_ROOT/linked-cache"
LEETCODE_STATE_CODE="$TEMP_ROOT/linked-cache/" reject '缓存目录不允许使用符号链接' show 49 --lang cpp
LEETCODE_STATE_CODE="$TEMP_ROOT/linked-cache/absent/code" reject '缓存目录不允许使用符号链接' show 49 --lang cpp
printf 'ordinary file\n' >"$TEMP_ROOT/cache-file"
LEETCODE_STATE_CODE="$TEMP_ROOT/cache-file/code" reject '缓存目录不是目录' show 49 --lang cpp
if grep -q '^edit ' "$FAKE_LOG"; then
    fail '不安全的缓存路径触发了 edit'
fi
grep -Fxq 'authored examples' "$problem/examples.txt" || fail '共享样例被缓存写入覆盖'
grep -Fxq 'int solution(void) { return 0; }' "$problem/c/solution.c" || fail 'C 解答被缓存写入覆盖'
[[ ! -e problems/0049-cache-guard ]] || fail '非法缓存导入写入了题目目录'
LEETCODE_STATE_CODE="$TEMP_ROOT/new-cache/code" FAKE_SLUG=clean-cache "$cli" show 50 --lang rust >"$output"
[[ -s problems/0050-clean-cache/rust/solution.rs ]] || fail '未创建的正常缓存目录导入失败'
printf 'PASS 8/9: 调用 edit 前拒绝缓存链接和非普通文件，正常新缓存仍能导入\n'

: >"$FAKE_LOG"
: >"$FAKE_GATE_LOG"
alias_dir='problems/0046-redirect'
ln -s '0042-sample-problem' "$alias_dir"
reject '请求题号不符' submit 0046
reject '请求 slug 不符' submit redirect
reject '不允许使用符号链接' submit "$alias_dir/"
reject '不允许使用符号链接' submit "$alias_dir/c/solution.c"
(cd "$alias_dir"; reject '不允许使用符号链接' submit)
[[ ! -s "$FAKE_LOG" && ! -s "$FAKE_GATE_LOG" ]] || fail '软链接题目触发了上游或本地门禁'
printf 'PASS 9/9: 题号、slug、显式文件和当前目录均拒绝重定向提交\n'
