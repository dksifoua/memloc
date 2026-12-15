#!/usr/bin/env bash

set -euo pipefail

if [[ $# -gt 2 ]]; then
	printf 'Usage: %s [preset] [report-directory]\n' "$0" >&2
	exit 2
fi

preset="${1:-debug}"
report_dir="${2:-reports}"/validation/checked-arithmetic
mkdir -p "$report_dir"

status=0
{
  printf '$ ./build/%s/tests/memloc_checked_arithmetic\n' "$preset"
  if ./build/"$preset"/tests/memloc_checked_arithmetic; then
    code=0
  else
    code=$?
  fi
  printf 'Exit code: %s\n\n' "$code"
  if [[ "$code" -ne 0 ]]; then status=1; fi
} > "$report_dir/$preset.txt" 2>&1

cat "$report_dir/$preset.txt"
exit "$status"
