# Design Decisions

| Decision | Why |
|---|---|
| App container stays up with `sleep infinity`, commands via `docker exec` | the CLI exits after each command; this keeps one running app container that `stop.sh`/`status.sh` can manage |
| Every repository method in its own `pqxx::work` transaction | a failed step never leaves half-written data: no commit → automatic rollback |
| `SELECT ... FOR UPDATE` in update | locks the row between read and write |
| Parameterised queries (`exec_params`) | values are never pasted into SQL, so SQL injection is not possible |
| Validation before the database | clear messages and exit code 1 instead of database errors |
| Exit codes 0/1/2/3/4 | scripts can react to the kind of error |
| Multi-stage Dockerfile, non-root user | small runtime image without compiler, better security |
| `.env` ignored by Git, `.env.example` committed | passwords never reach the repository |
| `start.sh` recreates only the app container | it always runs the newest image, while the database and data stay |
| Own small test framework | no extra dependency to install in Docker or CI |
