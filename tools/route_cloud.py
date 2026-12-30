#!/usr/bin/env python3
"""點雲俯視圖（帶原色）：route_cloud.py x0 x1 z大 z小 y低 y高 每公尺畫素 輸出.png"""
import sys;sys.path.insert(0,'tools')
import geo,numpy as np,cv2
X=geo.XR;c=geo.__dict__.get('XRrgb');
if c is None:
    d=np.load('out/sfm/route.npz');c=d['rgb']
x0,x1,z0,z1,y0,y1=map(float,sys.argv[1:7]);s=float(sys.argv[7]);out=sys.argv[8]
m=(X[:,0]>x0)&(X[:,0]<x1)&(X[:,2]<z0)&(X[:,2]>z1)&(X[:,1]>y0)&(X[:,1]<y1);P=X[m];q=c[m]
W=int((x1-x0)*s);H=int((z0-z1)*s);im=np.full((H,W,3),40,np.uint8)
for p,k in zip(P,q):
    a=int((p[0]-x0)*s);b=int((z0-p[2])*s);cv2.circle(im,(a,b),1,tuple(int(v) for v in k[::-1]),-1)
for v in np.arange(np.ceil(x0/5)*5,x1,5):a=int((v-x0)*s);cv2.line(im,(a,0),(a,H),(70,70,70),1);cv2.putText(im,str(int(v)),(a+2,10),0,.35,(0,255,255),1)
for v in np.arange(np.floor(z0/5)*5,z1,-5):b=int((z0-v)*s);cv2.line(im,(0,b),(W,b),(70,70,70),1);cv2.putText(im,str(int(v)),(2,b-2),0,.35,(0,255,255),1)
E2=[geo.C[k] for k in geo.C if str(k).startswith('r:')]
for e in E2:
    a=int((e[0]-x0)*s);b=int((z0-e[2])*s)
    if 0<=a<W and 0<=b<H: im[b,a]=(0,0,255)
cv2.imwrite(out,im);print(len(P))
