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

DB_CONTAINER="${DB_CONTAINER:-sis_postgres}"
APP_CONTAINER="${APP_CONTAINER:-sis_app}"

for container in "$APP_CONTAINER" "$DB_CONTAINER"; do
    if docker ps -a --format '{{.Names}}' | grep -qx "$container"; then
        echo "Stopping and removing container '${container}'..."
        docker rm -f "$container" >/dev/null
    else
        echo "Container '${container}' is not present."
    fi
done

echo "[DONE] Containers stopped (data volume preserved)."
