#!/bin/bash
# 走路版截圖拼成一張：tools/shots.sh 輸出.jpg 每列幾張 "x z 方位 仰角 …"
o=$1;n=$2;export VK_DRIVER_FILES=${VK_DRIVER_FILES:-/usr/share/vulkan/icd.d/nvidia_icd.json};d=$(mktemp -d out/scratch/sh.XXXX)
taskset -c 0-7 ./build/walk --size ${S:-960x540} --hold ${H:-50} --shot "$d/%02d.png" "$3" 2>&1 | grep -E "站不住|walk:"
.venv/bin/python - "$o" "$n" "$d" <<'P'
import cv2,sys,glob,numpy as np
o,n,d=sys.argv[1],int(sys.argv[2]),sys.argv[3];a=[cv2.imread(f) for f in sorted(glob.glob(d+'/*.png'))]
while len(a)%n:a.append(np.zeros_like(a[0]))
cv2.imwrite(o,np.vstack([np.hstack(a[i:i+n]) for i in range(0,len(a),n)]),[1,90])
P
rm -r "$d"
