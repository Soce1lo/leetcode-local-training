#!/usr/bin/env bash

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
WORKSPACE_ROOT="$(cd "$SCRIPT_DIR/.." && pwd)"

die() {
    printf '错误：%s\n' "$*" >&2
    exit 1
}

resolve_problem() {
    local input="${1:-.}"
    local candidate=""
    local current=""
    local padded=""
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
    printf '%s\n' "$candidate"
}

uthash_include_dir() {
    local prefix=""
    command -v brew >/dev/null 2>&1 || die "未找到 Homebrew；请先安装 Homebrew"
    prefix="$(brew --prefix uthash 2>/dev/null)" || die "未安装 uthash；运行 brew install uthash"
    [[ -f "$prefix/include/uthash.h" ]] || die "找不到 uthash.h：$prefix/include"
    printf '%s\n' "$prefix/include"
}
