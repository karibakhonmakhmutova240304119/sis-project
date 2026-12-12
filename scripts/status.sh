#!/usr/bin/env bash
# Shows the state of containers, network and volume.
set -euo pipefail

cd "$(dirname "$0")/.."
[ -f .env ] || cp .env.example .env
set -a
source .env
set +a

echo "=== SIS PROJECT STATUS ==="

echo "Database container:"
docker ps -a --filter "name=^/${DB_CONTAINER}$"

echo "Application container:"
docker ps -a --filter "name=^/${APP_CONTAINER}$"

echo "Network:"
docker network inspect "$NETWORK_NAME" --format '{{.Name}}' 2>/dev/null || echo "Not found"

echo "Volume:"
docker volume inspect "$VOLUME_NAME" --format '{{.Name}}' 2>/dev/null || echo "Not found"
