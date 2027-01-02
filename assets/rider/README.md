# rider.glb（2026-12-30）

原創虛構的滑板手。單一網格兩個材質：0 身體、1 頭與安全帽，各有 2048² 底色與粗糙度貼圖。約 6.1 萬頂點、7.9 萬面。
y 向上、面向 −z、腳底在 y＝0、身高 1.72 公尺、A 字站姿；角色的左手在 −x。
21 根骨頭：hips, spine, chest, neck, head, l_/r_ 的 shoulder, upperarm, forearm, hand, thigh, shin, foot, toe。每頂點最多 4 個權重。
手指沒有骨頭。原始檔與產生腳本在 `../xinzhongshan-moon-rider/`。`design.png` 是設計圖。
小腿以下的權重再用 `tools/rider_skin.py` 修過（2027-01-02）：鞋子跟腳掌、褲管跟小腿。
