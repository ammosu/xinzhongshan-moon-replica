# 放大並排：zoom.py 輸出 重製目錄 倍率 格,x0,y0,x1,y1 …；上原片、下重製（同座標）
import sys,cv2,numpy as np
o,d,s=sys.argv[1],sys.argv[2],float(sys.argv[3]);R=[]
for a in sys.argv[4:]:
    n,x0,y0,x1,y1=map(int,a.split(','));p=[]
    for q in (f'ref/f1080/{n:04d}.jpg',f'{d}/{n:04d}.png'):
        im=cv2.imread(q)
        if im.shape[1]!=1080:im=cv2.resize(im,(1080,1920))
        im=cv2.resize(im[y0:y1,x0:x1],None,fx=s,fy=s,interpolation=cv2.INTER_CUBIC if s>1 else cv2.INTER_AREA);cv2.putText(im,f'{n} {x0},{y0}',(5,18),0,.55,(0,0,255),1);p+=[im,np.full((4,im.shape[1],3),255,np.uint8)]
    R.append(np.vstack(p[:-1]))
H=max(r.shape[0] for r in R);R=[np.vstack([r,np.zeros((H-r.shape[0],r.shape[1],3),np.uint8)]) for r in R];cv2.imwrite(o,np.hstack(sum([[r,np.zeros((H,6,3),np.uint8)] for r in R],[])[:-1]))
