#!/usr/bin/env bash
set -euo pipefail
ulimit -c 0
dll="${1:-dist/AutoJacketRestore.dll}"
runner="${2:-.build/mock_loader}"
mkdir -p .build/logs
for case_id in $(seq 0 56); do
  if ! timeout 20 "$runner" "$dll" "$case_id" >".build/logs/$case_id.log" 2>&1; then
    echo "FAIL scenario $case_id (see .build/logs/$case_id.log)" >&2
    exit 1
  fi
done
timeout 20 "$runner" "$dll" 47 400 >.build/logs/late-start.log 2>&1
echo 'PASS: 57 standard scenarios plus delayed player after 200 seconds (58/58)' 
