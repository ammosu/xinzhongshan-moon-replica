# 主要物件近拍總表：同一鏡位的 原片／修改前／修改後，裁同一塊，拼成 out/detail_sheet.jpg
# detail_sheet.py 改前資料夾 改後資料夾：資料夾裡是 render --walkscene --cams out/sfm/route_cams.txt --list … --width 1080 的畫面
# detail_sheet.py list：印出要算的格號（給 --list 用）
import sys;sys.path.insert(0,'tools')
import cv2,numpy as np
from PIL import Image,ImageDraw,ImageFont
from route_cmp import ID
# 名稱、格、裁切框（1080×1920 座標：左 上 寬；框是正方形）
S=[('聖誕樹','a_0038',60,120,960),('聖誕樹近看','a_0054',300,240,780),('充氣娃娃','a_0224',0,300,700),('清潔車與斜牆','a_0240',220,520,760),
('大榕樹','a_0322',250,60,830),('撐傘人偶','a_0334',80,480,860),('電梯前花台','a_0352',0,180,1080),('合照框','a_0488',0,300,1080),('矮凳與變葉木','a_0508',0,560,1000),
('提袋與汽水瓶','b_0156',0,430,960),('糖果與花圃','b_0162',0,560,1080),('藍色大象','b_0190',0,480,640),('指標石柱','b_0198',460,400,620),
('香菇與天橋','b_0216',0,860,1000),('計程車','b_0396',0,820,1080),('花圃與路邊車','b_0130',0,480,1080),('樹穴與鋪面','b_0324',0,520,1080),('同心鋪面帶','b_0360',0,800,1080)]
if __name__=='__main__':
    if sys.argv[1]=='list':print(','.join(str(ID[s[1]]) for s in S));sys.exit()
    w=400;c=3;g=14;t=40;F=ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc',26);R=(len(S)+c-1)//c
    o=Image.new('RGB',(c*(3*w+g)+g,R*(w+t+g)+g+44),(24,24,26));D=ImageDraw.Draw(o);D.text((g,8),'每組由左到右：原片／修改前／修改後（同一鏡位、同一裁切，只調整體亮度）',font=F,fill=(235,235,235))
    for i,(n,k,x,y,q) in enumerate(S):
        A=cv2.imread(f'ref/route/{k}.jpg');A=cv2.resize(A,(1080,1920),interpolation=cv2.INTER_AREA)[y:y+q,x:x+q];I=[A]
        for d in sys.argv[1:3]:
            B=cv2.imread(f'{d}/{ID[k]:04d}.png')[y:y+q,x:x+q];m=(A.mean(2)>12)&(A.mean(2)<235)&(B.mean(2)>6);I.append((B*np.clip(np.median(A.mean(2)[m]/B.mean(2)[m]),.6,1.7)).clip(0,255).astype(np.uint8))
        X,Y=g+i%c*(3*w+g),44+g+i//c*(w+t+g);D.text((X,Y),f'{n}（{k}）',font=F,fill=(255,214,90))
        for j,B in enumerate(I):o.paste(Image.fromarray(cv2.resize(B,(w-4,w-4),interpolation=cv2.INTER_AREA)[...,::-1]),(X+j*w,Y+t))
    o.save('out/detail_sheet.jpg',quality=90);print(o.size)
