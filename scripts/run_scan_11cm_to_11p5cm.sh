#!/usr/bin/env bash

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="$ROOT_DIR/build"
MACRO_DIR="$ROOT_DIR/scan_macros"
RESULT_DIR="$ROOT_DIR/run_time"
LOG_DIR="$ROOT_DIR/logs"
MASTER_LOG="$LOG_DIR/scan_11cm_to_11p5cm.log"
STATUS_FILE="$LOG_DIR/scan_11cm_to_11p5cm.status"
PID_FILE="$LOG_DIR/scan_11cm_to_11p5cm.pid"
CURRENT_RADIUS_FILE="$LOG_DIR/scan_11cm_to_11p5cm.current"

current_radius_tag="none"
final_state="uninitialized"

log() {
  echo "[$(date '+%F %T')] $*" >> "$MASTER_LOG"
}

set_status() {
  final_state="$1"
  printf '%s\n' "$1" > "$STATUS_FILE"
}

cleanup_runtime_files() {
  rm -f "$PID_FILE" "$CURRENT_RADIUS_FILE"
}

archive_partial_output() {
  local suffix="$1"

  if [[ "$current_radius_tag" == "none" ]]; then
    return
  fi

  if [[ ! -f "$BUILD_DIR/neutron_population.root" ]]; then
    return
  fi

  local partial_output="$RESULT_DIR/neutron_population_${current_radius_tag}cm_1000ns_1e6_nowendt_${suffix}.root"

  mv -f "$BUILD_DIR/neutron_population.root" "$partial_output"
  log "archived partial output for $current_radius_tag cm to $partial_output"
}

handle_interrupt() {
  local signal="$1"

  log "scan interrupted by $signal while running $current_radius_tag cm"
  set_status "interrupted:${current_radius_tag}:signal=$signal:pid=$$"
  archive_partial_output "interrupted_partial"
  cleanup_runtime_files
  exit 128
}

on_exit() {
  local exit_code=$?

  if [[ $exit_code -ne 0 && "$final_state" != interrupted:* && "$final_state" != failed:* && "$final_state" != completed ]]; then
    log "scan exited unexpectedly with code $exit_code while running $current_radius_tag cm"
    set_status "failed:${current_radius_tag}:exit=$exit_code:pid=$$"
    archive_partial_output "failed_exit${exit_code}_partial"
  fi

  cleanup_runtime_files
}

trap 'handle_interrupt HUP' HUP
trap 'handle_interrupt INT' INT
trap 'handle_interrupt TERM' TERM
trap on_exit EXIT

mkdir -p "$RESULT_DIR" "$LOG_DIR"

{
  echo "[$(date '+%F %T')] scan started"
  echo "root_dir=$ROOT_DIR"
  echo "build_dir=$BUILD_DIR"
  echo "macro_dir=$MACRO_DIR"
  echo "result_dir=$RESULT_DIR"
  echo "pid=$$"
} >> "$MASTER_LOG"

printf '%s\n' "$$" > "$PID_FILE"
set_status "running:none:pid=$$"

radii=(11p0 11p1 11p2 11p3 11p4 11p5)

for radius_tag in "${radii[@]}"; do
  current_radius_tag="$radius_tag"
  macro_file="$MACRO_DIR/run_scan_${radius_tag}cm.mac"
  output_file="$RESULT_DIR/neutron_population_${radius_tag}cm_1000ns_1e6_nowendt.root"
  run_log="$LOG_DIR/run_scan_${radius_tag}cm.log"

  if [[ -f "$output_file" ]]; then
    log "skipping $radius_tag cm because output already exists at $output_file"
    continue
  fi

  printf '%s\n' "$radius_tag" > "$CURRENT_RADIUS_FILE"
  set_status "running:${radius_tag}:pid=$$"

  {
    echo "[$(date '+%F %T')] starting $radius_tag cm"
    echo "macro=$macro_file"
    echo "output=$output_file"
    echo "run_log=$run_log"
  } >> "$MASTER_LOG"

  rm -f "$BUILD_DIR/neutron_population.root"

  set +e
  (
    cd "$BUILD_DIR"
    ./exampleB3a "$macro_file"
  ) > "$run_log" 2>&1
  run_exit_code=$?
  set -e

  if [[ $run_exit_code -ne 0 ]]; then
    log "exampleB3a failed for $radius_tag cm with exit code $run_exit_code"
    set_status "failed:${radius_tag}:exit=$run_exit_code:pid=$$"
    archive_partial_output "failed_exit${run_exit_code}_partial"
    exit "$run_exit_code"
  fi

  if [[ ! -f "$BUILD_DIR/neutron_population.root" ]]; then
    log "missing output for $radius_tag cm"
    set_status "failed:${radius_tag}:missing_output:pid=$$"
    exit 1
  fi

  mv "$BUILD_DIR/neutron_population.root" "$output_file"
  log "finished $radius_tag cm"
done

current_radius_tag="none"
set_status "completed:pid=$$"
log "scan completed"
