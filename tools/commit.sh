#!/bin/bash
# 測試（tools/tests.sh）與影片版檢查全過才 commit：tools/commit.sh "訊息"
cd "$(dirname "$0")/.."||exit 1
cmake --build build -j4 2>&1|grep -E "error|FAILED|\*\*\*"&&{ echo "建置失敗，沒有 commit";exit 1;}
[ -n "$NOTEST" ]||tools/tests.sh||{ echo "走路／滑板測試沒過，沒有 commit";exit 1;}   # 只改文件時可設 NOTEST=1
r=$(tools/keycheck.sh);echo "$r"
[ "$(grep -c 相同 <<<"$r")" = 3 ]&&grep -q "關鍵格相同 8/8"<<<"$r"&&! grep -q FAILED<<<"$r"||{ echo "影片版檢查沒過，沒有 commit";exit 1;}
git add -A&&[ "$(git diff --cached --name-only|grep -cE '^(out|ref)/')" = 0 ]&&git commit -qm "$1

Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>"&&git log --oneline|head -1
