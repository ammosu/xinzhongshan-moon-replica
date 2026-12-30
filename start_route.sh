#!/usr/bin/env bash
# 啟動或接續：./start_route.sh　停止：systemctl --user stop xinzhongshan-moon-route
cd "$(dirname "$0")"
systemd-run --user --collect --unit=xinzhongshan-moon-route -p MemoryMax=14G -p MemorySwapMax=2G -p Nice=5 -p OOMPolicy=continue -p RuntimeMaxSec=16h \
  --setenv=PATH="$PATH" --setenv=HOME="$HOME" \
  --setenv=VK_DRIVER_FILES=/usr/share/vulkan/icd.d/nvidia_icd.json --setenv=BASH_MAX_TIMEOUT_MS=1800000 \
  -p WorkingDirectory="$PWD" -- "$PWD/${1:-run_route.sh}"
