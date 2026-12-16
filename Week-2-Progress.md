# Week 2 Progress (02/12 – 10/12)

## Goals
Docker containers and Bash orchestration: PostgreSQL container, C++ app Dockerfile, private network, named volume, DB readiness wait, start/stop/status scripts, first Docker Hub image.

## Done
- Minimal C++ CLI skeleton with CMake (C++17) and multi-stage Dockerfile — #20, PR #21
- `scripts/common.sh` (shared helpers, `.env` loading) and `.env.example` — PR #22
- `start.sh`: network `sis-net`, volume `sis-pgdata`, PostgreSQL container — #6, PR #22
- `start.sh`: `pg_isready` wait, image build, app container on the same network — #7, PR #23
- `./sis` wrapper (docker exec) — PR #23
- `stop.sh` (keeps the volume) and `status.sh` — #8, PR #24
- `push.sh` and first public image `jsscyb/sis-project-app:v0.1` — #9, PR #25

## Verified
- `start.sh` runs twice without errors (idempotent), `shellcheck scripts/*.sh` is clean
- start → stop → stop → start cycle keeps the data volume

## Problems and solutions
- Docker Engine was not installed on Kali → installed `docker.io`, enabled the service
- `gh pr create` failed with a GraphQL error → opened the PR from the web UI
- Docker Hub push failed with "insufficient scopes" → new access token with Read & Write
