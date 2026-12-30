# 招牌貼圖

由 `tools/cut_signs.py` 從 Google AI Studio「Nano Banana 3」產生的版面圖裁出（2026-12-30）。
產生時以影片截圖和 Google 街景的招牌局部當參考；參考圖與原始大圖在 `ref/signs/`，不進版控。
程式用 `Canvas::art()`／`fit()` 讀取，缺檔時退回字型繪製。

- 照實際招牌重畫：`law_*`、`coffee`、`notary`、`r9cafe`、`guobin_box`、`iris`、`smile`、`yibox`、`planb`、`fabu`、`ft_disc`、`win1–8`、`r9_hang`、`elev_*`、`giveway`、`rules`、`notice`、`nolean`、`nightbus`、`hydrant`、`box_*`
- 部分字看不清、屬推測：`coffee` 右側小字、`law_*liang` 的「亮遠」、`guobin_box` 小字；`rules`、`notice`、`nolean` 的內文小字是無意義的填充
- 虛構店名（影片沒拍到的街面）：`shop00–15`，`v` 結尾是重排成的直招
