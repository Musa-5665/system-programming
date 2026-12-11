#!/usr/bin/env bash
# stop.sh - Stop and remove containers and network (volume is kept)
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="${PROJECT_ROOT}/.env"

log() {
  echo "[stop] $*"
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

remove_container() {
  local name="$1"
  if docker container inspect "$name" >/dev/null 2>&1; then
    docker rm -f "$name" >/dev/null
    log "Removed container ${name}"
  else
    log "Container ${name} not found, skipping"
  fi
}

remove_network() {
  if docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
    docker network rm "$NETWORK_NAME" >/dev/null
    log "Removed network ${NETWORK_NAME}"
  else
    log "Network ${NETWORK_NAME} not found, skipping"
  fi
}

main() {
  load_env
  remove_container "$APP_CONTAINER"
  remove_container "$DB_CONTAINER"
  remove_network
  log "Done (volume ${VOLUME_NAME} is kept)"
}

main "$@"
