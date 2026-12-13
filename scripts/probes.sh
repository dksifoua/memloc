#!/usr/bin/env bash

set -euo pipefail

if [[ $# -gt 2 ]]; then
	printf 'Usage: %s [preset] [report-directory]\n' "$0" >&2
	exit 2
fi

preset="${1:-debug}"
report_dir="${2:-reports/environment}"
mkdir -p "$report_dir"

status=0
{
	for probe in language checked; do
		printf '$ ./build/%s/probes/%s\n' "$preset" "$probe"
		if ./build/"$preset"/probes/"$probe"; then
			code=0
		else
			code=$?
		fi
		printf 'Exit code: %s\n\n' "$code"
		if [[ "$code" -ne 0 ]]; then status=1; fi
	done
} > "$report_dir/probes.txt" 2>&1

cat "$report_dir/probes.txt"
exit "$status"
