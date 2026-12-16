# Bash Scripts

All scripts use `set -euo pipefail`, a `trap` on EXIT that reports failures, load settings from `.env` through `scripts/common.sh`, and pass `shellcheck`.

| Script | Steps | Idempotent because |
|---|---|---|
| `start.sh` | network → volume → PostgreSQL → wait with `pg_isready` → build image → run app | every step checks "does it already exist?" first |
| `stop.sh` | remove app → stop + remove DB → remove network | missing resources are skipped |
| `status.sh` | containers, DB readiness, network members, volume | read-only |
| `reset.sh` | asks for confirmation → `stop.sh` → remove volume | missing resources are skipped |
| `push.sh` | build → tag `vX.Y` → push version and `latest` | pushing the same image again is harmless |
| `test.sh` | build test stage → run tests on `sis-net` | uses `--rm` containers |

## Why `pg_isready -h 127.0.0.1`?
A container being "Up" does not mean PostgreSQL accepts connections. On first start the image runs a temporary server that only listens on a Unix socket, then restarts. Checking over TCP avoids a false "ready".

## Why `set -euo pipefail`?
- `-e` stop at the first failing command
- `-u` using an undefined variable is an error
- `-o pipefail` a pipeline fails if any part fails
