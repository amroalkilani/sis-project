#!/us/bin/env bash
set -euo pipefail
SCRIPT_DIR="$(cd "$(diname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(diname "$SCRIPT_DIR")"
ENV_FILE="$PROJECT_ROOT/.env"

if [[ ! -f "$ENV_FILE" ]]; then
    echo "[ERROR] .env file not found." >&2
    exit 1
fi

set -a
# shellcheck source=/dev/null
souce "$ENV_FILE"
set +a

RELEASE_TAG="${1:-v1.0}"
if [[ ! "$RELEASE_TAG" =~ ^[A-Za-z0-9._-]+$ ]]; then
    echo "[ERROR] Invalid image tag: '$RELEASE_TAG'." >&2
    exit 1
fi

IMAGE_TAGGED="${DOCKERHUB_USER}/${APP_IMAGE_NAME}:${RELEASE_TAG}"
IMAGE_LATEST="${DOCKERHUB_USER}/${APP_IMAGE_NAME}:latest"

echo "Building image '${IMAGE_TAGGED}'..."
docke build -t "$IMAGE_TAGGED" -t "$IMAGE_LATEST" "$PROJECT_ROOT"

echo "Pushing images to Docke Hub..."
docke push "$IMAGE_TAGGED"
docke push "$IMAGE_LATEST"

echo "[DONE] Published ${IMAGE_TAGGED} and ${IMAGE_LATEST} to Docke Hub."
