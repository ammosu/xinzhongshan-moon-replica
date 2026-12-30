#!/usr/bin/env bash
# 讓一個 Opus 5.6（xhigh）持續還原影片，累計工作滿 6 小時才收尾。由 systemd unit 啟動。
# 模型提早收工就用 --resume 接回；用量上限或 API 錯誤會等待重試，不算進工作時間。
set -uo pipefail
cd "$(dirname "$0")"; mkdir -p logs
need=${WORK_MIN:-360}          # 至少工作幾分鐘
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
  grep -q '"type":"assistant"' "$out" && touch logs/started
  used=$(( $(date +%s) - t0 ))
  local ok=0
  tail -n 5 "$out" | grep '"type":"result"' | grep -q '"is_error":false' && ok=1
  [ $rc -eq 124 ] && ok=1
  # 出錯但已經做了一陣子的，那段時間仍算工作
  if [ $ok = 1 ] || [ $used -gt 300 ]; then echo $(( $(cat "$workf") + used )) > "$workf"; fi
  log "turn rc=$rc ok=$ok $((used/60))m${used}s，累計 $(( $(cat "$workf")/60 ))/${need} 分"
  [ $ok = 1 ]
}

focus=("鋪面：石粒大小與對比、色塊邊界、分割縫、反光，移動時會不會爬動" "清水模：水痕、模板縫、色差、邊角，近看像不像真的水泥"
  "樹與綠籬：葉片大小、疏密、枝條、透光與地上的光斑" "月球裝置、褐色高樓、白色老屋與公寓的形狀、窗戶與細節" "R9 出口：弧形柱、天窗、玻璃、海報、燈箱、電梯與室內暗部"
  "光線、天空、逐格曝光與手機色調" "走路版：離開原路徑左右 1–2 公尺、回頭看、蹲低看會不會露餡，碰撞與流暢度"
  "連續格的閃爍、爬動、鏡頭抖動與動態模糊" "不完美的細節：髒污、落葉、裂縫、修補、鏽痕、欄杆與小設施")
# 硬碟低於 4 GB 就停，避免寫壞 session 與 commit
disk(){ local g; g=$(df -BG --output=avail . | tail -1 | tr -dc 0-9); [ "$g" -ge 4 ] || { log "硬碟只剩 ${g}GB，停止"; exit 3; }; }
fail=0; n=0
log "start session=$sid need=${need}m"
while [ "$(left)" -gt 0 ]; do
  disk
  if [ -e logs/started ]; then
    f=${focus[$((n % ${#focus[@]}))]}
    msg="現在 $(date '+%H:%M')，累計工作 $(( $(cat "$workf")/60 )) 分鐘，還要至少 $(left) 分鐘才到 6 小時，請繼續優化，不要收工。先看 NOTES.md 與 git log 接續狀態，重新算關鍵格、做原片與成品的同鏡位並排圖並親自放大檢視，用挑剔的眼光重新列出最不像的地方，從最嚴重的開始改，改完再比對確認真的變好。這一輪請特別重看：$f。out/final.mp4 隨時保持最好的一版。"
  else msg=$(cat PROMPT.md); fi
  if turn "$msg" $(( $(left) + 40 )); then fail=0; n=$((n+1)); else
    fail=$((fail+1)); s=$(( fail*120 )); [ $s -gt 1800 ] && s=1800
    log "出錯，$s 秒後重試：$(tail -n 1 logs/turn.jsonl | grep -o '"result":"[^"]*"' | head -c 200)"; sleep $s
  fi
done
log "滿 6 小時，進入收尾"
for i in 1 2 3 4 5 6; do
  turn "現在 $(date '+%H:%M')，工作時間已滿 6 小時，請收尾：不要再開新的大改動；若最新版比 out/final.mp4 好，就完成正式算圖並覆蓋；重做 out/side_by_side.mp4；用 ffprobe 與抽格確認兩支影片都是 1200 格且畫面正常；確認 walk.sh 能用（xvfb-run 或 --bench 檢查）；更新 README.md 與 NOTES.md；git commit。正式算圖要等它跑完才結束。最後用繁體中文簡短回報成果與仍不像的地方。" 120 && break
  sleep 600
done
date -Is > logs/DONE; log "end"
