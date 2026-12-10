#!/usr/bin/env bash
# push.sh - build the application image and push it to Docker Hub.
# Usage: ./scripts/push.sh [version]
#   ./scripts/push.sh          -> pushes <repo>:latest
#   ./scripts/push.sh v1.0     -> pushes <repo>:v1.0 and <repo>:latest
# Log in once before using it: docker login -u <dockerhub-username>
set -euo pipefail

# shellcheck source=scripts/common.sh
. "$(dirname "${BASH_SOURCE[0]}")/common.sh"

on_exit() {
    local status=$?
    if [ "$status" -ne 0 ]; then
        err "push.sh failed (exit code: $status)"
        err "If the error says 'denied', run: docker login -u <dockerhub-username>"
    fi
}
trap on_exit EXIT

load_env

VERSION="${1:-}"
REPO="${APP_IMAGE%:*}"    # jsscyb/sis-project-app:latest -> jsscyb/sis-project-app

if [ -n "$VERSION" ] && ! [[ "$VERSION" =~ ^v[0-9]+\.[0-9]+(\.[0-9]+)?$ ]]; then
    err "Version must look like v1.0 or v1.0.1 (got '$VERSION')"
    exit 1
fi

log "Building image '$REPO:latest'..."
docker build -t "$REPO:latest" "$PROJECT_ROOT"

if [ -n "$VERSION" ]; then
    docker tag "$REPO:latest" "$REPO:$VERSION"
    log "Pushing '$REPO:$VERSION'..."
    docker push "$REPO:$VERSION"
fi

log "Pushing '$REPO:latest'..."
docker push "$REPO:latest"

log "Done: https://hub.docker.com/r/$REPO"
