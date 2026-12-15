#!/usr/bin/env bash
# test.sh - Build the image and run the unit and integration tests
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="${PROJECT_ROOT}/.env"
TEST_DB="sis_test"

log() {
  echo "[test] $*"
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

check_database() {
  if [ -z "$(docker ps -q --filter "name=^${DB_CONTAINER}$")" ]; then
    log "database is not running, run ./scripts/start.sh first"
    exit 1
  fi
}

# Create the test database only if it does not exist yet
create_test_database() {
  local exists
  exists="$(docker exec "$DB_CONTAINER" psql -U "$POSTGRES_USER" -d "$POSTGRES_DB" -tAc \
    "SELECT 1 FROM pg_database WHERE datname='${TEST_DB}'")"
  if [ -z "$exists" ]; then
    docker exec "$DB_CONTAINER" psql -U "$POSTGRES_USER" -d "$POSTGRES_DB" -c \
      "CREATE DATABASE ${TEST_DB}" >/dev/null
    log "Created database ${TEST_DB}"
  else
    log "Database ${TEST_DB} already exists"
  fi
}

build_app_image() {
  log "Building image ${APP_IMAGE}:latest"
  docker build -t "${APP_IMAGE}:latest" "$PROJECT_ROOT"
  log "Built image ${APP_IMAGE}:latest"
}

run_unit_tests() {
  log "Running unit tests"
  if ! docker run --rm --entrypoint /app/build/unit_tests "${APP_IMAGE}:latest"; then
    log "Unit tests failed"
    exit 1
  fi
}

# Uses the separate test database, so real data is never touched
run_integration_tests() {
  log "Running integration tests on database ${TEST_DB}"
  if ! docker run --rm \
    --network "$NETWORK_NAME" \
    --env-file "$ENV_FILE" \
    -e POSTGRES_DB="$TEST_DB" \
    -e LOG_FILE=/tmp/sis_test.log \
    --entrypoint /app/build/integration_tests \
    "${APP_IMAGE}:latest"; then
    log "Integration tests failed"
    exit 1
  fi
}

main() {
  load_env
  check_database
  create_test_database
  build_app_image
  run_unit_tests
  run_integration_tests
  log "All tests passed"
}

main "$@"
