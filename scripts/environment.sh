#!/usr/bin/env bash

set -euo pipefail

if [[ $# -gt 1 ]]; then
	printf 'Usage: %s [report-directory]\n' "$0" >&2
	exit 2
fi

report_dir="${1:-reports}"/environment
mkdir -p "$report_dir"

commands=(
  pwd 'uname -sm' 'cc --version' 'clang --version' 'cmake --version' 'ctest --version' 'getconf PAGE_SIZE' 
)
case "$(uname -s)" in
  Darwin)
    commands+=(sw_vers 'xcrun --show-sdk-path')
    ;;
  Linux)
    commands+=('cat /etc/os-release')
    ;;
  *)
    printf 'Unsupported operating system: %s\n' "$(uname -s)" >&2
    exit 1
    ;;
esac

status=0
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

