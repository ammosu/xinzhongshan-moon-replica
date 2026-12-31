#!/usr/bin/env bash
# 讓一個 Opus 5.6（xhigh）持續把公園物件做細（PROMPT_DETAIL.md），累計工作滿 4 小時才收尾。由 systemd unit 啟動。
# 模型提早收工就用 --resume 接回；用量上限或 API 錯誤會等待重試，不算進工作時間。
set -uo pipefail
cd "$(dirname "$0")"; mkdir -p logs/detail
need=${WORK_MIN:-240}          # 至少工作幾分鐘
sidf=logs/detail/session_id; workf=logs/detail/worked_sec
[ -s "$sidf" ] || cat /proc/sys/kernel/random/uuid > "$sidf"
[ -s "$workf" ] || echo 0 > "$workf"
sid=$(cat "$sidf")
common=(--model claude-opus-5-6 --effort xhigh
  --strict-mcp-config --mcp-config '{"mcpServers":{}}' --setting-sources ""
  --tools "Bash,Read,Write,Edit,Glob,Grep" --allowedTools "Bash,Read,Write,Edit,Glob,Grep"
  --permission-mode acceptEdits --output-format stream-json --verbose)
log(){ echo "$(date '+%F %T') $*" | tee -a logs/detail/timing.txt; }
left(){ echo $(( need - $(cat "$workf")/60 )); }

# turn <訊息> <上限分鐘>；回傳 0 正常、1 出錯
turn(){
  local t0 used rc first out; out=logs/detail/turn.jsonl
  if [ -e logs/detail/started ]; then first=(--resume "$sid"); else first=(--session-id "$sid"); fi
  t0=$(date +%s)
  timeout "$2"m claude -p "$1" "${first[@]}" "${common[@]}" > "$out" 2>> logs/detail/run.err; rc=$?
  cat "$out" >> logs/detail/run.jsonl
  [ -s "$out" ] && grep -q '"type":"assistant"' "$out" && touch logs/detail/started
  used=$(( $(date +%s) - t0 ))
  local ok=0
  tail -n 5 "$out" | grep '"type":"result"' | grep -q '"is_error":false' && ok=1
  [ $rc -eq 124 ] && ok=1
  # 出錯但已經做了一陣子的，那段時間仍算工作
  if [ $ok = 1 ] || [ $used -gt 300 ]; then echo $(( $(cat "$workf") + used )) > "$workf"; fi
  log "turn rc=$rc ok=$ok $((used/60))m${used}s，累計 $(( $(cat "$workf")/60 ))/${need} 分"
  [ $ok = 1 ]
}

focus=("大象、娃娃、榕樹三個模型放進場景後的大小、朝向、顏色與近看" "聖誕樹與立牌、提袋汽水瓶糖果" "花圃、草皮、地面石粒、斑駁樹影" "指標柱、孔蓋、欄杆接頭、燈具、清潔車等固定設施" "停放的車與機車" "速度、顯存、遠近切換與移動中的閃爍" "從玩家視角全程滑一趟，抓近看最粗糙的十個物件")
# 硬碟低於 4 GB 就停，避免寫壞 session 與 commit
disk(){ local g; g=$(df -BG --output=avail . | tail -1 | tr -dc 0-9); [ "$g" -ge 4 ] || { log "硬碟只剩 ${g}GB，停止"; exit 3; }; }
fail=0; n=0
log "start session=$sid need=${need}m"
while [ "$(left)" -gt 0 ]; do
  disk
  if [ -e logs/detail/started ]; then
    f=${focus[$((n % ${#focus[@]}))]}
    msg="現在 $(date '+%H:%M')，累計工作 $(( $(cat "$workf")/60 )) 分鐘，還要至少 $(left) 分鐘才到 4 小時，請繼續，不要收工。規格在 PROMPT_DETAIL.md，先重讀。上一輪可能在工具執行到一半時中斷，先看 git status、git log 與 NOTES.md 把手上的改動收好。然後用玩家 1.5–4 公尺的距離截圖，用挑剔的眼光跟原片近拍並排，從最粗糙的物件開始改，改完再比對。這一輪請特別重看：$f。"
  else msg=$(cat PROMPT_DETAIL.md); fi
  if turn "$msg" $(( $(left) + 40 )); then fail=0; n=$((n+1)); else
    fail=$((fail+1)); s=$(( fail*120 )); [ $s -gt 1800 ] && s=1800
    log "出錯，$s 秒後重試：$(tail -n 1 logs/detail/turn.jsonl | grep -o '"result":"[^"]*"' | head -c 200)"; sleep $s
  fi
done
log "滿 4 小時，進入收尾"
for i in 1 2 3 4 5 6; do
  turn "現在 $(date '+%H:%M')，工作時間已滿，請收尾：不要再開新的大改動；確認乾淨建置、tools/keycheck.sh、tools/tests.sh、--bench 都過；用 xvfb-run 確認 walk.sh、skate.sh 能用；用 tools/deliver.sh 重做 out/tricks.mp4、out/ride_route.mp4、out/route_sheet.jpg，等錄影跑完並抽格看畫面；另外把主要物件的「原片／修改前／修改後」近拍拼成 out/detail_sheet.jpg；更新 README.md、NOTES.md；git commit。最後用繁體中文簡短回報成果與仍不像的地方。" 120 && break
  sleep 600
done
date -Is > logs/detail/DONE; log "end"
