#!/usr/bin/env bash
set -euo pipefail
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="$PROJECT_ROOT/.env"

if [[ -f "$ENV_FILE" ]]; then
    set -a
    # shellcheck source=/dev/null
    source "$ENV_FILE"
    set +a
fi

DOCKER_NETWORK="${DOCKER_NETWORK:-sis_private_net}"
DB_VOLUME="${DB_VOLUME:-sis_pgdata}"

echo "Stopping containers..."
bash "$SCRIPT_DIR/stop.sh"

if docker volume inspect "$DB_VOLUME" >/dev/null 2>&1; then
    echo "Removing volume '${DB_VOLUME}'..."
    docker volume rm "$DB_VOLUME" >/dev/null
fi

if docker network inspect "$DOCKER_NETWORK" >/dev/null 2>&1; then
    echo "Removing network '${DOCKER_NETWORK}'..."
    docker network rm "$DOCKER_NETWORK" >/dev/null
fi

echo "Re-initializing clean environment..."
bash "$SCRIPT_DIR/start.sh"
