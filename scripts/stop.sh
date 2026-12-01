#!/usr/bin/env bash
# stop.sh - stop and remove the Student Information System containers
# Skeleton: the real steps are implemented in Week 2.
set -euo pipefail

on_exit() {
    local status=$?
    if [ "$status" -ne 0 ]; then
        echo "stop.sh failed (exit code: $status)" >&2
    fi
}
trap on_exit EXIT

echo "stop.sh: skeleton only, implementation comes in Week 2"

# TODO (Week 2): load variables from .env
# TODO (Week 2): stop and remove the application container if it exists
# TODO (Week 2): stop and remove the PostgreSQL container if it exists
# TODO (Week 2): remove the private network if it exists (keep the volume)
