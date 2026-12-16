#!/usr/bin/env bash
# status.sh - show the status of the SIS containers, network and volume.
set -euo pipefail

# shellcheck source=scripts/common.sh
. "$(dirname "${BASH_SOURCE[0]}")/common.sh"

on_exit() {
    local status=$?
    if [ "$status" -ne 0 ]; then
        err "status.sh failed (exit code: $status)"
    fi
}
trap on_exit EXIT

load_env

echo "=== Containers ==="
for name in "$DB_CONTAINER" "$APP_CONTAINER"; do
    if container_exists "$name"; then
        docker container inspect -f \
            '{{.Name}}  state={{.State.Status}}  image={{.Config.Image}}' "$name" | sed 's#^/##'
    else
        echo "$name  state=not created"
    fi
done

echo
echo "=== Database readiness ==="
if container_running "$DB_CONTAINER" &&
    docker exec "$DB_CONTAINER" \
        pg_isready -h 127.0.0.1 -U "$POSTGRES_USER" -d "$POSTGRES_DB" >/dev/null 2>&1; then
    echo "PostgreSQL is accepting connections"
else
    echo "PostgreSQL is NOT ready"
fi

echo
echo "=== Network ==="
if network_exists "$NETWORK_NAME"; then
    echo "$NETWORK_NAME  exists, attached containers:" \
        "$(docker network inspect -f '{{range .Containers}}{{.Name}} {{end}}' "$NETWORK_NAME")"
else
    echo "$NETWORK_NAME  does not exist"
fi

echo
echo "=== Volume ==="
if volume_exists "$VOLUME_NAME"; then
    echo "$VOLUME_NAME  exists, mountpoint:" \
        "$(docker volume inspect -f '{{.Mountpoint}}' "$VOLUME_NAME")"
else
    echo "$VOLUME_NAME  does not exist"
fi
