#!/usr/bin/env bash
# start.sh - start the Student Information System containers
# Skeleton: the real steps are implemented in Week 2.
set -euo pipefail

on_exit() {
    local status=$?
    if [ "$status" -ne 0 ]; then
        echo "start.sh failed (exit code: $status)" >&2
    fi
}
trap on_exit EXIT

echo "start.sh: skeleton only, implementation comes in Week 2"

# TODO (Week 2): load variables from .env
# TODO (Week 2): create the private network if it does not exist (idempotent)
# TODO (Week 2): create the named volume if it does not exist (idempotent)
# TODO (Week 2): start the PostgreSQL container
# TODO (Week 2): wait until pg_isready succeeds (with a timeout)
# TODO (Week 2): build the C++ application image
# TODO (Week 2): run the application container on the same network
