#!/usr/bin/env bash

eval $(ssh-agent)
./docker/build.sh $1
