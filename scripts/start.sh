#!/usr/bin/env bash
# Starts the whole system: network, volume, PostgreSQL, C++ application container.
# Safe to run many times (idempotent).
set -euo pipefail

cd "$(dirname "$0")/.."
[ -f .env ] || cp .env.example .env
set -a
source .env
set +a

cleanup_on_error() {
    echo "start.sh failed - removing the application container" >&2
    docker rm -f "$APP_CONTAINER" >/dev/null 2>&1 || true
}
trap cleanup_on_error ERR

echo "==> Network and volume"
docker network inspect "$NETWORK_NAME" >/dev/null 2>&1 || docker network create "$NETWORK_NAME" >/dev/null
docker volume inspect "$VOLUME_NAME" >/dev/null 2>&1 || docker volume create "$VOLUME_NAME" >/dev/null

echo "==> PostgreSQL container"
if docker ps -a --format '{{.Names}}' | grep -qx "$DB_CONTAINER"; then
    docker start "$DB_CONTAINER" >/dev/null
else
    docker run -d --name "$DB_CONTAINER" --network "$NETWORK_NAME" \
        -v "$VOLUME_NAME":/var/lib/postgresql/data \
        -e POSTGRES_USER="$POSTGRES_USER" \
        -e POSTGRES_PASSWORD="$POSTGRES_PASSWORD" \
        -e POSTGRES_DB="$POSTGRES_DB" \
        "$DB_IMAGE" >/dev/null
fi

echo "==> Waiting for the database (pg_isready)"
tries=0
until docker exec "$DB_CONTAINER" pg_isready -U "$POSTGRES_USER" -d "$POSTGRES_DB" >/dev/null 2>&1; do
    tries=$((tries + 1))
    if [ "$tries" -ge 60 ]; then
        echo "Database did not become ready in 60 seconds" >&2
        exit 1
    fi
    sleep 1
done

echo "==> Building the application image"
docker build -t "$APP_IMAGE:latest" -t "$APP_IMAGE:$APP_VERSION" .

echo "==> Starting the application container"
docker rm -f "$APP_CONTAINER" >/dev/null 2>&1 || true
docker run -d --name "$APP_CONTAINER" --network "$NETWORK_NAME" \
    -e DB_HOST="$DB_HOST" \
    -e POSTGRES_USER="$POSTGRES_USER" \
    -e POSTGRES_PASSWORD="$POSTGRES_PASSWORD" \
    -e POSTGRES_DB="$POSTGRES_DB" \
    "$APP_IMAGE:latest" >/dev/null

echo "SIS is running. Try: ./sis list"
