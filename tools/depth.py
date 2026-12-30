# 稠密深度（只供量測）：對每個參考格，先用純旋轉對位鄰格，再以 DIS 光流取對應，多視角三角測量，前後一致與重投影檢查
import cv2,numpy as np,sys,pathlib
sys.path.insert(0,'tools');import geo
out=pathlib.Path('out/depth');a,b,st=map(int,sys.argv[1:4]);out.mkdir(parents=True,exist_ok=True);cv2.setNumThreads(2)
P={i:(geo.R[i],geo.C[i]) for i in range(1200)};S=.5;f=geo.prm[0]*S;cx,cy=270.,480.;D=geo.D;W,H=540,960
Km=np.array([[f,0,cx],[0,f,cy],[0,0,1.]]);cache={}
def im(n):
    if n not in cache:
        if len(cache)>40:cache.pop(next(iter(cache)))
        g=cv2.imread(geo.img(n),0);g=cv2.resize(g,(W,H),interpolation=cv2.INTER_AREA);cache[n]=cv2.undistort(g,Km,D)
    return cache[n]
dis=cv2.DISOpticalFlow_create(cv2.DISOPTICAL_FLOW_PRESET_MEDIUM);dis.setFinestScale(0)
uu,vv=np.meshgrid(np.arange(W,dtype=np.float32),np.arange(H,dtype=np.float32));ray=np.stack([(uu-cx)/f,(vv-cy)/f,np.ones_like(uu)],-1)
for n in range(a,b,st):
    R0,C0=P[n];A=im(n);AA=np.zeros((H,W));bb=np.zeros((H,W));N=np.zeros((H,W));obs=[]
    for k in (-16,-11,-7,-4,4,7,11,16):
        if n+k not in P:continue
        R1,C1=P[n+k];Rr=R1@R0.T;Hm=Km@Rr@np.linalg.inv(Km);B=cv2.warpPerspective(im(n+k),Hm,(W,H),flags=cv2.INTER_LINEAR|cv2.WARP_INVERSE_MAP) # B(x)=I1(Hm x)
        vis=cv2.warpPerspective(np.full((H,W),255,np.uint8),Hm,(W,H),flags=cv2.INTER_NEAREST|cv2.WARP_INVERSE_MAP)>0
        F=dis.calc(A,B,None);G=dis.calc(B,A,None);x=uu+F[...,0];y=vv+F[...,1];bk=cv2.remap(G,x,y,cv2.INTER_LINEAR);ok=vis&(np.abs(F+bk).sum(-1)<1.2)&(cv2.remap(vis.astype(np.uint8),x,y,cv2.INTER_NEAREST)>0)
        # 旋轉對位後：x1 ~ X0 + t，t 為鏡頭 0 座標下的平移；z 滿足 (z*ray - c) 投影到 (x,y)
        c=R0@(C1-C0);qx,qy=(x-cx)/f,(y-cy)/f
        # (z rx - c0)/(z - c2)=qx -> z(rx-qx)=c0-qx c2
        a1=ray[...,0]-qx;b1=c[0]-qx*c[2];a2=ray[...,1]-qy;b2=c[1]-qy*c[2];w=ok.astype(float)
        AA+=w*(a1*a1+a2*a2);bb+=w*(a1*b1+a2*b2);N+=w;obs.append((c,x,y,ok))
    z=bb/np.maximum(AA,1e-12)
    for it in range(2): # 去離群重解
        AA=np.zeros((H,W));bb=np.zeros((H,W));N=np.zeros((H,W));E=np.zeros((H,W))
        for c,x,y,ok in obs:
            X=ray*z[...,None]-c;e=np.hypot(X[...,0]/X[...,2]*f+cx-x,X[...,1]/X[...,2]*f+cy-y);w=ok*(X[...,2]>1e-3)/(1+(e/.5)**2)**2
            qx,qy=(x-cx)/f,(y-cy)/f;a1=ray[...,0]-qx;b1=c[0]-qx*c[2];a2=ray[...,1]-qy;b2=c[1]-qy*c[2];AA+=w*(a1*a1+a2*a2);bb+=w*(a1*b1+a2*b2);N+=ok&(e<.8);E+=w*e
        z=bb/np.maximum(AA,1e-12)
    par=np.sqrt(AA)*f*np.abs(z) # 約略總視差(px)
    good=(N>=3)&(z>0)&(par>2.5);np.savez_compressed(out/f'{n:04d}.npz',z=np.where(good,z,0).astype(np.float32),n=N.astype(np.uint8));print(n,'%.2f'%good.mean(),flush=True)
