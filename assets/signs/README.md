# 招牌貼圖

由 `tools/cut_signs.py` 從 Google AI Studio「Nano Banana 3」產生的版面圖裁出（2026-12-30）。
產生時以影片截圖和 Google 街景的招牌局部當參考；參考圖與原始大圖在 `ref/signs/`，不進版控。
程式用 `Canvas::art()`／`fit()` 讀取，缺檔時退回字型繪製。

- 照實際招牌重畫：`law_*`、`coffee`、`notary`、`r9cafe`、`guobin_box`、`iris`、`smile`、`yibox`、`planb`、`fabu`、`ft_disc`、`win1–8`、`r9_hang`、`elev_*`、`giveway`、`rules`、`notice`、`nolean`、`nightbus`、`hydrant`、`box_*`
- 部分字看不清、屬推測：`coffee` 右側小字、`law_*liang` 的「亮遠」、`guobin_box` 小字；`rules`、`notice`、`nolean` 的內文小字是無意義的填充
- 虛構店名（影片沒拍到的街面）：`shop00–15`，`v` 結尾是重排成的直招

## 全程路線（2026-12-31，`tools/cut_signs2.py`）

- 照影片字體重畫：`smoking_area`、`dir_r8`、`dir_r7`、`mooi_hair`、`mooi_food`、`kanpai`、`green_tea`、`xmas_arrow1`、`xmas_arrow2`、`xmas_arrow3`、`levis_red`、`levis_red2`、`corner_c`、`infini`、`willmusic_w`、`klassic`、`zheli_cafe`、`shop_nana`、`aopia`、`in_circle`、`r10`、`r10_n`、`cafe_pylon`、`lane_noodle`、`board_red`、`cookie886`、`luosifu`、`luosifu_neon`、`mbs_red`、`chen_noodle`、`fruit_market`、`genmai`、`flower_shop`、`hearing_hongyun`、`clinic_tongren`、`hearing_boshi`、`phone_jiesheng`、`shoe_repair`、`greedy`、`top3c`
- 推測：`lane_noodle` 末字、`infini` 字尾、`mooi_food` 兩側插圖、`luosifu` 人物插圖、`willmusic_w` 小字；電話一律不畫
