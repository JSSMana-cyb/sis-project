# Student Information System (SIS) with Docker

[![CI](https://github.com/JSSMana-cyb/sis-project/actions/workflows/ci.yml/badge.svg)](https://github.com/JSSMana-cyb/sis-project/actions/workflows/ci.yml)

A C++17 command line application that stores student records in PostgreSQL.
Both parts run in Docker containers on a private network and are managed with
Bash scripts (no Docker Compose).

System Programming term project · Kerem Can Cülhacı · 240304010

- **Docker Hub image:** https://hub.docker.com/r/jsscyb/sis-project-app
- **Installation:** [INSTALL.md](INSTALL.md)
- **User manual:** [MANUAL.md](MANUAL.md)

## Features

- Add, list, update and delete students (ID, name, surname, department, email)
- PostgreSQL access with **libpqxx**; every operation runs in a transaction
  (commit on success, automatic rollback on error)
- Input validation with clear error messages and exit codes
- Logging of every operation and error to a log file
- 13 unit tests and 8 integration tests (CTest)
- GitHub Actions CI: shellcheck, build + tests with PostgreSQL, Docker build
- Idempotent Bash orchestration scripts with `set -euo pipefail` and `trap`

## Architecture

```
                 host (Linux + Docker)
 ./sis add ...  ──docker exec──►  ┌─────────────────────────────────────────┐
                                  │  private bridge network: sis-net        │
                                  │                                         │
                                  │  ┌──────────────┐     ┌──────────────┐  │
                                  │  │   sis-app    │────►│    sis-db    │  │
                                  │  │ C++ CLI      │5432 │ postgres     │  │
                                  │  │ (libpqxx)    │     │ :latest      │  │
                                  │  └──────────────┘     └──────┬───────┘  │
                                  └──────────────────────────────┼──────────┘
                                                                 │
                                                   named volume: sis-pgdata
```

- **sis-db**: official `postgres` image, data in the named volume `sis-pgdata`
- **sis-app**: image built from this repository's `Dockerfile`
  (multi-stage: build stage with compiler, small runtime stage, non-root user)
- The app reaches the database by its container name `sis-db` through Docker DNS.
  The database port is not published to the host.

## Quick start

```bash
git clone https://github.com/JSSMana-cyb/sis-project.git
cd sis-project
cp .env.example .env          # then change POSTGRES_PASSWORD
./scripts/start.sh

./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
./sis list
./sis update --id 1001 --email ali.yilmaz@school.edu
./sis delete --id 1001

./scripts/stop.sh
```

## Scripts

| Script | What it does |
|---|---|
| `scripts/start.sh` | Creates network and volume, starts PostgreSQL, waits with `pg_isready`, builds the app image, runs the app container |
| `scripts/stop.sh` | Removes the containers and the network, **keeps** the data volume |
| `scripts/status.sh` | Shows containers, database readiness, network and volume |
| `scripts/reset.sh` | Removes everything **including the data volume** (asks first, `--yes` to skip) |
| `scripts/push.sh` | Builds and pushes the image to Docker Hub (`./scripts/push.sh v1.0`) |
| `scripts/test.sh` | Builds and runs the unit and integration tests in Docker |
| `sis` | Runs a CLI command inside the app container |

All scripts are safe to run more than once and pass `shellcheck`.

## Tests

```bash
./scripts/start.sh     # integration tests need the database
./scripts/test.sh
```

| Suite | Count | Needs DB | Covers |
|---|---|---|---|
| `unit_tests` | 13 | no | id/name/department/email validation, command parsing |
| `integration_tests` | 8 | yes | CRUD, duplicate id/email, rollback, not found |

The same tests run in GitHub Actions on every push and pull request.

## Project structure

```
.
├── .github/workflows/ci.yml   GitHub Actions pipeline
├── include/                   header files
├── src/                       C++ sources (cli, validation, database, logger, main)
├── tests/                     unit and integration tests
├── scripts/                   start, stop, status, reset, push, test, common
├── sis                        CLI wrapper (docker exec)
├── CMakeLists.txt
├── Dockerfile
├── .env.example
├── README.md  INSTALL.md  MANUAL.md
└── LICENSE
```

## Docker Hub

```bash
docker pull jsscyb/sis-project-app:latest
docker pull jsscyb/sis-project-app:v1.0
```

Tags: `v0.1` (first image), `v1.0` (final), `latest`.

## Development workflow

- Branches: `main` (releases), `develop` (integration), `feature/*` (work)
- Every change goes through a pull request with a self-review checklist
- Tasks are tracked with GitHub Issues and a GitHub Projects board
- Weekly progress notes are in the GitHub Wiki

## License

See [LICENSE](LICENSE).
