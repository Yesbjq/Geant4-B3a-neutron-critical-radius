#!/usr/bin/env bash

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="$ROOT_DIR/build"
RESULT_DIR="$ROOT_DIR/run_time"
LOG_DIR="$ROOT_DIR/logs"
STATUS_FILE="$LOG_DIR/scan_11cm_to_11p5cm.status"
PID_FILE="$LOG_DIR/scan_11cm_to_11p5cm.pid"
CURRENT_FILE="$LOG_DIR/scan_11cm_to_11p5cm.current"
MASTER_LOG="$LOG_DIR/scan_11cm_to_11p5cm.log"

mkdir -p "$RESULT_DIR" "$LOG_DIR"

timestamp="$(date '+%F_%H%M%S')"
radius_tag="11p0"

if [[ -f "$CURRENT_FILE" ]]; then
  current_radius="$(tr -d '[:space:]' < "$CURRENT_FILE")"
  if [[ -n "$current_radius" ]]; then
    radius_tag="$current_radius"
  fi
fi

if [[ -f "$BUILD_DIR/neutron_population.root" ]]; then
  output_file="$RESULT_DIR/neutron_population_${radius_tag}cm_1000ns_1e6_nowendt_interrupted_partial_${timestamp}.root"
  mv -f "$BUILD_DIR/neutron_population.root" "$output_file"
  echo "[$(date '+%F %T')] cleaned stale partial output to $output_file" >> "$MASTER_LOG"
fi

printf 'interrupted:%s:stale_cleanup_%s\n' "$radius_tag" "$timestamp" > "$STATUS_FILE"
rm -f "$PID_FILE" "$CURRENT_FILE"

echo "cleaned"
