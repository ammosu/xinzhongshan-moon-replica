# 地面日照比例：原片與「葉片不投影」的重製相除，跨格求一致後輸出日照圖（只用於量測樹冠空隙位置）
# shadegap.py 正常重製目錄 無葉影目錄 輸出前綴 x0 x1 z0 z1 起格 迄格 間隔
import os;os.environ.setdefault("OPENBLAS_NUM_THREADS","2")
import sys,numpy as np,cv2,concurrent.futures as cf;cv2.setNumThreads(1);sys.path.insert(0,'tools');import geo,ground
a=sys.argv;d0,d1,out=a[1:4];x0,x1,z0,z1=map(float,a[4:8]);f0,f1,st=map(int,a[8:11]);s=20;W,H=int((x1-x0)*s),int((z1-z0)*s);X,Z=np.meshgrid(x0+(np.arange(W)+.5)/s,z0+(np.arange(H)+.5)/s);P=np.stack([X,ground.ev(ground.cA,X,Z),Z],-1).reshape(-1,3)
def job(n):
    uv,z=geo.proj(n,P);D=np.linalg.norm(P-geo.C[n],axis=1);k=(z>.3)&(D<11)&(uv[:,0]>6)&(uv[:,0]<1072)&(uv[:,1]>6)&(uv[:,1]<1912);i=np.flatnonzero(k)
    if len(i)<50:return None
    u=uv[i].astype(int);m=cv2.imread(f'out/scratch/dep/{n:04d}.png');q=m[u[:,1]//2,u[:,0]//2].astype(np.int64);z_=2.**((q[:,2]+q[:,1]*256+q[:,0]*65536)/800000.-4);ok=np.abs(z_-D[i])<.05*D[i]+.1;i=i[ok];u=u[ok];r=[]
    for p in (geo.img(n),f'{d0}/{n:04d}.png',f'{d1}/{n:04d}.png'):
        im=cv2.imread(p,0).astype(np.float32)
        if im.shape[1]!=1080:im=cv2.resize(im,(1080,1920))
        im=cv2.GaussianBlur(im,(0,0),5);r.append(im[u[:,1],u[:,0]])
    return n,i,np.log(r[0]/r[2]),np.log(r[1]/r[2]),1/D[i]
if __name__=='__main__':
    with cf.ProcessPoolExecutor(8) as ex:rs=[x for x in ex.map(job,range(f0,f1,st)) if x]
    A=np.full((len(rs),W*H),np.nan,np.float32);B=A.copy();w=np.zeros_like(A)
    for j,(n,i,ro,rm,v) in enumerate(rs):A[j,i]=ro;B[j,i]=rm;w[j,i]=v
    b=w.max(0);bad=w<b*.35;A[bad]=np.nan;B[bad]=np.nan;g=np.zeros(len(rs))
    with np.errstate(all='ignore'):
        import warnings;warnings.simplefilter('ignore')
        for it in range(12):
            S=np.nanmedian(A-g[:,None],0);g=np.nanmedian(A-S,1);g=np.nan_to_num(g)
        S=np.nanmedian(A-g[:,None],0);M=np.nanmedian(B,0)
    top=np.nanpercentile(S,92);S-=top;print('frame gains',[(r[0],round(float(x+top),2)) for r,x in zip(rs,g)])
    np.savez(out+'.npz',S=S.reshape(H,W).astype(np.float32),M=M.reshape(H,W).astype(np.float32),box=[x0,x1,z0,z1,s])
    def vis(q):
        q=q.reshape(H,W);im=np.nan_to_num(np.clip(np.exp(q),0,1.2)/1.2*255).astype(np.uint8);im=cv2.cvtColor(cv2.resize(im,None,fx=2,fy=2,interpolation=cv2.INTER_NEAREST),cv2.COLOR_GRAY2BGR)
        for x in range(int(x0),int(x1)+1):cv2.line(im,(int((x-x0)*2*s),0),(int((x-x0)*2*s),9999),(0,150,150),1);cv2.putText(im,str(x),(int((x-x0)*2*s)+2,12),0,.4,(0,0,255),1)
        for z in range(int(z0),int(z1)+1):cv2.line(im,(0,int((z-z0)*2*s)),(9999,int((z-z0)*2*s)),(0,150,150),1);cv2.putText(im,str(z),(2,int((z-z0)*2*s)-2),0,.4,(0,0,255),1)
        return im
    cv2.imwrite(out+'.png',np.hstack([vis(S),vis(M)]))
    v=np.exp(S[np.isfinite(S)]);print('hist',np.histogram(v,np.linspace(0,1.3,14))[0].tolist());v=np.exp(M[np.isfinite(M)]);print('mine',np.histogram(v,np.linspace(0,1.3,14))[0].tolist())
