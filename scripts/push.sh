#!/usr/bin/env bash
# Pushes the application image to Docker Hub (tags: version from .env and latest).
# Run "docker login" first (with your school-email Docker Hub account).
set -euo pipefail

cd "$(dirname "$0")/.."
[ -f .env ] || cp .env.example .env
set -a
source .env
set +a

trap 'echo "push.sh failed (did you run docker login?)" >&2' ERR

if ! docker image inspect "$APP_IMAGE:latest" >/dev/null 2>&1; then
    echo "Image $APP_IMAGE:latest not found. Run ./scripts/start.sh first." >&2
    exit 1
fi

docker tag "$APP_IMAGE:latest" "$APP_IMAGE:$APP_VERSION"
docker push "$APP_IMAGE:$APP_VERSION"
docker push "$APP_IMAGE:latest"

echo "Pushed $APP_IMAGE:$APP_VERSION and $APP_IMAGE:latest"
