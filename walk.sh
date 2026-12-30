#!/bin/bash
# 走路版：./walk.sh [--size 1600x900] [--spp 2]
cd "$(dirname "$0")"&&cmake -S . -B build >/dev/null&&cmake --build build -j6 >/dev/null&&exec ./build/walk "$@"
