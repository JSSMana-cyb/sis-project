#!/usr/bin/env bash
# start.sh - start the Student Information System (PostgreSQL + C++ app).
# Safe to run many times: existing resources are reused, not duplicated.
set -euo pipefail

# shellcheck source=scripts/common.sh
. "$(dirname "${BASH_SOURCE[0]}")/common.sh"

on_exit() {
    local status=$?
    if [ "$status" -ne 0 ]; then
        err "start.sh failed (exit code: $status)"
        if container_exists "${DB_CONTAINER:-sis-db}"; then
            err "Last database log lines:"
            docker logs --tail 10 "${DB_CONTAINER:-sis-db}" >&2 || true
        fi
    fi
}
trap on_exit EXIT

load_env

# 1) Private bridge network
if network_exists "$NETWORK_NAME"; then
    log "Network '$NETWORK_NAME' already exists"
else
    docker network create --driver bridge "$NETWORK_NAME" >/dev/null
    log "Created network '$NETWORK_NAME'"
fi

# 2) Named volume for the database files
if volume_exists "$VOLUME_NAME"; then
    log "Volume '$VOLUME_NAME' already exists"
else
    docker volume create "$VOLUME_NAME" >/dev/null
    log "Created volume '$VOLUME_NAME'"
fi

# 3) PostgreSQL container
if container_running "$DB_CONTAINER"; then
    log "Database container '$DB_CONTAINER' is already running"
elif container_exists "$DB_CONTAINER"; then
    docker start "$DB_CONTAINER" >/dev/null
    log "Started existing database container '$DB_CONTAINER'"
else
    docker run -d \
        --name "$DB_CONTAINER" \
        --network "$NETWORK_NAME" \
        -e POSTGRES_USER="$POSTGRES_USER" \
        -e POSTGRES_PASSWORD="$POSTGRES_PASSWORD" \
        -e POSTGRES_DB="$POSTGRES_DB" \
        -v "$VOLUME_NAME":/var/lib/postgresql \
        "$POSTGRES_IMAGE" >/dev/null
    log "Created database container '$DB_CONTAINER' ($POSTGRES_IMAGE)"
fi

# 4) Wait until PostgreSQL accepts TCP connections
log "Waiting for PostgreSQL to be ready (max ${DB_WAIT_SECONDS}s)..."
ready=0
waited=0
while [ "$waited" -lt "$DB_WAIT_SECONDS" ]; do
    if docker exec "$DB_CONTAINER" \
        pg_isready -h 127.0.0.1 -U "$POSTGRES_USER" -d "$POSTGRES_DB" >/dev/null 2>&1; then
        ready=1
        break
    fi
    sleep 1
    waited=$((waited + 1))
done
if [ "$ready" -ne 1 ]; then
    err "PostgreSQL was not ready after ${DB_WAIT_SECONDS}s"
    exit 1
fi
log "PostgreSQL is ready (waited ${waited}s)"

# 5) Build the C++ application image
log "Building application image '$APP_IMAGE'..."
docker build -t "$APP_IMAGE" "$PROJECT_ROOT"

# 6) Application container on the same network
#    It is recreated on every run so it always uses the newest image.
if container_exists "$APP_CONTAINER"; then
    docker rm -f "$APP_CONTAINER" >/dev/null
    log "Removed old application container '$APP_CONTAINER'"
fi
docker run -d \
    --name "$APP_CONTAINER" \
    --network "$NETWORK_NAME" \
    -e DB_HOST="$DB_CONTAINER" \
    -e DB_PORT=5432 \
    -e DB_NAME="$POSTGRES_DB" \
    -e DB_USER="$POSTGRES_USER" \
    -e DB_PASSWORD="$POSTGRES_PASSWORD" \
    --entrypoint sleep \
    "$APP_IMAGE" infinity >/dev/null
log "Started application container '$APP_CONTAINER'"

# 7) Quick check that the CLI runs inside the container
docker exec "$APP_CONTAINER" sis help >/dev/null
log "System is ready. Try: ./sis help"
