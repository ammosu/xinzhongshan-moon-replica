#!/bin/bash
# 走路／滑板版的全部自動測試：道具位置、連通、雙向滑行、動作、姿勢、可磨邊（同一個行程、場景只載入一次）。完整紀錄在 out/scratch/tests.log
cd "$(dirname "$0")/.."||exit 1;mkdir -p out/scratch
taskset -c 0-9 ./build/walk --tricks tests >out/scratch/tests.log 2>&1;r=$?
grep -E "✗|動作測試：|可磨邊：|可跳落差：|超出|![0-9]|滑到底|卡住|連通|撞到|計分：|地點挑戰：|撞牆測試|著地腳測試|蹬地測試|樓梯測試|斜著或|總結" out/scratch/tests.log|cut -c1-190;[ $r = 0 ]||echo "結束碼 $r";exit $r
