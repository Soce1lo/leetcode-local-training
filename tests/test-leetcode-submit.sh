#!/usr/bin/env bash

set -euo pipefail

TEST_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
WORKSPACE_ROOT="$(cd "$TEST_DIR/.." && pwd)"
FAKE_UPSTREAM="$TEST_DIR/fixtures/fake-leetcode"
SOURCE_FILE="$WORKSPACE_ROOT/problems/0350-intersection-of-two-arrays-ii/c/solution.c"
TEMP_ROOT="$(mktemp -d "${TMPDIR:-/tmp}/leetcode-submit-test.XXXXXX")"

cleanup() {
    [[ -n "$TEMP_ROOT" && -d "$TEMP_ROOT" ]] || return 0
    rm -rf -- "$TEMP_ROOT"
}
trap cleanup EXIT

fail() {
    printf 'FAIL: %s\n' "$*" >&2
    exit 1
}

run_fake_submit() {
    local state_code="$1"
    local cache_file="$2"
    local marker="$3"
    local output_file="$4"

    LEETCODE_CLI_BIN="$FAKE_UPSTREAM" \
        LEETCODE_STATE_CODE="$state_code" \
        FAKE_EXPECTED_SOURCE="$SOURCE_FILE" \
        FAKE_CACHE_FILE="$cache_file" \
        FAKE_MARKER="$marker" \
        "$WORKSPACE_ROOT/scripts/leetcode" submit 350 >"$output_file" 2>&1
}

state_code="$TEMP_ROOT/state/code"
cache_file="$state_code/350-intersection-of-two-arrays-ii.solution.c"
marker="$TEMP_ROOT/exact.marker"
output_file="$TEMP_ROOT/exact.out"
mkdir -p "$state_code"
printf 'stale cache\n' >"$cache_file"

run_fake_submit "$state_code" "$cache_file" "$marker" "$output_file"
[[ -f "$marker" ]] || fail "假上游未收到 exec"
cmp -s "$SOURCE_FILE" "$cache_file" || fail "缓存与正式源码不一致"
grep -Fq 'EXACT_MATCH: yes' "$output_file" || fail "缺少逐字节一致确认"
grep -Fq 'FAKE_EXEC_OK: 350' "$output_file" || fail "假上游未返回成功"
printf 'PASS 1/6: 提交快照与假上游缓存逐字节一致\n'

nonportable="$TEMP_ROOT/nonportable.c"
printf '#include "uthash.h"\n' >"$nonportable"
if "$WORKSPACE_ROOT/scripts/check-leetcode-c-compat" "$nonportable" >"$TEMP_ROOT/nonportable.out" 2>&1; then
    fail "本机头文件未被拒绝"
fi
grep -Fq '请把本地测试依赖放到 test.c' "$TEMP_ROOT/nonportable.out" ||
    fail "本机头文件错误提示不明确"
printf 'PASS 2/6: 本机头文件在提交前被拒绝\n'

empty_state="$TEMP_ROOT/empty-state/code"
empty_marker="$TEMP_ROOT/empty.marker"
mkdir -p "$empty_state"
if run_fake_submit "$empty_state" "$empty_state/350-missing.solution.c" "$empty_marker" \
    "$TEMP_ROOT/empty.out"; then
    fail "缺少缓存候选时仍执行了提交"
fi
[[ ! -e "$empty_marker" ]] || fail "缺少缓存候选时调用了假上游"
grep -Fq '实际找到 0 个' "$TEMP_ROOT/empty.out" || fail "缓存缺失提示不明确"
printf 'PASS 3/6: 缺少缓存候选时拒绝提交\n'

printf 'duplicate cache\n' >"$state_code/350-duplicate.solution.c"
duplicate_marker="$TEMP_ROOT/duplicate.marker"
if run_fake_submit "$state_code" "$cache_file" "$duplicate_marker" "$TEMP_ROOT/duplicate.out"; then
    fail "多个缓存候选时仍执行了提交"
fi
[[ ! -e "$duplicate_marker" ]] || fail "多个缓存候选时调用了假上游"
grep -Fq '需要唯一缓存文件' "$TEMP_ROOT/duplicate.out" || fail "缓存不唯一提示缺失"
printf 'PASS 4/6: 多个缓存候选时拒绝提交\n'

direct_marker="$TEMP_ROOT/direct.marker"
if LEETCODE_CLI_BIN="$FAKE_UPSTREAM" FAKE_MARKER="$direct_marker" \
    "$WORKSPACE_ROOT/scripts/leetcode" exec 350 >"$TEMP_ROOT/direct.out" 2>&1; then
    fail "直接 exec 未被拒绝"
fi
[[ ! -e "$direct_marker" ]] || fail "直接 exec 调用了假上游"
grep -Fq '禁止直接 exec' "$TEMP_ROOT/direct.out" || fail "直接 exec 提示缺失"
printf 'PASS 5/6: 兼容层直接 exec 被拒绝\n'

upstream_marker="$TEMP_ROOT/upstream.marker"
if LEETCODE_CLI_BIN="$FAKE_UPSTREAM" FAKE_MARKER="$upstream_marker" \
    "$WORKSPACE_ROOT/scripts/leetcode" upstream exec 350 >"$TEMP_ROOT/upstream.out" 2>&1; then
    fail "upstream exec 未被拒绝"
fi
[[ ! -e "$upstream_marker" ]] || fail "upstream exec 调用了假上游"
grep -Fq '禁止通过 upstream exec' "$TEMP_ROOT/upstream.out" || fail "upstream exec 提示缺失"
printf 'PASS 6/6: upstream exec 被拒绝\n'

printf '6/6 submit safety checks passed\n'
