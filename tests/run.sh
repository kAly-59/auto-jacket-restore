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
for case_id in 47 55 56 67 68 69 70 39 40 61; do
  AJR_DARNER_FIXTURE=1 timeout 20 "$runner" "$dll" "$case_id" >".build/logs/darner-$case_id.log" 2>&1 || { echo "FAIL Darner scenario $case_id"; exit 1; }
done
for profile in 2 3; do
  AJR_DARNER_FIXTURE="$profile" timeout 20 "$runner" "$dll" 44 >".build/logs/darner-reject-$profile.log" 2>&1 || { echo "FAIL Darner rejection $profile"; exit 1; }
done
echo 'PASS: 12 Darner-profile scenarios (active, companion, switch, startup, conflict, rollback, mixed and changed signatures); 88 total'

for case_id in 47 55 56 67 68 69 70 39 40 61; do
  AJR_LMB_FIXTURE=1 timeout 20 "$runner" "$dll" "$case_id" >".build/logs/lmb-$case_id.log" 2>&1 || { echo "FAIL LMB scenario $case_id"; exit 1; }
done
for profile in 2 3 4 5; do
  AJR_LMB_FIXTURE="$profile" timeout 20 "$runner" "$dll" 44 >".build/logs/lmb-reject-$profile.log" 2>&1 || { echo "FAIL LMB rejection $profile"; exit 1; }
done
echo 'PASS: 14 LMB scenarios (including 4 rejected profiles); 102 total'

for fixture in 1 2; do
  AJR_CONFLICT_FIXTURE="$fixture" timeout 20 "$runner" "$dll" 47 >".build/logs/conflict-$fixture.log" 2>&1 || { echo "FAIL conflict fixture $fixture"; exit 1; }
done
AJR_VARIANT_FIXTURE=1 timeout 20 "$runner" "$dll" 47 >.build/logs/variant.log 2>&1 || { echo 'FAIL variant verification'; exit 1; }
AJR_LATE_PROFILE_FIXTURE=1 timeout 20 "$runner" "$dll" 52 >.build/logs/late-profile.log 2>&1 || { echo 'FAIL late runtime recovery'; exit 1; }
echo 'PASS: 4 alpha scenarios (startup conflict, late conflict, wrong returned jacket pack, late runtime recovery); 106 total'
for case_id in 47 55; do
  AJR_VARIANT_FIXTURE=2 timeout 20 "$runner" "$dll" "$case_id" >".build/logs/nondefault-pack-$case_id.log" 2>&1 || { echo "FAIL nondefault saved pack $case_id"; exit 1; }
done
AJR_COMMON_FIXTURE=1 timeout 20 "$runner" "$dll" 44 >.build/logs/common-readonly.log 2>&1 || { echo 'FAIL common outfit read-only guard'; exit 1; }
echo 'PASS: 3 additional alpha scenarios (non-default pack both body variants, unknown runtime remains read-only); 109 total'

# Accessory reconstruction can temporarily invalidate an outfit without changing either protagonist.
# Run the same transition and identity guards on each previously verified runtime profile.
for runtime in original darner lmb; do
  case "$runtime" in
    original) profile_env=(AJR_DARNER_FIXTURE=0 AJR_LMB_FIXTURE=0);;
    darner) profile_env=(AJR_DARNER_FIXTURE=1 AJR_LMB_FIXTURE=0);;
    lmb) profile_env=(AJR_DARNER_FIXTURE=0 AJR_LMB_FIXTURE=1);;
  esac
  for role in 69 70; do
    for fixture in $(seq 1 10); do
      env "${profile_env[@]}" AJR_ACCESSORY_FIXTURE="$fixture" timeout 20 "$runner" "$dll" "$role" >".build/logs/accessory-$runtime-$role-$fixture.log" 2>&1 || { echo "FAIL accessory $runtime/$role/$fixture"; exit 1; }
    done
  done
  for role in 67 68; do
    env "${profile_env[@]}" AJR_ACCESSORY_FIXTURE=12 timeout 20 "$runner" "$dll" "$role" >".build/logs/accessory-dual-$runtime-$role.log" 2>&1 || { echo "FAIL dual accessory $runtime/$role"; exit 1; }
  done
  echo "PASS: 22 accessory instability/identity scenarios on $runtime profile"
done
echo 'PASS: 66 accessory regressions plus 109 previous scenarios; 175 total'

# Interrupted asset load: retries require the same protagonists, stable fresh outfit,
# compatible accessory-only change, and no prior accepted equip. Three jobs maximum.
for runtime in original darner lmb; do
  case "$runtime" in
    original) profile_env=(AJR_DARNER_FIXTURE=0 AJR_LMB_FIXTURE=0);;
    darner) profile_env=(AJR_DARNER_FIXTURE=1 AJR_LMB_FIXTURE=0);;
    lmb) profile_env=(AJR_DARNER_FIXTURE=0 AJR_LMB_FIXTURE=1);;
  esac
  for role in 69 70; do
    for fixture in $(seq 1 18); do
      env "${profile_env[@]}" AJR_RETRY_FIXTURE="$fixture" timeout 20 "$runner" "$dll" "$role" >".build/logs/retry-$runtime-$role-$fixture.log" 2>&1 || { echo "FAIL retry $runtime/$role/$fixture"; exit 1; }
    done
  done
  env "${profile_env[@]}" AJR_RETRY_FIXTURE=19 timeout 20 "$runner" "$dll" 67 >".build/logs/retry-dual-$runtime.log" 2>&1 || { echo "FAIL dual retry $runtime"; exit 1; }
  echo "PASS: 37 interrupted restoration scenarios on $runtime profile"
done
echo 'PASS: 111 interrupted restoration regressions plus 175 previous scenarios; 286 total'

# Durable armor-cycle memory across rapid re-equips, temporary non-observation,
# changed outfits/identity, explicit switches and both protagonists together.
for runtime in original darner lmb; do
  case "$runtime" in
    original) profile_env=(AJR_DARNER_FIXTURE=0 AJR_LMB_FIXTURE=0);;
    darner) profile_env=(AJR_DARNER_FIXTURE=1 AJR_LMB_FIXTURE=0);;
    lmb) profile_env=(AJR_DARNER_FIXTURE=0 AJR_LMB_FIXTURE=1);;
  esac
  for role in 47 55; do
    for fixture in 1 2 3 4 5 6 10; do
      env "${profile_env[@]}" AJR_RAPID_FIXTURE="$fixture" timeout 20 "$runner" "$dll" "$role" >".build/logs/rapid-$runtime-$role-$fixture.log" 2>&1 || { echo "FAIL rapid $runtime/$role/$fixture"; exit 1; }
    done
  done
  for role in 69 70; do
    for fixture in 7 8 9 12 13; do
      env "${profile_env[@]}" AJR_RAPID_FIXTURE="$fixture" timeout 20 "$runner" "$dll" "$role" >".build/logs/rapid-$runtime-$role-$fixture.log" 2>&1 || { echo "FAIL rapid $runtime/$role/$fixture"; exit 1; }
    done
  done
  env "${profile_env[@]}" AJR_RAPID_FIXTURE=11 timeout 20 "$runner" "$dll" 67 >".build/logs/rapid-dual-$runtime.log" 2>&1 || { echo "FAIL rapid dual $runtime"; exit 1; }
  echo "PASS: 25 durable wardrobe cycle scenarios on $runtime profile"
done
echo 'PASS: 75 wardrobe cycle regressions plus 286 previous scenarios; 361 total'

# An accepted equip is not evidence that the wardrobe entry persisted. Verify
# consecutive samples; retry a stable missing companion outer once, never a
# different outer, a changed core, or an unreadable snapshot at timeout.
for runtime in original darner lmb; do
  case "$runtime" in
    original) profile_env=(AJR_DARNER_FIXTURE=0 AJR_LMB_FIXTURE=0);;
    darner) profile_env=(AJR_DARNER_FIXTURE=1 AJR_LMB_FIXTURE=0);;
    lmb) profile_env=(AJR_DARNER_FIXTURE=0 AJR_LMB_FIXTURE=1);;
  esac
  for role in 69 70; do
    for fixture in $(seq 1 7); do
      env "${profile_env[@]}" AJR_OBSERVATION_FIXTURE="$fixture" timeout 20 "$runner" "$dll" "$role" >".build/logs/observation-$runtime-$role-$fixture.log" 2>&1 || { echo "FAIL observation $runtime/$role/$fixture"; exit 1; }
    done
  done
  echo "PASS: 14 stable observation scenarios on $runtime profile"
done
echo 'PASS: 42 stable observation regressions plus 361 previous scenarios; 403 total'
