#!/bin/sh
# 稠密深度平行算：4 個程序、每個 2 執行緒
for i in 0 1 2 3; do .venv/bin/python tools/depth.py $((i*300)) $((i*300+300)) ${1:-10} & done; wait
