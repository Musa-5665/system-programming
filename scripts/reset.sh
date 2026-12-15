#!/usr/bin/env bash
# reset.sh - Remove containers, network and the database volume (all data is deleted)
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="${PROJECT_ROOT}/.env"

log() {
  echo "[reset] $*"
}

cleanup() {
  local exit_code=$?
  if [ "$exit_code" -ne 0 ]; then
    log "ERROR: script failed with exit code ${exit_code}"
  fi
}
trap cleanup EXIT

load_env() {
  if [ ! -f "$ENV_FILE" ]; then
    log ".env not found. Run: cp .env.example .env"
    exit 1
  fi
  set -a
  # shellcheck disable=SC1090
  source "$ENV_FILE"
  set +a
}

remove_volume() {
  if docker volume inspect "$VOLUME_NAME" >/dev/null 2>&1; then
    docker volume rm "$VOLUME_NAME" >/dev/null
    log "Removed volume ${VOLUME_NAME}"
  else
    log "Volume ${VOLUME_NAME} not found, skipping"
  fi
}

main() {
  load_env
  log "WARNING: This removes containers, network and the database volume. All data will be deleted."
  "${SCRIPT_DIR}/stop.sh"
  remove_volume
  log "Done"
}

main "$@"
