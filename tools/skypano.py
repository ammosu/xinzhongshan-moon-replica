# 天空全景量測：把各格天空畫素攤到（方位, 仰角）格網取中位數。輸出 out/scratch/pano.npz/.png（只供擬合雲的橢圓參數）
import sys,numpy as np,cv2,concurrent.futures as cf;sys.path.insert(0,'tools');import geo
A0,A1,E0,E1,S=-110,110,-2,75,6   # 每度 S 格
W=(A1-A0)*S;H=(E1-E0)*S;cv2.setNumThreads(1)
a,e=np.meshgrid(np.radians((np.arange(W)+.5)/S+A0),np.radians(E1-(np.arange(H)+.5)/S));d=np.stack([np.cos(e)*np.sin(a),np.sin(e),-np.cos(e)*np.cos(a)],-1).reshape(-1,3)
def job(n):
    im=cv2.imread(geo.img(n));im=cv2.GaussianBlur(im,(0,0),2.5);m=cv2.imread(f'out/scratch/dep/{n:04d}.png');sk=((m[...,0]>=210)&(m[...,1]<60)).astype(np.uint8);sk=cv2.erode(sk,np.ones((7,7)));uv,z=geo.proj(n,geo.C[n]+d*1000);ok=(z>1)&(uv[:,0]>4)&(uv[:,0]<1075)&(uv[:,1]>4)&(uv[:,1]<1915);r=np.full((H*W,3),np.nan,np.float32);i=np.flatnonzero(ok);u=uv[i].astype(int);k=sk[u[:,1]//2,u[:,0]//2]>0;i=i[k];u=u[k];c=im[u[:,1],u[:,0]].astype(np.float32)
    good=(c[:,0]>120)&(c[:,0]>=c[:,2]-6);r[i[good]]=c[good];return r.reshape(H,W,3)
if __name__=='__main__':
    fr=list(range(0,1200,24))
    with cf.ProcessPoolExecutor(10) as ex:R=np.stack(list(ex.map(job,fr)))
    c=np.sum(np.isfinite(R[...,0]),0)
    with np.errstate(all='ignore'):M=np.nanpercentile(R,60,axis=0) if 0 else np.nanmedian(R,0)
    M[c<1]=np.nan;np.savez('out/scratch/pano.npz',M=M.astype(np.float32),c=c);im=np.nan_to_num(M,nan=0).astype(np.uint8)
    for k in range(-100,111,10):x=(k-A0)*S;cv2.line(im,(x,0),(x,H),(0,0,255) if k==0 else (0,0,120),1);cv2.putText(im,str(k),(x+2,H-6),0,.45,(0,255,255),1)
    for k in range(0,75,10):y=(E1-k)*S;cv2.line(im,(0,y),(W,y),(0,0,120),1);cv2.putText(im,str(k),(4,y-3),0,.45,(0,255,255),1)
    cv2.imwrite('out/scratch/pano.png',im)
