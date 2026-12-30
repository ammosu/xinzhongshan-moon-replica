# 帶座標格線的放大裁切：gridcrop.py 輸出 影格,x0,y0,x1,y1,倍率[,格距] …（橫排）；影格以 @ 開頭時讀指定目錄的重製格
import sys,cv2,numpy as np;sys.path.insert(0,'tools');import geo
R=[]
for a in sys.argv[2:]:
    q=a.split(',');src=geo.img(int(q[0]) if q[0].isdigit() else q[0]) if '/' not in q[0] else q[0];x0,y0,x1,y1=map(int,q[1:5]);s=float(q[5]);st=int(q[6]) if len(q)>6 else 100
    im=cv2.imread(src);im=im[y0:y1,x0:x1];im=cv2.resize(im,None,fx=s,fy=s,interpolation=cv2.INTER_CUBIC if s>=1 else cv2.INTER_AREA)
    if st:
        for x in range(-(-x0//st)*st,x1,st):X=int((x-x0)*s);im[:,X]=(im[:,X]*.55+np.array([0,255,255])*.45).astype(np.uint8);cv2.putText(im,str(x),(X+2,12),0,.42,(0,0,255),1)
        for y in range(-(-y0//st)*st,y1,st):Y=int((y-y0)*s);im[Y]=(im[Y]*.55+np.array([0,255,255])*.45).astype(np.uint8);cv2.putText(im,str(y),(2,Y-2),0,.42,(0,0,255),1)
    R.append(im)
h=max(i.shape[0] for i in R);R=[cv2.copyMakeBorder(i,0,h-i.shape[0],0,6,cv2.BORDER_CONSTANT) for i in R]
cv2.imwrite(sys.argv[1],np.hstack(R),[1,92])
