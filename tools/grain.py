# 顆粒對比：grain.py 重製目錄 格,x0,y0,x1,y1 …：各頻帶標準差與平均色（原片／重製）
import sys,cv2,numpy as np
d=sys.argv[1]
for a in sys.argv[2:]:
    n,x0,y0,x1,y1=map(int,a.split(','));o=[]
    for q in (f'ref/f1080/{n:04d}.jpg',f'{d}/{n:04d}.png'):
        im=cv2.imread(q)[y0:y1,x0:x1].astype(np.float32);g=cv2.cvtColor(im,cv2.COLOR_BGR2GRAY);s=[g]+[cv2.GaussianBlur(g,(0,0),k) for k in (.8,1.6,3.2,6.4,13)]
        o.append((im.mean((0,1))[::-1].round().astype(int).tolist(),[round(float((s[i]-s[i+1])[8:-8,8:-8].std()),1) for i in range(5)],np.percentile(g,[2,50,98]).round().astype(int).tolist()))
    print(a,'\n  原',*o[0],'\n  重',*o[1])
