# 地面明暗正射對照：左原片、右重製（各格加權中位數）。shade.py 輸出 重製目錄 x0 x1 z0 z1 每公尺像素 起格 迄格 間隔
import os;os.environ.setdefault("OPENBLAS_NUM_THREADS","2")
import sys,numpy as np,cv2,concurrent.futures as cf;cv2.setNumThreads(1);sys.path.insert(0,'tools');import geo,ground
a=sys.argv;out,d=a[1:3];x0,x1,z0,z1,s=map(float,a[3:8]);f0,f1,st=map(int,a[8:11]);W,H=int((x1-x0)*s),int((z1-z0)*s);X,Z=np.meshgrid(x0+(np.arange(W)+.5)/s,z0+(np.arange(H)+.5)/s);P=np.stack([X,ground.ev(ground.cA,X,Z),Z],-1).reshape(-1,3)
def job(n):
    uv,z=geo.proj(n,P);D=np.linalg.norm(P-geo.C[n],axis=1);k=(z>.3)&(D<13)&(uv[:,0]>3)&(uv[:,0]<1076)&(uv[:,1]>3)&(uv[:,1]<1916);i=np.flatnonzero(k);r=[]
    if len(i)<50:return None
    m=cv2.imread(f'out/scratch/dep/{n//12*12:04d}.png') if n%12==0 else None;u=uv[i].astype(int)
    for p in (geo.img(n),f'{d}/{n:04d}.png'):
        im=cv2.imread(p)
        if im is None:r.append(None);continue
        if im.shape[1]!=1080:im=cv2.resize(im,(1080,1920))
        im=cv2.GaussianBlur(im,(0,0),3);r.append(im[u[:,1],u[:,0]])
    if m is not None:
        q=m[u[:,1]//2,u[:,0]//2].astype(np.int64);z_=2.**((q[:,2]+q[:,1]*256+q[:,0]*65536)/800000.-4);ok=np.abs(z_-D[i])<.05*D[i]+.1;i=i[ok];r=[None if x is None else x[ok] for x in r];D=D
    return i,r,1/D[i]
if __name__=='__main__':
    fr=list(range(f0,f1,st));R=[]
    with cf.ProcessPoolExecutor(8) as ex:rs=[x for x in ex.map(job,fr) if x]
    for q in (0,1):
        A=np.full((len(rs),W*H,3),np.nan,np.float32);w=np.zeros((len(rs),W*H),np.float32)
        for j,(i,r,v) in enumerate(rs):
            if r[q] is not None:A[j,i]=r[q];w[j,i]=v
        b=w.max(0);A[w<b*.6]=np.nan
        with np.errstate(all='ignore'):M=np.nan_to_num(np.nanmedian(A,0)).reshape(H,W,3).astype(np.uint8)
        for x in range(int(np.ceil(x0)),int(x1)+1):cv2.line(M,(int((x-x0)*s),0),(int((x-x0)*s),H),(0,140,140) if x%2 else (0,200,200),1);cv2.putText(M,str(x),(int((x-x0)*s)+2,12),0,.4,(0,0,255),1)
        for z in range(int(np.ceil(z0)),int(z1)+1):cv2.line(M,(0,int((z-z0)*s)),(W,int((z-z0)*s)),(0,140,140) if z%2 else (0,200,200),1);cv2.putText(M,str(z),(2,int((z-z0)*s)-2),0,.4,(0,0,255),1)
        R+=[M,np.full((H,8,3),255,np.uint8)]
    cv2.imwrite(out,np.hstack(R[:-1]))
