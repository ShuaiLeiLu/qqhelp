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
auth_marker="$deploy_dir/web-auth-required"
exec 9>"$deploy_dir/deploy.lock"
flock 9

compose=(docker compose --project-name qqhelp --project-directory "$deploy_dir" --file "$deploy_dir/compose.yml")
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

supports_web_auth() {
  local label
  label=$(docker image inspect --format '{{ index .Config.Labels "io.qqhelp.web-auth" }}' "qqhelper:$1") || return 1
  [[ $label == 1 ]]
}

# Once an authentication-aware release can access the volume, older images may expose migrated data.
if [[ -n $previous ]] && supports_web_auth "$previous"; then
  touch -- "$auth_marker"
fi
if supports_web_auth "$release"; then
  touch -- "$auth_marker"
elif [[ -e "$auth_marker" ]]; then
  echo "Release does not support Web authentication." >&2
  exit 1
fi

if QQHELP_RELEASE=$release "${compose[@]}" up -d --pull never --wait --wait-timeout 60; then
  printf '%s\n' "$release" > "$state_file.tmp"
  mv -- "$state_file.tmp" "$state_file"
  echo "Deployed $release"
  exit 0
fi

if [[ -n $previous ]] && { [[ ! -e "$auth_marker" ]] || supports_web_auth "$previous"; }; then
  echo "Release failed health checks. Restoring $previous." >&2
  QQHELP_RELEASE=$previous "${compose[@]}" up -d --pull never --wait --wait-timeout 60
else
  echo "Release failed health checks. No compatible rollback is available." >&2
  QQHELP_RELEASE=$release "${compose[@]}" stop
fi
exit 1
