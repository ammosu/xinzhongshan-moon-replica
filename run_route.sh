#!/usr/bin/env bash
# 讓一個 Opus 5.6（xhigh）持續擴大走路／滑板範圍（PROMPT_ROUTE.md、PROMPT_TRICKS.md），累計工作滿 9 小時才收尾。由 systemd unit 啟動。
# 模型提早收工就用 --resume 接回；用量上限或 API 錯誤會等待重試，不算進工作時間。
set -uo pipefail
cd "$(dirname "$0")"; mkdir -p logs
need=${WORK_MIN:-540}          # 至少工作幾分鐘
sidf=logs/session_id; workf=logs/worked_sec
[ -s "$sidf" ] || cat /proc/sys/kernel/random/uuid > "$sidf"
[ -s "$workf" ] || echo 0 > "$workf"
sid=$(cat "$sidf")
common=(--model claude-opus-5-6 --effort xhigh
  --strict-mcp-config --mcp-config '{"mcpServers":{}}' --setting-sources ""
  --tools "Bash,Read,Write,Edit,Glob,Grep" --allowedTools "Bash,Read,Write,Edit,Glob,Grep"
  --permission-mode acceptEdits --output-format stream-json --verbose)
log(){ echo "$(date '+%F %T') $*" | tee -a logs/timing.txt; }
left(){ echo $(( need - $(cat "$workf")/60 )); }

# turn <訊息> <上限分鐘>；回傳 0 正常、1 出錯
turn(){
  local t0 used rc first out; out=logs/turn.jsonl
  if [ -e logs/started ]; then first=(--resume "$sid"); else first=(--session-id "$sid"); fi
  t0=$(date +%s)
  timeout "$2"m claude -p "$1" "${first[@]}" "${common[@]}" > "$out" 2>> logs/run.err; rc=$?
  cat "$out" >> logs/run.jsonl
  [ -s "$out" ] && grep -q '"type":"assistant"' "$out" && touch logs/started
  used=$(( $(date +%s) - t0 ))
  local ok=0
  tail -n 5 "$out" | grep '"type":"result"' | grep -q '"is_error":false' && ok=1
  [ $rc -eq 124 ] && ok=1
  # 出錯但已經做了一陣子的，那段時間仍算工作
  if [ $ok = 1 ] || [ $used -gt 300 ]; then echo $(( $(cat "$workf") + used )) > "$workf"; fi
  log "turn rc=$rc ok=$ok $((used/60))m${used}s，累計 $(( $(cat "$workf")/60 ))/${need} 分"
  [ $ok = 1 ]
}

focus=("全程連通與地面：從最南端滑到最北端，有沒有卡住、破洞、接縫落差" "南段 a 0–60 秒：路口、高架橋、聖誕樹廣場、電梯塔與台階" "南段 a 60–160 秒：花台與樹、指標柱、充氣娃娃廣場、長坡道與 R7 出口"
  "北段 a 238–308 秒與 b 0–18 秒：樹陣廣場、圓形磚樓、大階梯、燈飾拱廊" "北段 b 18–110 秒：中央矮牆、25 巷口、裝置、藍色大象與天橋" "北段 b 110–201 秒：看台、清水模牆、圓球燈樹群、雙連站出口、路口"
  "兩側樓房與店面：高度、立面、陽台、招牌，回頭看和往旁邊看會不會露餡" "樹：樹種、大小、位置、枝葉與地上的光影" "速度與載入時間，移動中的閃爍、殘影，滑板在台階與坡道上的手感" "滑板花式：照 PROMPT_TRICKS.md 逐條核對，重跑所有可磨邊與招式測試，親眼看板子有沒有穿模")
# 硬碟低於 4 GB 就停，避免寫壞 session 與 commit
disk(){ local g; g=$(df -BG --output=avail . | tail -1 | tr -dc 0-9); [ "$g" -ge 4 ] || { log "硬碟只剩 ${g}GB，停止"; exit 3; }; }
fail=0; n=0
log "start session=$sid need=${need}m"
while [ "$(left)" -gt 0 ]; do
  disk
  if [ -e logs/started ]; then
    f=${focus[$((n % ${#focus[@]}))]}
    msg="現在 $(date '+%H:%M')，累計工作 $(( $(cat "$workf")/60 )) 分鐘，還要至少 $(left) 分鐘才到 9 小時，請繼續，不要收工。任務規格在 PROMPT_ROUTE.md；使用者中途追加了滑板花式需求，寫在 PROMPT_TRICKS.md，內容 16:22 更新過（滑板手角色模型已放進 assets/rider/，直接用），請重新讀完並依裡面的順序做（還沒能玩之前優先做它）。上一輪可能是在工具執行到一半時被中斷，先看 git status 把手上的改動收好。先看 NOTES.md 的路段現況表與 git log 接續狀態；若還有路段是空的或不連通，先補那裡。否則重做全程並排圖（ref/route 與同鏡位算圖）親自看，用挑剔的眼光列出最不像、最露餡的路段，從最嚴重的開始改，改完再比對。這一輪請特別重看：$f。"
  else msg=$(cat PROMPT_ROUTE.md); fi
  if turn "$msg" $(( $(left) + 40 )); then fail=0; n=$((n+1)); else
    fail=$((fail+1)); s=$(( fail*120 )); [ $s -gt 1800 ] && s=1800
    log "出錯，$s 秒後重試：$(tail -n 1 logs/turn.jsonl | grep -o '"result":"[^"]*"' | head -c 200)"; sleep $s
  fi
done
log "滿 9 小時，進入收尾"
for i in 1 2 3 4 5 6; do
  turn "現在 $(date '+%H:%M')，工作時間已滿，請收尾：不要再開新的大改動；確認乾淨建置成功；確認影片版關鍵格與開工前逐位元相同；跑全程連通檢查、PROMPT_TRICKS.md 的花式測試與 --bench；確認 out/tricks.mp4 是用最新場景錄的；用 xvfb-run 確認 walk.sh、skate.sh 能用；錄 out/ride_route.mp4（從南到北整趟）並抽格看畫面正常；重做 out/route_sheet.jpg；更新 README.md、NOTES.md、data/signs_todo.csv；git commit。錄影要等它跑完才結束。最後用繁體中文簡短回報成果與仍不像的地方。" 120 && break
  sleep 600
done
date -Is > logs/DONE; log "end"
