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
for case_id in 57 58 59 60 62 63 64 65 66 67 68; do
  if ! timeout 20 "$runner" "$dll" "$case_id" >".build/logs/partner-$case_id.log" 2>&1; then
    echo "FAIL partner probe scenario $case_id" >&2
    exit 1
  fi
done
echo 'PASS: eleven partner scenarios (male/female restore, switch, invalid identity, unstable outfit, missing proxy, no jacket, simultaneous and staggered armor removal)'
timeout 20 "$runner" "$dll" 61 >.build/logs/bridge-transient.log 2>&1
echo 'PASS: transient startup signature mismatch recovered after stable player (70 existing scenarios)'

for case_id in 69 70 71 72 73 74; do
  if ! timeout 20 "$runner" "$dll" "$case_id" >".build/logs/auto-$case_id.log" 2>&1; then
    echo "FAIL automatic protagonist scenario $case_id" >&2
    exit 1
  fi
done
echo 'PASS: six automatic identity scenarios (both directions, NPC, duplicate, changed model, unknown active; 76 total)'
