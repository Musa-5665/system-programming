#!/usr/bin/env bash
# start.sh - Start the SIS environment (network, volume, database, app)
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

check_docker() {
  if ! command -v docker >/dev/null 2>&1; then
    log "ERROR: docker is not installed"
    exit 1
  fi
  if ! docker info >/dev/null 2>&1; then
    log "ERROR: cannot connect to the docker daemon (is docker running?)"
    exit 1
  fi
}

# Create the private bridge network if it does not exist
create_network() {
  if docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
    log "Network ${NETWORK_NAME} already exists"
  else
    docker network create "$NETWORK_NAME" >/dev/null
    log "Created network ${NETWORK_NAME}"
  fi
}

# Create the named volume for database data if it does not exist
create_volume() {
  if docker volume inspect "$VOLUME_NAME" >/dev/null 2>&1; then
    log "Volume ${VOLUME_NAME} already exists"
  else
    docker volume create "$VOLUME_NAME" >/dev/null
    log "Created volume ${VOLUME_NAME}"
  fi
}

# Start the PostgreSQL container (reuse it if it already exists)
start_database() {
  if [ -n "$(docker ps -q --filter "name=^${DB_CONTAINER}$")" ]; then
    log "Container ${DB_CONTAINER} is already running"
  elif [ -n "$(docker ps -aq --filter "name=^${DB_CONTAINER}$")" ]; then
    docker start "$DB_CONTAINER" >/dev/null
    log "Started existing container ${DB_CONTAINER}"
  else
    # No -p option: the database is only reachable inside the private network
    docker run -d \
      --name "$DB_CONTAINER" \
      --network "$NETWORK_NAME" \
      -v "${VOLUME_NAME}:/var/lib/postgresql" \
      -e POSTGRES_USER \
      -e POSTGRES_PASSWORD \
      -e POSTGRES_DB \
      "$POSTGRES_IMAGE" >/dev/null
    log "Created container ${DB_CONTAINER} (${POSTGRES_IMAGE})"
  fi
}

# Wait until PostgreSQL accepts connections (max 30 tries, 2 seconds apart)
wait_for_database() {
  local i
  for i in $(seq 1 30); do
    if docker exec "$DB_CONTAINER" pg_isready -U "$POSTGRES_USER" -d "$POSTGRES_DB" >/dev/null 2>&1; then
      log "Database is ready"
      return 0
    fi
    log "Waiting for database... (${i}/30)"
    sleep 2
  done

  log "ERROR: database did not become ready in time. Last logs:"
  docker logs --tail 20 "$DB_CONTAINER" || true
  exit 1
}

# Build the C++ application image (docker cache keeps this fast)
build_app_image() {
  log "Building image ${APP_IMAGE}:latest"
  docker build -t "${APP_IMAGE}:latest" "$PROJECT_ROOT"
  log "Built image ${APP_IMAGE}:latest"
}

# Run the application container once on the same network
run_app_container() {
  # Remove an old app container first so the name is free
  if docker container inspect "$APP_CONTAINER" >/dev/null 2>&1; then
    docker rm -f "$APP_CONTAINER" >/dev/null
    log "Removed old container ${APP_CONTAINER}"
  fi

  log "Running container ${APP_CONTAINER}"
  docker run --rm \
    --name "$APP_CONTAINER" \
    --network "$NETWORK_NAME" \
    --env-file "$ENV_FILE" \
    "${APP_IMAGE}:latest"
  log "Container ${APP_CONTAINER} finished"
}

main() {
  check_docker
  load_env
  log "Environment loaded (network=${NETWORK_NAME}, volume=${VOLUME_NAME})"

  create_network
  create_volume
  start_database
  wait_for_database
  build_app_image
  run_app_container
}

main "$@"
