#!/usr/bin/env bash
# status.sh - Show the state of containers, network, volume and database
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="${PROJECT_ROOT}/.env"

log() {
  echo "[status] $*"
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

show_containers() {
  log "Containers:"
  docker ps -a \
    --filter "name=^${DB_CONTAINER}$" \
    --filter "name=^${APP_CONTAINER}$" \
    --format "table {{.Names}}\t{{.Image}}\t{{.Status}}"
}

show_network() {
  if docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
    log "Network ${NETWORK_NAME}: exists"
  else
    log "Network ${NETWORK_NAME}: not found"
  fi
}

show_volume() {
  if docker volume inspect "$VOLUME_NAME" >/dev/null 2>&1; then
    log "Volume ${VOLUME_NAME}: exists"
  else
    log "Volume ${VOLUME_NAME}: not found"
  fi
}

show_database() {
  if [ -n "$(docker ps -q --filter "name=^${DB_CONTAINER}$")" ]; then
    log "Database check:"
    # pg_isready may fail, but status.sh should still finish
    docker exec "$DB_CONTAINER" pg_isready -U "$POSTGRES_USER" -d "$POSTGRES_DB" || true
  else
    log "database container is not running"
  fi
}

main() {
  load_env
  show_containers
  show_network
  show_volume
  show_database
}

main "$@"
