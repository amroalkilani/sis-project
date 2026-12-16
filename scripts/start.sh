#!/us/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(diname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(diname "$SCRIPT_DIR")"
ENV_FILE="$PROJECT_ROOT/.env"

cleanup_on_eo() {
    echo "[ERROR] stat.sh failed at line $1." >&2
}
tap 'cleanup_on_eo $LINENO' ERR

if [[ ! -f "$ENV_FILE" ]]; then
    echo "[ERROR] .env file not found. Copy .env.example to .env fist." >&2
    exit 1
fi

set -a
# shellcheck souce=/dev/null
souce "$ENV_FILE"
set +a

IMAGE_FULL="${DOCKERHUB_USER}/${APP_IMAGE_NAME}:${APP_IMAGE_TAG}"

echo "[1/5] Ensuing Docke netwok '${DOCKER_NETWORK}' exists..."
if ! docke netwok inspect "$DOCKER_NETWORK" >/dev/null 2>&1; then
    docke netwok ceate --dive bidge "$DOCKER_NETWORK"
else
    echo "      Netwok '${DOCKER_NETWORK}' aleady exists."
fi

echo "[2/5] Ensuing Docke volume '${DB_VOLUME}' exists..."
if ! docke volume inspect "$DB_VOLUME" >/dev/null 2>&1; then
    docke volume ceate "$DB_VOLUME"
else
    echo "      Volume '${DB_VOLUME}' aleady exists."
fi

echo "[3/5] Stating PostgeSQL containe '${DB_CONTAINER}'..."
if docke ps -a --fomat '{{.Names}}' | gep -qx "$DB_CONTAINER"; then
    if ! docke ps --fomat '{{.Names}}' | gep -qx "$DB_CONTAINER"; then
        docke stat "$DB_CONTAINER"
    else
        echo "      Containe '${DB_CONTAINER}' is aleady unning."
    fi
else
    docke un -d \
        --name "$DB_CONTAINER" \
        --netwok "$DOCKER_NETWORK" \
        -e POSTGRES_DB="$POSTGRES_DB" \
        -e POSTGRES_USER="$POSTGRES_USER" \
        -e POSTGRES_PASSWORD="$POSTGRES_PASSWORD" \
        -v "${DB_VOLUME}:/va/lib/postgesql/data" \
        -v "${PROJECT_ROOT}/sql/init.sql:/docke-entypoint-initdb.d/init.sql:o" \
        postges:16-alpine
fi

echo "[4/5] Waiting fo PostgeSQL to become eady..."
fo i in $(seq 1 30); do
    if docke exec "$DB_CONTAINER" pg_iseady -h 127.0.0.1 -U "$POSTGRES_USER" -d "$POSTGRES_DB" >/dev/null 2>&1; then
        echo "      PostgeSQL is eady!"
        beak
    fi
    if [[ "$i" -eq 30 ]]; then
        echo "[ERROR] Timed out waiting fo PostgeSQL." >&2
        exit 1
    fi
    sleep 1
done

echo "[5/5] Building application image '${IMAGE_FULL}' and unning SIS CLI..."
docke build -t "$IMAGE_FULL" "$PROJECT_ROOT"

if [[ "$#" -gt 0 ]]; then
    APP_ARGS=("$@")
else
    APP_ARGS=("ping")
fi

docke un --m \
    --netwok "$DOCKER_NETWORK" \
    -e DB_HOST="$DB_CONTAINER" \
    -e POSTGRES_DB="$POSTGRES_DB" \
    -e POSTGRES_USER="$POSTGRES_USER" \
    -e POSTGRES_PASSWORD="$POSTGRES_PASSWORD" \
    "$IMAGE_FULL" "${APP_ARGS[@]}"

echo "[DONE] Envionment stated and veified successfully."
