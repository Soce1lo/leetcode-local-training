#!/usr/bin/env bash

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
WORKSPACE_ROOT="$(cd "$SCRIPT_DIR/.." && pwd)"

die() {
    printf '错误：%s\n' "$*" >&2
    exit 1
}

leetcode_upstream_path() {
    local upstream="${LEETCODE_CLI_BIN:-}"

    if [[ -z "$upstream" ]]; then
        command -v brew >/dev/null 2>&1 || die "找不到 Homebrew"
        upstream="$(brew --prefix)/bin/leetcode"
    fi
    [[ -x "$upstream" ]] || die "找不到上游 CLI；运行 brew install leetcode-cli"
    printf '%s\n' "$upstream"
}

toml_value_present() {
    local file="$1"
    local key="$2"
    local line=""
    local value=""

    [[ -f "$file" ]] || return 1
    line="$(sed -n "/^[[:space:]]*${key}[[:space:]]*=/ { p; q; }" "$file")"
    [[ -n "$line" ]] || return 1
    value="${line#*=}"
    value="$(printf '%s' "$value" | tr -d '[:space:]')"
    [[ -n "$value" && "$value" != '""' && "$value" != "''" ]]
}

leetcode_auth_source() {
    local config_file="${HOME}/.leetcode/leetcode.toml"
    local csrf_source=""
    local session_source=""

    if [[ -n "${LEETCODE_CSRF+x}" ]]; then
        [[ -n "$LEETCODE_CSRF" ]] && csrf_source="environment"
    elif toml_value_present "$config_file" csrf; then
        csrf_source="config"
    fi

    if [[ -n "${LEETCODE_SESSION+x}" ]]; then
        [[ -n "$LEETCODE_SESSION" ]] && session_source="environment"
    elif toml_value_present "$config_file" session; then
        session_source="config"
    fi

    if [[ -n "$csrf_source" && -n "$session_source" ]]; then
        if [[ "$csrf_source" == "$session_source" ]]; then
            printf '%s\n' "$csrf_source"
        else
            printf '%s\n' mixed
        fi
        return 0
    fi
    if [[ -n "$csrf_source" || -n "$session_source" ]]; then
        return 2
    fi
    return 1
}

validate_leetcode_auth_configuration() {
    local auth_status=0

    if leetcode_auth_source >/dev/null; then
        return 0
    else
        auth_status=$?
    fi
    if ((auth_status == 2)); then
        die "LeetCode 显式认证不完整；csrf 和 session 必须同时配置或同时留空"
    fi
    return 0
}

upstream_output_has_error() {
    local stdout_file="$1"
    local stderr_file="$2"
    local pattern='(^|[[:space:]])ChromeNotLogin([[:space:]]|$)|^CookieError$|Your leetcode cookies seems expired|Maybe you not login|^Reqwest\(|json from response parse failed|^Download .* failed|error sending request|connection error'

    LC_ALL=C grep -Eiq "$pattern" "$stdout_file" "$stderr_file"
}

run_leetcode_upstream_strict() {
    local upstream="$1"
    local stdout_file=""
    local stderr_file=""
    local rc=0
    shift

    stdout_file="$(mktemp "${TMPDIR:-/tmp}/leetcode-upstream-stdout.XXXXXX")"
    stderr_file="$(mktemp "${TMPDIR:-/tmp}/leetcode-upstream-stderr.XXXXXX")"

    "$upstream" "$@" >"$stdout_file" 2>"$stderr_file" || rc=$?
    if ((rc == 0)) && upstream_output_has_error "$stdout_file" "$stderr_file"; then
        rc=1
    fi

    if ((rc == 0)); then
        cat "$stdout_file"
        cat "$stderr_file" >&2
    else
        cat "$stdout_file" >&2
        cat "$stderr_file" >&2
    fi
    rm -f "$stdout_file" "$stderr_file"
    return "$rc"
}

resolve_problem() {
    local input="${1:-.}"
    local candidate=""
    local current=""
    local padded=""
    local problems_root=""
    local raw_id=""
    local matches=()

    if [[ "$input" =~ ^[0-9]+$ ]]; then
        raw_id=$((10#$input))
        printf -v padded '%04d' "$raw_id"
        shopt -s nullglob
        matches=("$WORKSPACE_ROOT/problems/$padded-"*)
        shopt -u nullglob
    elif [[ -e "$input" ]]; then
        current="$(cd "$(dirname "$input")" 2>/dev/null && pwd)/$(basename "$input")"
        [[ -d "$current" ]] || current="$(dirname "$current")"
        while [[ "$current" != "/" ]]; do
            if [[ "$(basename "$current")" =~ ^[0-9]{4}-.+ ]]; then
                matches=("$current")
                break
            fi
            current="$(dirname "$current")"
        done
    else
        shopt -s nullglob
        matches=("$WORKSPACE_ROOT/problems/"????-"$input")
        shopt -u nullglob
    fi

    ((${#matches[@]} > 0)) || die "找不到题目：$input"
    ((${#matches[@]} == 1)) || die "题目标识不唯一：$input"
    candidate="${matches[0]}"
    [[ -d "$candidate" ]] || die "题目目录不存在：$candidate"
    problems_root="$(cd "$WORKSPACE_ROOT/problems" && pwd -P)"
    candidate="$(cd "$candidate" && pwd -P)"
    [[ "$candidate" == "$problems_root/"* ]] || die "题目不属于 LeetCode problems/：$input"
    printf '%s\n' "$candidate"
}

uthash_include_dir() {
    local prefix=""
    command -v brew >/dev/null 2>&1 || die "未找到 Homebrew；请先安装 Homebrew"
    prefix="$(brew --prefix uthash 2>/dev/null)" || die "未安装 uthash；运行 brew install uthash"
    [[ -f "$prefix/include/uthash.h" ]] || die "找不到 uthash.h：$prefix/include"
    printf '%s\n' "$prefix/include"
}
