#!/usr/bin/env bash

set -euo pipefail

EXTERNAL_SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
EXTERNAL_WORKSPACE_ROOT="$(cd "$EXTERNAL_SCRIPT_DIR/.." && pwd)"
EXTERNAL_PROBLEMS_ROOT="$EXTERNAL_WORKSPACE_ROOT/external-problems"

external_die() {
    printf '错误：%s\n' "$*" >&2
    exit 1
}

resolve_external_problem() {
    local input="${1:-}"
    local current=""
    local candidate=""

    [[ -n "$input" ]] || external_die "请指定 external-problems 下的题目目录或题目内文件"
    [[ -d "$EXTERNAL_PROBLEMS_ROOT" ]] || external_die "缺少外部题目根目录：$EXTERNAL_PROBLEMS_ROOT"

    if [[ -e "$input" ]]; then
        if [[ "$input" == /* ]]; then
            current="$input"
        else
            current="$PWD/$input"
        fi
    elif [[ -e "$EXTERNAL_PROBLEMS_ROOT/$input" ]]; then
        current="$EXTERNAL_PROBLEMS_ROOT/$input"
    else
        external_die "找不到外部题目：$input"
    fi

    [[ -d "$current" ]] || current="$(dirname "$current")"
    current="$(cd "$current" 2>/dev/null && pwd -P)" || external_die "无法解析路径：$input"

    while [[ "$current" == "$EXTERNAL_PROBLEMS_ROOT" || "$current" == "$EXTERNAL_PROBLEMS_ROOT/"* ]]; do
        if [[ -f "$current/metadata.json" && -d "$current/samples" ]]; then
            candidate="$current"
            break
        fi
        [[ "$current" != "$EXTERNAL_PROBLEMS_ROOT" ]] || break
        current="$(dirname "$current")"
    done

    [[ -n "$candidate" ]] || external_die "路径不属于有效外部题目：$input"
    printf '%s\n' "$candidate"
}
