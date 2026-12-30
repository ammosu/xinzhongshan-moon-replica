#!/usr/bin/env python3
"""把幾格原片投影到水平面，疊成俯視圖（只供量測描輪廓）。
用法：route_top.py 輸出.png x0 x1 z大 z小 高度y 每公尺畫素 b_0078,b_0084,…  （每點取離鏡頭最近、俯角夠大的格的中位數）"""
import sys;sys.path.insert(0,'tools')
import geo,numpy as np,cv2
o=sys.argv[1];x0,x1,z0,z1,y,s=map(float,sys.argv[2:8]);fs=sys.argv[8].split(',')
W,H=int((x1-x0)*s),int((z0-z1)*s);gx,gz=np.meshgrid(x0+(np.arange(W)+.5)/s,z0-(np.arange(H)+.5)/s);P=np.stack([gx,np.full_like(gx,y),gz],-1).reshape(-1,3)
L=[];Q=[]
for f in fs:
    im=cv2.imread(f'ref/route/{f}.jpg');k='r:'+f
    if im is None or k not in geo.C:print('沒有',f);continue
    uv,d=geo.proj(k,P);uv=uv.astype(np.float32);ok=(uv[:,0]>8)&(uv[:,0]<1072)&(uv[:,1]>8)&(uv[:,1]<1912)&(d>.3)
    a=cv2.remap(im,uv[:,0].reshape(H,W),uv[:,1].reshape(H,W),cv2.INTER_LINEAR).astype(np.float32)
    r=np.linalg.norm(P[:,[0,2]]-geo.C[k][[0,2]],axis=1);q=np.where(ok&(r<(geo.C[k][1]-y)*7),r,1e9).reshape(H,W)
    m=q<1e8
    if m.sum()>50:   # 各格曝光拉齊
        g=np.median(a[m],0);a=a*(np.array([128,128,128])/np.maximum(g,1))**.75
    L.append(a);Q.append(q)
L=np.array(L);Q=np.array(Q);n=min(5,len(L));idx=np.argsort(Q,0)[:n];A=np.take_along_axis(L,idx[...,None],0);B=np.take_along_axis(Q,idx,0);A[B>1e8]=np.nan
with np.errstate(all='ignore'):R=np.nanmedian(A,0)
R=np.nan_to_num(R,nan=30).clip(0,255).astype(np.uint8)
if len(sys.argv)>9:   # 第 9 個參數：加強對比
    g=cv2.cvtColor(cv2.bilateralFilter(R,9,40,5),cv2.COLOR_BGR2LAB);g[...,0]=cv2.createCLAHE(3.0,(6,6)).apply(g[...,0]);R=cv2.cvtColor(g,cv2.COLOR_LAB2BGR)
for v in np.arange(np.ceil(x0),x1,1):a=int((v-x0)*s);cv2.line(R,(a,0),(a,H),(0,200,255) if v%5==0 else (90,140,140),1);cv2.putText(R,str(int(v)),(a+1,10),0,.33,(0,255,255),1)
for v in np.arange(np.floor(z0),z1,-1):b=int((z0-v)*s);cv2.line(R,(0,b),(W,b),(0,200,255) if v%5==0 else (90,140,140),1);cv2.putText(R,str(int(v)),(1,b-2),0,.33,(0,255,255),1)
cv2.imwrite(o,R)
