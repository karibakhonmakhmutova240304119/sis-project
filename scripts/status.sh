#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")/.."
set -a; source .env.example; [ -f .env ] && source .env; set +a

echo "== Containers =="
docker ps -a --filter "name=$DB_CONTAINER" --format 'table {{.Names}}\t{{.Status}}'
echo "== Network =="
docker network ls --filter "name=$NETWORK_NAME" --format 'table {{.Name}}\t{{.Driver}}'
echo "== Volume =="
docker volume ls --filter "name=$VOLUME_NAME" --format 'table {{.Name}}\t{{.Driver}}'