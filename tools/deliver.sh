#!/bin/bash
# 重做交付檔：tools/deliver.sh record|ride|demo|sheet
#   record  同時錄兩支原始檔到 out/scratch/（約 3 分鐘，記憶體合計約 9 GB，期間不要再開別的走路版）
#   ride    兩段式壓縮成 out/ride_route.mp4（約 30 MB）
#   demo    兩段式壓縮成 out/tricks.mp4
#   sheet   重算 58 個同鏡位畫面，拼成 out/route_sheet.jpg（左原片、右成品，約每 10 公尺一組）
cd "$(dirname "$0")/.."||exit 1;t=out/scratch;mkdir -p $t
C="-pix_fmt yuv420p -colorspace bt709 -color_primaries bt709 -color_trc bt709 -c:v libx264 -preset slow -threads 5"
two(){ # 來源 輸出 位元率 上限 緩衝 聲音 濾鏡
 ffmpeg -v error -y -i $1 -vf $7 $C -b:v $3 -maxrate $4 -bufsize $5 -pass 1 -passlogfile $t/p_$(basename $2 .mp4) -an -f null /dev/null&&
 ffmpeg -v error -y -i $1 -vf $7 $C -b:v $3 -maxrate $4 -bufsize $5 -pass 2 -passlogfile $t/p_$(basename $2 .mp4) -c:a aac -b:a $6 -movflags +faststart $2;}
case $1 in
record) ./build/walk --ride $t/ride_hq.mp4 --size 1280x720 >$t/ride.log 2>&1 & a=$!;./build/walk --demo $t/demo_hq.mp4 --size 1280x720 >$t/demo_rec.log 2>&1 & b=$!;wait $a;x=$?;wait $b;y=$?;echo "離開碼 $x $y";[ $x$y = 00 ];;
ride) two $t/ride_hq.mp4 out/ride_route.mp4 1500k 3800k 7000k 96k hqdn3d=1.2:1.2:3:3;;
demo) two $t/demo_hq.mp4 out/tricks.mp4 5000k 9000k 14000k 160k null;;
sheet) A=a_0001,a_0018,a_0034,a_0053,a_0070,a_0087,a_0104,a_0119,a_0135,a_0150,a_0169,a_0185,a_0200,a_0215,a_0230,a_0245,a_0261,a_0276,a_0292,a_0323,a_0342,a_0360,a_0377,a_0393,a_0408,a_0423,a_0438,a_0453,a_0468
 B=a_0488,a_0507,a_0524,a_0540,a_0555,a_0570,a_0592,a_0609,b_0009,b_0025,b_0039,b_0055,b_0071,b_0093,b_0118,b_0133,b_0149,b_0166,b_0182,b_0198,b_0214,b_0223,b_0250,b_0277,b_0294,b_0314,b_0334,b_0351,b_0366
 .venv/bin/python tools/route_cmp.py $t/rs1.jpg $A 324 32 5 & a=$!;.venv/bin/python tools/route_cmp.py $t/rs2.jpg $B 324 32 5 & b=$!;wait $a&&wait $b||exit 1
 .venv/bin/python - <<'E'
import cv2,numpy as np
h=324*16//9;T=[]
for f in('rs1','rs2'):
    a=cv2.imread(f'out/scratch/{f}.jpg');W=a.shape[1]//5;T+=[a[r*h:(r+1)*h,c*W:(c+1)*W] for r in range(6) for c in range(5)][:29]
while len(T)%8:T.append(T[0]*0)
s=np.vstack([np.hstack(T[i:i+8]) for i in range(0,len(T),8)]);print(s.shape,cv2.imwrite('out/route_sheet.jpg',s,[1,86]))
E
;;
*) sed -n 2,6p "$0";exit 1;;
esac
