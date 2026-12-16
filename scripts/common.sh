#!/usr/bin/env bash
# common.sh - shared settings and helper functions for the SIS scripts.
# This file is sourced by the other scripts, it is not run on its own.

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(cd "$SCRIPT_DIR/.." && pwd)"
ENV_FILE="$PROJECT_ROOT/.env"

log() { printf '[%s] %s\n' "$(date '+%H:%M:%S')" "$*"; }
err() { printf '[%s] ERROR: %s\n' "$(date '+%H:%M:%S')" "$*" >&2; }

# Stop early with a clear message when the Docker daemon is not reachable
require_docker() {
    if ! docker info >/dev/null 2>&1; then
        err "Docker daemon is not running. Start it with: sudo systemctl start docker"
        return 1
    fi
}

# Load variables from .env (create it from .env.example on first run)
load_env() {
    require_docker
    if [ ! -f "$ENV_FILE" ]; then
        if [ -f "$PROJECT_ROOT/.env.example" ]; then
            cp "$PROJECT_ROOT/.env.example" "$ENV_FILE"
            log ".env not found, created it from .env.example"
        else
            err ".env and .env.example are both missing"
            return 1
        fi
    fi

    set -a
    # shellcheck source=/dev/null
    . "$ENV_FILE"
    set +a

    # Defaults, used when a value is missing from .env
    : "${NETWORK_NAME:=sis-net}"
    : "${VOLUME_NAME:=sis-pgdata}"
    : "${DB_CONTAINER:=sis-db}"
    : "${APP_CONTAINER:=sis-app}"
    : "${POSTGRES_IMAGE:=postgres:latest}"
    : "${APP_IMAGE:=sis-project-app:latest}"
    : "${POSTGRES_USER:=sis_user}"
    : "${POSTGRES_PASSWORD:?POSTGRES_PASSWORD must be set in .env}"
    : "${POSTGRES_DB:=sis_db}"
    : "${DB_WAIT_SECONDS:=60}"
}

network_exists()    { docker network inspect "$1" >/dev/null 2>&1; }
volume_exists()     { docker volume inspect "$1" >/dev/null 2>&1; }
container_exists()  { docker container inspect "$1" >/dev/null 2>&1; }
container_running() {
    [ "$(docker container inspect -f '{{.State.Running}}' "$1" 2>/dev/null)" = "true" ]
}
