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

# TODO (#7): wait until pg_isready succeeds (with a timeout)
# TODO (#7): build the C++ application image
# TODO (#7): run the application container on the same network

log "Database step finished"
