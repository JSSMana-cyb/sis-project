#!/usr/bin/env bash
# reset.sh - remove everything: containers, network AND the data volume.
# All student records are deleted. Asks for confirmation unless --yes is given.
# Usage: ./scripts/reset.sh [--yes]
set -euo pipefail

# shellcheck source=scripts/common.sh
. "$(dirname "${BASH_SOURCE[0]}")/common.sh"

on_exit() {
    local status=$?
    if [ "$status" -ne 0 ]; then
        err "reset.sh failed (exit code: $status)"
    fi
}
trap on_exit EXIT

load_env

if [ "${1:-}" != "--yes" ] && [ "${1:-}" != "-y" ]; then
    if [ ! -t 0 ]; then
        err "No terminal to ask for confirmation. Run: ./scripts/reset.sh --yes"
        exit 1
    fi
    read -r -p "This deletes ALL student data in volume '$VOLUME_NAME'. Continue? [y/N] " answer
    case "$answer" in
        y | Y | yes | YES) ;;
        *)
            log "Reset cancelled, nothing was changed"
            exit 0
            ;;
    esac
fi

# 1) Containers and network (same steps as stop.sh)
"$SCRIPT_DIR/stop.sh"

# 2) Data volume
if volume_exists "$VOLUME_NAME"; then
    docker volume rm "$VOLUME_NAME" >/dev/null
    log "Removed volume '$VOLUME_NAME' (all data deleted)"
else
    log "Volume '$VOLUME_NAME' does not exist, skipping"
fi

log "Reset complete. Run ./scripts/start.sh for a fresh system."
