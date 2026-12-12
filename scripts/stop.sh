#!/usr/bin/env bash
# Stops and removes the containers and the network. The data volume is kept.
set -euo pipefail

cd "$(dirname "$0")/.."
[ -f .env ] || cp .env.example .env
set -a
source .env
set +a

docker rm -f "$APP_CONTAINER" >/dev/null 2>&1 || true
docker rm -f "$DB_CONTAINER" >/dev/null 2>&1 || true
docker network rm "$NETWORK_NAME" >/dev/null 2>&1 || true

echo "Application and database stopped (data volume kept)."
