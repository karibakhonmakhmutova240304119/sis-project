#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")/.."
set -a
# shellcheck disable=SC1091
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
