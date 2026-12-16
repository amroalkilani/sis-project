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
DB_CONTAINER="${DB_CONTAINER:-sis_postgres}"
POSTGRES_USER="${POSTGRES_USER:-sis_user}"
POSTGRES_DB="${POSTGRES_DB:-sis_db}"

echo "=== SIS Docker Environment Status ==="
echo "Network (${DOCKER_NETWORK}): $(docker network inspect "$DOCKER_NETWORK" >/dev/null 2>&1 && echo 'EXISTS' || echo 'MISSING')"
echo "Volume  (${DB_VOLUME}): $(docker volume inspect "$DB_VOLUME" >/dev/null 2>&1 && echo 'EXISTS' || echo 'MISSING')"
echo ""
echo "--- Containers ---"
docker ps -a --filter "name=${DB_CONTAINER}" --format "table {{.Names}}\t{{.Status}}\t{{.Ports}}"
echo ""
if docker ps --format '{{.Names}}' | grep -qx "$DB_CONTAINER"; then
    echo "--- Database Health ---"
    docker exec "$DB_CONTAINER" pg_isready -U "$POSTGRES_USER" -d "$POSTGRES_DB" || true
fi
