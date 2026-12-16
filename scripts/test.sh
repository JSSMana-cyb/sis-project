#!/usr/bin/env bash
# test.sh - build and run the unit and integration tests inside Docker.
# Integration tests use the running PostgreSQL container (run start.sh first).
# Without a running database only the unit tests run.
set -euo pipefail

# shellcheck source=scripts/common.sh
. "$(dirname "${BASH_SOURCE[0]}")/common.sh"

on_exit() {
    local status=$?
    if [ "$status" -ne 0 ]; then
        err "test.sh failed (exit code: $status)"
    fi
}
trap on_exit EXIT

load_env

TEST_IMAGE="sis-project-app:test"

log "Building test image '$TEST_IMAGE'..."
docker build --target test -t "$TEST_IMAGE" "$PROJECT_ROOT"

if container_running "$DB_CONTAINER"; then
    log "Running unit and integration tests (database: $DB_CONTAINER)..."
    docker run --rm \
        --network "$NETWORK_NAME" \
        -e DB_HOST="$DB_CONTAINER" \
        -e DB_PORT=5432 \
        -e DB_NAME="$POSTGRES_DB" \
        -e DB_USER="$POSTGRES_USER" \
        -e DB_PASSWORD="$POSTGRES_PASSWORD" \
        "$TEST_IMAGE"
else
    log "Database is not running: only unit tests will run (start.sh enables integration tests)"
    docker run --rm "$TEST_IMAGE"
fi

log "All tests passed"
