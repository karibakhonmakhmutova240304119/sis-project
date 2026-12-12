# SIS — Student Information System

[![CI](https://github.com/karibakhonmakhmutova240304119/sis-project/actions/workflows/ci.yml/badge.svg)](https://github.com/karibakhonmakhmutova240304119/sis-project/actions/workflows/ci.yml)

A C++ command-line application that stores student records in PostgreSQL.
Everything runs in two Docker containers, orchestrated with Bash scripts (no Docker Compose).

**System Programming term project** — Fenerbahçe University, Computer Engineering.

## Links

- GitHub: https://github.com/karibakhonmakhmutova240304119/sis-project
- Docker Hub image: https://hub.docker.com/r/karibakhonmakhmutova240304119/sis-project-app
  (`docker pull karibakhonmakhmutova240304119/sis-project-app:v1.0`)

## Features

- Add, list, update and delete students (ID, name, surname, department, email)
- PostgreSQL access with libpqxx, every change in its own transaction (commit / automatic rollback on error)
- Input validation and clear error messages
- Logging of operations and errors (to stderr)
- Unit tests and integration tests, GitHub Actions CI

## Architecture

```
 ┌────────────── Docker network: sis-net ──────────────┐
 │                                                     │
 │  sis-app (C++ app, built from Dockerfile)           │
 │        │  libpqxx, host = sis-db                    │
 │        ▼                                            │
 │  sis-db (official postgres image) ── volume sis-data│
 └─────────────────────────────────────────────────────┘
```

- **sis-db** — official `postgres` image, data in the named volume `sis-data`
- **sis-app** — image built from the project `Dockerfile`; the `sis` program runs inside it
- **sis-net** — private bridge network between the two containers

## Quick start

Requirements: Docker and Git (see [INSTALL.md](INSTALL.md)).

```bash
git clone https://github.com/karibakhonmakhmutova240304119/sis-project.git
cd sis-project
./scripts/start.sh

./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
./sis list
./sis update --id 1001 --email ali.yilmaz@school.edu
./sis delete --id 1001

./scripts/stop.sh
```

All commands are described in [MANUAL.md](MANUAL.md).

## Scripts

| Script | What it does |
|---|---|
| `scripts/start.sh` | Creates network and volume, starts PostgreSQL, waits for it (`pg_isready`), builds the image, starts the app container. Safe to run many times. |
| `scripts/stop.sh` | Stops and removes containers and network (data is kept). |
| `scripts/reset.sh` | Removes containers, network **and the data volume**. |
| `scripts/status.sh` | Shows containers, network and volume. |
| `scripts/push.sh` | Pushes the image to Docker Hub (`v1.0` and `latest`). |
| `sis` | Runs the CLI inside the app container. |

Settings (names, image, database user and password) are in `.env`, created from `.env.example`.

## Project structure

```
include/      headers (student, database, validation)
src/          main.cpp, database.cpp, validation.cpp
tests/        test_unit.cpp, test_integration.cpp
scripts/      start / stop / reset / status / push
Dockerfile    image of the C++ application
.github/      CI workflow
```

## Tests

- **Unit tests** (`tests/test_unit.cpp`) — validation of email, ID and text fields; no database needed.
- **Integration tests** (`tests/test_integration.cpp`) — add, list, update, delete, duplicate ID/email, rollback, missing student; they use a real PostgreSQL.

Run locally (with the database running, see INSTALL.md):

```bash
cmake -S . -B build && cmake --build build
ctest --test-dir build --output-on-failure
```

Without `DB_HOST` the integration tests are skipped. CI runs both with a PostgreSQL service.

## License

MIT — see [LICENSE](LICENSE).
