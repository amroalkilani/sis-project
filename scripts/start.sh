#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="$PROJECT_ROOT/.env"

cleanup_on_error() {
    echo "[ERROR] start.sh failed at line $1." >&2
}
trap 'cleanup_on_error $LINENO' ERR

if [[ ! -f "$ENV_FILE" ]]; then
    echo "[ERROR] .env file not found. Copy .env.example to .env first." >&2
    exit 1
fi

set -a
# shellcheck source=/dev/null
source "$ENV_FILE"
set +a

IMAGE_FULL="${DOCKERHUB_USER}/${APP_IMAGE_NAME}:${APP_IMAGE_TAG}"

echo "[1/5] Ensuring Docker network '${DOCKER_NETWORK}' exists..."
if ! docker network inspect "$DOCKER_NETWORK" >/dev/null 2>&1; then
    docker network create --driver bridge "$DOCKER_NETWORK"
else
    echo "      Network '${DOCKER_NETWORK}' already exists."
fi

echo "[2/5] Ensuring Docker volume '${DB_VOLUME}' exists..."
if ! docker volume inspect "$DB_VOLUME" >/dev/null 2>&1; then
    docker volume create "$DB_VOLUME"
else
    echo "      Volume '${DB_VOLUME}' already exists."
fi

echo "[3/5] Starting PostgreSQL container '${DB_CONTAINER}'..."
if docker ps -a --format '{{.Names}}' | grep -qx "$DB_CONTAINER"; then
    if ! docker ps --format '{{.Names}}' | grep -qx "$DB_CONTAINER"; then
        docker start "$DB_CONTAINER"
    else
        echo "      Container '${DB_CONTAINER}' is already running."
    fi
else
    docker run -d \
        --name "$DB_CONTAINER" \
        --network "$DOCKER_NETWORK" \
        -e POSTGRES_DB="$POSTGRES_DB" \
        -e POSTGRES_USER="$POSTGRES_USER" \
        -e POSTGRES_PASSWORD="$POSTGRES_PASSWORD" \
        -v "${DB_VOLUME}:/var/lib/postgresql/data" \
        -v "${PROJECT_ROOT}/sql/init.sql:/docker-entrypoint-initdb.d/init.sql:ro" \
        postgres:16-alpine
fi

echo "[4/5] Waiting for PostgreSQL to become ready..."
for i in $(seq 1 30); do
    if docker exec "$DB_CONTAINER" pg_isready -h 127.0.0.1 -U "$POSTGRES_USER" -d "$POSTGRES_DB" >/dev/null 2>&1; then
        echo "      PostgreSQL is ready!"
        break
    fi
    if [[ "$i" -eq 30 ]]; then
        echo "[ERROR] Timed out waiting for PostgreSQL." >&2
        exit 1
    fi
    sleep 1
done


echo "[5/5] Building application image '${IMAGE_FULL}' and running SIS CLI..."
docker build -t "$IMAGE_FULL" "$PROJECT_ROOT"

if [[ "$#" -gt 0 ]]; then
    APP_ARGS=("$@")
else
    APP_ARGS=("ping")
fi

docker run --rm \
    --network "$DOCKER_NETWORK" \
    -e DB_HOST="$DB_CONTAINER" \
    -e POSTGRES_DB="$POSTGRES_DB" \
    -e POSTGRES_USER="$POSTGRES_USER" \
    -e POSTGRES_PASSWORD="$POSTGRES_PASSWORD" \
    "$IMAGE_FULL" "${APP_ARGS[@]}"

echo "[DONE] Environment started and verified successfully."
