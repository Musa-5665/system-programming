#!/usr/bin/env bash
# push.sh - Build the app image, tag it and push it to Docker Hub
# Usage: ./scripts/push.sh v0.1
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="${PROJECT_ROOT}/.env"

# version tag from the first argument, default is v0.1
TAG="${1:-v0.1}"

log() {
  echo "[push] $*"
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

check_user() {
  local user="${DOCKERHUB_USER:-}"
  if [ -z "$user" ] || [ "$user" = "your_dockerhub_username" ]; then
    log "DOCKERHUB_USER is not set. Please set it in .env"
    exit 1
  fi
}

build_image() {
  log "Building image ${APP_IMAGE}:latest"
  docker build -t "${APP_IMAGE}:latest" "$PROJECT_ROOT"
}

tag_image() {
  log "Tagging image"
  docker tag "${APP_IMAGE}:latest" "${DOCKERHUB_USER}/${APP_IMAGE}:${TAG}"
  docker tag "${APP_IMAGE}:latest" "${DOCKERHUB_USER}/${APP_IMAGE}:latest"
}

push_one() {
  local image="$1"
  log "Pushing ${image}"
  if ! docker push "$image"; then
    log "Push failed. Are you logged in? run: docker login"
    exit 1
  fi
}

main() {
  load_env
  check_user
  build_image
  tag_image
  push_one "${DOCKERHUB_USER}/${APP_IMAGE}:${TAG}"
  push_one "${DOCKERHUB_USER}/${APP_IMAGE}:latest"
  log "Done. Pushed images:"
  log "  ${DOCKERHUB_USER}/${APP_IMAGE}:${TAG}"
  log "  ${DOCKERHUB_USER}/${APP_IMAGE}:latest"
}

main "$@"
