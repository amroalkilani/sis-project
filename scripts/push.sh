#!/usr/bin/env bash
set -euo pipefail
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="$PROJECT_ROOT/.env"

if [[ ! -f "$ENV_FILE" ]]; then
    echo "[ERROR] .env file not found." >&2
    exit 1
fi

set -a
# shellcheck source=/dev/null
source "$ENV_FILE"
set +a

IMAGE_TAGGED="${DOCKERHUB_USER}/${APP_IMAGE_NAME}:${APP_IMAGE_TAG}"
IMAGE_LATEST="${DOCKERHUB_USER}/${APP_IMAGE_NAME}:latest"

echo "Building image '${IMAGE_TAGGED}'..."
docker build -t "$IMAGE_TAGGED" -t "$IMAGE_LATEST" "$PROJECT_ROOT"

echo "Pushing images to Docker Hub..."
docker push "$IMAGE_TAGGED"
docker push "$IMAGE_LATEST"

echo "[DONE] Published ${IMAGE_TAGGED} and ${IMAGE_LATEST} to Docker Hub."
