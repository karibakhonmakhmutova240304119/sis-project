#!/usr/bin/env bash
# Removes everything: containers, network AND the data volume.
set -euo pipefail

cd "$(dirname "$0")/.."
[ -f .env ] || cp .env.example .env
set -a
source .env
set +a

docker rm -f "$APP_CONTAINER" >/dev/null 2>&1 || true
docker rm -f "$DB_CONTAINER" >/dev/null 2>&1 || true
docker network rm "$NETWORK_NAME" >/dev/null 2>&1 || true
docker volume rm "$VOLUME_NAME" >/dev/null 2>&1 || true

echo "SIS project reset completed (all data deleted)."
