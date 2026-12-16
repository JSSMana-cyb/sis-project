# Week 3 Progress (11/12 – 16/12)

## Goals
libpqxx connection, CRUD, validation, logging, tests, CI, reset.sh, documentation, v1.0 release.

## Done
- libpqxx connection layer, students table, transactions — #10, PR #26
- `add`, `list`, `update`, `delete` commands — #11, PR #26
- Input validation, exit codes, file logging — #12, PR #26
- 13 unit + 8 integration tests, Docker test stage, `scripts/test.sh` — #13, PR #27
- GitHub Actions CI (shellcheck, build + tests with PostgreSQL, Docker build) — #14, PR #27
- `reset.sh` with confirmation — #15, PR #28
- README, INSTALL, MANUAL — #16, PR #29
- Release v1.0: develop → main, tag, GitHub Release, Docker Hub `v1.0` — #17, PR #30

## Problems and solutions
- One integration test failed on my machine: it used the email `ali.yilmaz@school.edu`, which my demo data already had, so the UNIQUE constraint rejected it. Fixed by using a test-only email domain (`@sis-test.example`).
- CI Docker build failed once with "Mirror sync in progress?" from the Ubuntu archive. The log showed it was an external problem; re-running the job fixed it.

## Result
All 17 issues closed, CI green, image `jsscyb/sis-project-app:v1.0` public.
