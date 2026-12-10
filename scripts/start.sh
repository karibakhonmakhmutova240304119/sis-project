#!/usr/bin/env bash
set -euo pipefail
trap 'echo "start.sh failed" >&2' ERR

cd "$(dirname "$0")/.."
[ -f .env ] || cp .env.example .env
set -a
# shellcheck disable=SC1091
source .env
set +a

docker network inspect "$NETWORK_NAME" >/dev/null 2>&1 || docker network create "$NETWORK_NAME"
docker volume inspect "$VOLUME_NAME" >/dev/null 2>&1 || docker volume create "$VOLUME_NAME"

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

until docker exec "$DB_CONTAINER" pg_isready -U "$POSTGRES_USER" -d "$POSTGRES_DB" >/dev/null 2>&1; do
    sleep 1
done

docker rm -f "$APP_CONTAINER" >/dev/null 2>&1 || true
docker build -t "$APP_IMAGE" .
docker run -it --name "$APP_CONTAINER" --network "$NETWORK_NAME" \
    -e DB_HOST="$DB_HOST" \
    -e POSTGRES_USER="$POSTGRES_USER" \
    -e POSTGRES_PASSWORD="$POSTGRES_PASSWORD" \
    -e POSTGRES_DB="$POSTGRES_DB" \
    "$APP_IMAGE"
