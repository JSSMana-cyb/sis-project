# Architecture

```
 ./sis add ...  ──docker exec──►  sis-app (C++ CLI, libpqxx)
                                      │  TCP 5432, private network sis-net
                                      ▼
                                  sis-db (postgres:latest) ── volume sis-pgdata
```

## Containers
| Container | Image | Role |
|---|---|---|
| `sis-db` | `postgres:latest` (official) | stores the `students` table |
| `sis-app` | `jsscyb/sis-project-app` (own Dockerfile) | runs the `sis` CLI |

## Network
- User-defined bridge network `sis-net`
- Containers on it find each other by name through Docker's DNS: the app uses `DB_HOST=sis-db`
- The database port is **not** published to the host, only the app can reach it

## Volume
- Named volume `sis-pgdata` mounted at `/var/lib/postgresql`
- Data survives container removal (`stop.sh`); only `reset.sh` deletes it

## Dockerfile (multi-stage)
1. **build**: ubuntu:24.04 + g++, cmake, libpqxx-dev → compiles `sis`
2. **test**: build + tests (used only by `scripts/test.sh`)
3. **runtime**: ubuntu:24.04 + only `libpqxx-7.8t64`, non-root user `sis`

## C++ modules
| File | Responsibility |
|---|---|
| `cli.*` | parse `add --id ...` into a Command |
| `validation.*` | check id, names, department, email |
| `database.*` | libpqxx connection, CRUD in transactions |
| `logger.*` | append INFO/ERROR lines to `/home/sis/sis.log` |
| `main.cpp` | connects the modules, maps errors to exit codes |

## Database table
```sql
CREATE TABLE students (
  id INTEGER PRIMARY KEY CHECK (id > 0),
  name VARCHAR(50) NOT NULL, surname VARCHAR(50) NOT NULL,
  department VARCHAR(50) NOT NULL, email VARCHAR(100) NOT NULL UNIQUE,
  created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);
```
