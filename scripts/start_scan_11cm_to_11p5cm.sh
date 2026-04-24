#!/usr/bin/env bash

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
RUN_SCRIPT="$ROOT_DIR/scripts/run_scan_11cm_to_11p5cm.sh"
LOG_DIR="$ROOT_DIR/logs"
STATUS_FILE="$LOG_DIR/scan_11cm_to_11p5cm.status"
PID_FILE="$LOG_DIR/scan_11cm_to_11p5cm.pid"
NOHUP_LOG="$LOG_DIR/scan_11cm_to_11p5cm.nohup.log"

mkdir -p "$LOG_DIR"

if [[ -f "$PID_FILE" ]]; then
  existing_pid="$(tr -d '[:space:]' < "$PID_FILE")"
  if [[ -n "$existing_pid" ]] && kill -0 "$existing_pid" 2>/dev/null; then
    echo "scan already running with pid $existing_pid"
    exit 1
  fi
fi

if [[ -f "$STATUS_FILE" ]] && grep -q '^running:' "$STATUS_FILE"; then
  printf 'stale_start_blocked:found_running_status_without_live_pid\n' > "$STATUS_FILE"
fi

nohup setsid "$RUN_SCRIPT" > "$NOHUP_LOG" 2>&1 < /dev/null &
launcher_pid=$!

printf '%s\n' "$launcher_pid"
