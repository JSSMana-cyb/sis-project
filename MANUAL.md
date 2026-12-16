# User Manual

Start the system once with `./scripts/start.sh`, then run commands with `./sis`.
`./sis` runs the `sis` program inside the `sis-app` container.

## Commands

### add

```bash
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
```
```
Student 1001 added.
```
All five options are required.

### list

```bash
./sis list
```
```
ID        NAME            SURNAME         DEPT          EMAIL
1001      Ali             Yilmaz          CSE           ali@school.edu
1002      Çağrı           Öztürk          EEE           cagri@school.edu
2 student(s)
```
Students are sorted by ID.

### update

```bash
./sis update --id 1001 --email ali.yilmaz@school.edu
```
```
Student 1001 updated.
ID        NAME            SURNAME         DEPT          EMAIL
1001      Ali             Yilmaz          CSE           ali.yilmaz@school.edu
1 student(s)
```
`--id` is required, plus at least one of `--name`, `--surname`, `--dept`, `--email`.
Only the given fields change.

### delete

```bash
./sis delete --id 1001
```
```
Student 1001 deleted.
```

### help

```bash
./sis help
```

## Input rules

| Field | Rule | Example |
|---|---|---|
| `--id` | digits only, 1-9 digits, greater than 0, unique | `1001` |
| `--name`, `--surname` | 1-50 characters: letters (Turkish letters allowed), space, `-`, `'` | `Çağrı`, `Yılmaz-Öztürk` |
| `--dept` | 2-50 characters: letters, digits, space, `-`, `&` | `CSE`, `Computer Engineering` |
| `--email` | `user@domain.tld`, at most 100 characters, unique | `ali@school.edu` |

Values with spaces need quotes: `--dept "Computer Engineering"`.

## Errors and exit codes

| Exit code | Meaning | Example message |
|---|---|---|
| 0 | success | `Student 1001 added.` |
| 1 | invalid input | `Error: name may contain only letters, spaces, - and '` |
| 2 | not found or duplicate | `Error: a student with id 1001 already exists` |
| 3 | database or configuration problem | `Error: cannot connect to the database: ...` |
| 4 | unexpected error | `Error: unexpected error: ...` |

The exit code can be checked with `echo $?` right after a command.

## Transactions

Every command runs in its own database transaction. If any step fails (for
example a duplicate email during `update`), nothing is written: the
transaction is rolled back. `update` locks the row with `SELECT ... FOR UPDATE`
while it reads and writes it.

## Logs

Every operation and every error is written to `/home/sis/sis.log` inside the
application container:

```bash
docker exec sis-app cat /home/sis/sis.log
```
```
2026-12-16T17:31:23Z [INFO] add id=1001 name=Ali surname=Yilmaz dept=CSE email=ali@school.edu
2026-12-16T17:31:24Z [ERROR] a student with id 1001 already exists
```

## Data persistence

| Action | Student data |
|---|---|
| `./scripts/stop.sh` then `./scripts/start.sh` | kept (named volume `sis-pgdata`) |
| `./scripts/start.sh` run again | kept, nothing is recreated twice |
| `./scripts/reset.sh` | **deleted** |

## Script reference

| Command | Description |
|---|---|
| `./scripts/start.sh` | start everything (safe to run again) |
| `./scripts/stop.sh` | stop and remove containers and network, keep data |
| `./scripts/status.sh` | show the current state |
| `./scripts/reset.sh [--yes]` | remove everything including data |
| `./scripts/test.sh` | run unit and integration tests |
| `./scripts/push.sh [vX.Y]` | push the image to Docker Hub |

## Example session

```bash
./scripts/start.sh
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
./sis add --id 1002 --name Ayşe --surname Demir --dept "Computer Engineering" --email ayse@school.edu
./sis list
./sis update --id 1002 --dept EEE
./sis delete --id 1001
./sis list
./scripts/stop.sh
```
