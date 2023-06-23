#!/usr/bin/env bash
ntid=$1
THIS_DIR=$(dirname $(realpath ${0}))

if [ ! -d "${THIS_DIR}/tools" ]; then
  echo "tools folder not found in current dir, running setup-tools"
  if [ ! -f "${THIS_DIR}/setup-tools" ]; then
    echo "setup-tools not found, exiting."
    exit
  fi

  source ${THIS_DIR}/setup-tools
fi

DOCKER_BUILDKIT=1 docker build --ssh default ${THIS_DIR} --build-arg SSH_USER=${ntid} \
--build-arg UID=$(id -u) --build-arg GID=$(id -g) -t rdkclegacy-1.0.0:${ntid}

