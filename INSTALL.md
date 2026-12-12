# Installation Guide

## Requirements

- Docker (Docker Desktop on Windows/macOS, or Docker Engine on Ubuntu)
- Git
- Bash: Ubuntu / macOS terminal, or **Git Bash / WSL** on Windows

Only to build and test **without Docker** (optional): a C++17 compiler (g++), CMake, pkg-config, `libpqxx-dev`.

## Steps

1. Clone the repository:

   ```bash
   git clone https://github.com/karibakhonmakhmutova240304119/sis-project.git
   cd sis-project
   ```

2. (Optional) Create your settings file and change the password:

   ```bash
   cp .env.example .env
   ```

   If `.env` does not exist, `start.sh` creates it from `.env.example`.

3. Start the system:

   ```bash
   ./scripts/start.sh
   ```

   The script creates the network and the volume, starts PostgreSQL, waits until it is ready,
   builds the application image and starts the application container.
   The first run takes a few minutes because the image is built.

4. Check that it works:

   ```bash
   ./sis list
   ```

   Expected output: `No students found.`

5. Stop the system: `./scripts/stop.sh`

## Using the published image

The image is public on Docker Hub:

```bash
docker pull karibakhonmakhmutova240304119/sis-project-app:v1.0
```

## Build and test without Docker (optional)

Install the packages (Ubuntu):

```bash
sudo apt-get install -y g++ cmake pkg-config libpq-dev libpqxx-dev
```

Build and run the unit tests:

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Integration tests need a running PostgreSQL; set `DB_HOST`, `POSTGRES_USER`,
`POSTGRES_PASSWORD`, `POSTGRES_DB` before running `ctest`. Without them they are skipped.

## Troubleshooting

| Problem | Solution |
|---|---|
| `Cannot connect to the Docker daemon` | Start Docker Desktop / the Docker service. |
| `Permission denied` when running a script | `chmod +x sis scripts/*.sh` |
| `./sis` says the container is not running | Run `./scripts/start.sh` first. |
| Port or name conflicts | `./scripts/reset.sh`, then `./scripts/start.sh`. |
