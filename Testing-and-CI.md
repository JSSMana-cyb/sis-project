# Testing and CI

## Run the tests
```bash
./scripts/start.sh
./scripts/test.sh
```

## Unit tests (13, no database)
- id parsing: digits only, > 0, max 9 digits
- names: Turkish letters allowed, digits and symbols rejected, length limits
- department and email rules
- command parsing: required options, unknown options, missing values, update without fields, help

## Integration tests (8, real PostgreSQL)
- add + find, list order
- duplicate id → ConflictError and the existing row is unchanged (rollback)
- duplicate email → ConflictError
- update changes only the given fields
- update to an existing email → nothing changes (rollback)
- update/delete of a missing id → NotFoundError
- delete removes the row

Test rows use ids 900000001-900000002 and the domain `@sis-test.example`, so they never touch real data.

## GitHub Actions (`.github/workflows/ci.yml`)
Runs on every push and pull request to `main` and `develop`:
1. **ShellCheck** for all scripts
2. **Build and test** with a `postgres` service container
3. **Docker image build** and a smoke test (`sis help`)
