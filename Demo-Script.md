# Demo Script (presentation)

1. `./scripts/reset.sh --yes` — start from a clean state
2. `./scripts/start.sh` — network, volume, PostgreSQL, pg_isready, build, app
3. `./scripts/start.sh` again — everything "already exists" (idempotent)
4. `./scripts/status.sh` — both containers on `sis-net`, PostgreSQL ready
5. `./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu`
6. `./sis add --id 1002 --name Ayşe --surname Demir --dept EEE --email ayse@school.edu`
7. `./sis list`
8. `./sis update --id 1001 --email ali.yilmaz@school.edu`
9. Errors: `./sis add --id 1001 ...` (duplicate, exit 2), `./sis add --id 5 --name Ali3 ...` (validation, exit 1)
10. `./sis delete --id 1002` and `./sis list`
11. `./scripts/stop.sh` then `./scripts/start.sh` and `./sis list` — data is still there (volume)
12. `docker exec sis-app cat /home/sis/sis.log` — logs
13. `./scripts/test.sh` — 21 tests pass
14. `shellcheck scripts/*.sh sis` — clean
15. Show GitHub Actions (green), Docker Hub page, Projects board, Wiki
