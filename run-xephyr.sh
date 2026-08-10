#!/usr/bin/env bash
set -e

if ! pgrep -x Xephyr > /dev/null 2>&1; then
    Xephyr -br -ac -noreset -screen 1280x720 :1 &
    sleep 1
fi

DISPLAY=:1 "$1"
