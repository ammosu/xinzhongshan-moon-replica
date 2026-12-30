#!/bin/bash
# 滑板版：./skate.sh [--chase 跟拍視角] [--mute] [--size 1600x900]
cd "$(dirname "$0")"&&exec ./walk.sh --skate "$@"
