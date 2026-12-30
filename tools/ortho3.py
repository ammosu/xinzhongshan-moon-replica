# 用平滑地面模型重做正射圖（1 公分）。ortho3.py 輸出 x0 x1 z0 z1 每公尺像素 層 [最遠距離] [影格清單]；附格線
import os;os.environ.setdefault("OPENBLAS_NUM_THREADS","3")
import sys,numpy as np,cv2;cv2.setNumThreads(3);sys.path.insert(0,"tools");import geo,ground
a=sys.argv;x0,x1,z0,z1,s=map(float,a[2:7]);lay=a[7];FAR=float(a[8]) if len(a)>8 else 9.;fr=[int(v) if v.isdigit() else v for v in a[9].split(',')] if len(a)>9 else list(range(0,1200,20))
grid=len(a)<=10
W,H=int((x1-x0)*s),int((z1-z0)*s);X,Z=np.meshgrid(x0+(np.arange(W)+.5)/s,z0+(np.arange(H)+.5)/s);Y=ground.ev(ground.cA if lay=='A' else ground.cB,X,Z);P=np.stack([X,Y,Z],-1).reshape(-1,3)
best=np.zeros((H,W),np.float32);col=np.zeros((H,W,3),np.uint8);dc={}
for n in fr:
    C=geo.C[n]
    if np.hypot(C[0]-np.clip(C[0],x0,x1),C[2]-np.clip(C[2],z0,z1))>FAR:continue
    uv,z=geo.proj(n,P);d=np.linalg.norm(P-C,axis=1);ok=(z>.25)&(d<FAR)&(uv[:,0]>4)&(uv[:,0]<1075)&(uv[:,1]>4)&(uv[:,1]<1915);u=np.where(ok,uv[:,0],0).astype(np.float32);v=np.where(ok,uv[:,1],0).astype(np.float32)
    if isinstance(n,int):
        k=min(1190,round(n/10)*10)
        if k==n:
            D=np.load(f'out/depth/{k:04d}.npz')['z'];dz=D[(v/2).astype(int),(u/2).astype(int)];ok&=(dz==0)|(np.abs(dz-z)<.05+.04*z)
        elif len(fr)>20:continue
    w=np.where(ok,(C[1]-P[:,1]).clip(.02)/d**3,0).astype(np.float32).reshape(H,W);k=w>best
    if k.any():im=cv2.imread(geo.img(n));t=cv2.remap(im,u.reshape(H,W),v.reshape(H,W),cv2.INTER_LINEAR);best[k]=w[k];col[k]=t[k]
if grid:
    for x in range(int(np.ceil(x0)),int(x1)+1):cv2.line(col,(int((x-x0)*s),0),(int((x-x0)*s),H),(0,120,120),1);cv2.putText(col,str(x),(int((x-x0)*s)+2,12),0,.45,(0,0,255),1)
    for z in range(int(np.ceil(z0)),int(z1)+1):cv2.line(col,(0,int((z-z0)*s)),(W,int((z-z0)*s)),(0,120,120),1);cv2.putText(col,str(z),(2,int((z-z0)*s)-2),0,.45,(0,0,255),1)
cv2.imwrite(a[1],col)
