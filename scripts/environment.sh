#!/usr/bin/env bash

set -euo pipefail

if [[ $# -gt 1 ]]; then
	printf 'Usage: %s [report-directory]\n' "$0" >&2
	exit 2
fi

report_dir="${1:-reports/environment}"
mkdir -p "$report_dir"

status=0
commands=(
  pwd 'uname -sm' 'cc --version' 'clang --version' 'cmake --version' 'ctest --version' 'getconf PAGE_SIZE' 
  sw_vers 'xcrun --show-sdk-path'
)
{
	for command in "${commands[@]}"; do
    printf '$ %s\n' "$command"
    if $command; then
      code=0
    else
      code=$?
    fi
    printf 'Exit code: %s\n\n' "$code"
    if [[ "$code" -ne 0 ]]; then status=1; fi
  done
} > "$report_dir/environment.txt" 2>&1

cat "$report_dir/environment.txt"
exit "$status"

