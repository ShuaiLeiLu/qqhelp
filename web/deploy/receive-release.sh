#!/usr/bin/env bash
set -euo pipefail
umask 077

if [[ ! ${SSH_ORIGINAL_COMMAND:-} =~ ^deploy\ ([a-f0-9]{40})$ ]]; then
  echo "Expected deploy followed by a Git commit SHA" >&2
  exit 2
fi
release=${BASH_REMATCH[1]}

deploy_dir=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
state_file="$deploy_dir/current-release"
exec 9>"$deploy_dir/deploy.lock"
flock 9

compose=(docker compose --project-name qqhelp --file "$deploy_dir/compose.yml")
previous=
if [[ -f "$state_file" ]]; then
  read -r previous < "$state_file"
  [[ $previous =~ ^[a-f0-9]{40}$ ]]
fi

docker load
revision=$(docker image inspect --format '{{ index .Config.Labels "org.opencontainers.image.revision" }}' "qqhelper:$release")
if [[ $revision != "$release" ]]; then
  echo "Image revision does not match the requested release" >&2
  exit 1
fi

if QQHELP_RELEASE=$release "${compose[@]}" up -d --pull never --wait --wait-timeout 60; then
  printf '%s\n' "$release" > "$state_file.tmp"
  mv -- "$state_file.tmp" "$state_file"
  echo "Deployed $release"
  exit 0
fi

if [[ -n $previous ]]; then
  echo "Release failed health checks. Restoring $previous." >&2
  QQHELP_RELEASE=$previous "${compose[@]}" up -d --pull never --wait --wait-timeout 60
else
  QQHELP_RELEASE=$release "${compose[@]}" stop
fi
exit 1
