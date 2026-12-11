#!/usr/bin/env bash
# start.sh - Start the SIS environment (skeleton, completed in Week 2)
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="${PROJECT_ROOT}/.env"

log() {
  echo "[start] $*"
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

main() {
  load_env
  log "Environment loaded (network=${NETWORK_NAME}, volume=${VOLUME_NAME})"

  # TODO (Week 2): create network and volume (idempotent)
  # TODO (Week 2): start PostgreSQL container
  # TODO (Week 2): wait for database with pg_isready
  # TODO (Week 2): build C++ application image
  # TODO (Week 2): run application container on the same network
}

main "$@"
