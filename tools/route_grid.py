#!/usr/bin/env python3
"""把幾格原片加上畫素座標尺排成一張，方便讀座標量測。
用法：route_grid.py 輸出.jpg a_0540,a_0588,… [每列幾張=4] [每張寬=540] [x0 y0 x1 y1 裁切，原片畫素]"""
import sys,cv2,numpy as np
o,fs=sys.argv[1],sys.argv[2].split(',');n=int(sys.argv[3]) if len(sys.argv)>3 else 4;w=int(sys.argv[4]) if len(sys.argv)>4 else 540
c=list(map(int,sys.argv[5:9])) if len(sys.argv)>8 else [0,0,1080,1920];s=w/(c[2]-c[0]);h=int((c[3]-c[1])*s);R=[]
st=100 if s<.7 else 50 if s<1.4 else 20
for f in fs:
    g=cv2.imread(f'ref/route/{f}.jpg')
    if g is None:print('沒有',f);continue
    a=cv2.resize(g[c[1]:c[3],c[0]:c[2]],(w,h),interpolation=cv2.INTER_AREA if s<1 else cv2.INTER_CUBIC)
    for k in range((c[0]//st+1)*st,c[2],st):x=int((k-c[0])*s);cv2.line(a,(x,0),(x,5),(0,255,255),1);cv2.putText(a,str(k),(x-10,15),0,.32,(0,255,255),1)
    for k in range((c[1]//st+1)*st,c[3],st):y=int((k-c[1])*s);cv2.line(a,(0,y),(5,y),(0,255,255),1);cv2.putText(a,str(k),(7,y+4),0,.32,(0,255,255),1)
    cv2.putText(a,f,(w//2-40,40),0,.7,(0,0,255),2);R.append(a)
while len(R)%n:R.append(np.zeros_like(R[0]))
cv2.imwrite(o,np.vstack([np.hstack(R[i:i+n]) for i in range(0,len(R),n)]))
