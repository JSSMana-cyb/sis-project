#!/usr/bin/env bash
# stop.sh - stop and remove the SIS containers and the private network.
# The named volume is kept, so database data survives (use reset.sh to delete it).
# Safe to run many times: missing resources are skipped.
set -euo pipefail

# shellcheck source=scripts/common.sh
. "$(dirname "${BASH_SOURCE[0]}")/common.sh"

on_exit() {
    local status=$?
    if [ "$status" -ne 0 ]; then
        err "stop.sh failed (exit code: $status)"
    fi
}
trap on_exit EXIT

load_env

# 1) Application container
if container_exists "$APP_CONTAINER"; then
    docker rm -f "$APP_CONTAINER" >/dev/null
    log "Removed application container '$APP_CONTAINER'"
else
    log "Application container '$APP_CONTAINER' does not exist, skipping"
fi

# 2) Database container (stop gracefully first, data stays in the volume)
if container_exists "$DB_CONTAINER"; then
    docker stop "$DB_CONTAINER" >/dev/null
    docker rm "$DB_CONTAINER" >/dev/null
    log "Stopped and removed database container '$DB_CONTAINER'"
else
    log "Database container '$DB_CONTAINER' does not exist, skipping"
fi

# 3) Private network
if network_exists "$NETWORK_NAME"; then
    docker network rm "$NETWORK_NAME" >/dev/null
    log "Removed network '$NETWORK_NAME'"
else
    log "Network '$NETWORK_NAME' does not exist, skipping"
fi

log "Volume '$VOLUME_NAME' was kept (data is safe). Use reset.sh to delete it."
