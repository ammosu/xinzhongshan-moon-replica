# 俯視融合：稠密深度 → 10 公分高度圖；再把各格影像投到高度圖上成 2 公分正射圖（只供描線量測，不進成品）
import sys,numpy as np,cv2,concurrent.futures as cf;sys.path.insert(0,'tools');import geo,glob
from scipy.ndimage import distance_transform_edt,gaussian_filter,median_filter
X0,X1,Z0,Z1=-22.,12.,-60.,6.;G=.10;nx,nz=int((X1-X0)/G),int((Z1-Z0)/G)
uu,vv=np.meshgrid(np.arange(0,540,2),np.arange(0,960,2));uv=np.stack([uu*2+.5,vv*2+.5],-1).reshape(-1,2)
def pts(p):
    n=int(p[-8:-4]);z=np.load(p)['z'][::2,::2].ravel();q=cv2.undistortPoints(uv[:,None].astype(float),geo.K,geo.D)[:,0];Y=np.c_[q,np.ones(len(q))]*z[:,None];k=(z>0)
    return n,Y,k
def job(p):
    n,Y,k=pts(p);sc=float(geo.w['SC']) if not DS else 1.;X=(Y*sc)@geo.R[n]+geo.C[n];r=np.hypot(*(X-geo.C[n])[:,[0,2]].T);k&=(r<9)&(X[:,1]<geo.C[n][1]+.3)&(X[:,1]>geo.C[n][1]-3.2);return X[k].astype(np.float32)
DS=True  # depth.py 已用世界座標鏡頭，單位即公尺
if __name__=='__main__':
    F=sorted(glob.glob('out/depth/*.npz'))
    with cf.ProcessPoolExecutor(8) as ex:P=np.concatenate(list(ex.map(job,F)))
    ix=((P[:,0]-X0)/G).astype(int);iz=((P[:,2]-Z0)/G).astype(int);k=(ix>=0)&(iz>=0)&(ix<nx)&(iz<nz);P=P[k];c=iz[k]*nx+ix[k];o=np.lexsort((P[:,1],c));c=c[o];y=P[o,1]
    st=np.flatnonzero(np.r_[True,c[1:]!=c[:-1]]);en=np.r_[st[1:],len(c)];cnt=en-st;H=np.full(nx*nz,np.nan);Hh=H.copy();ok=cnt>=8;H[c[st[ok]]]=y[(st+cnt*.25).astype(int)[ok]];Hh[c[st[ok]]]=y[(st+cnt*.9).astype(int)[ok]]
    H=H.reshape(nz,nx);Hh=Hh.reshape(nz,nx);np.savez('out/scratch/height.npz',H=H,Hh=Hh,X0=X0,Z0=Z0,G=G);print('覆蓋',np.isfinite(H).mean(),'點',len(P))
    v=np.clip((H+1.0)/3.,0,1);im=cv2.applyColorMap((np.nan_to_num(v)*255).astype(np.uint8),cv2.COLORMAP_TURBO);im[~np.isfinite(H)]=0
    # 等高線 10 公分
    q=np.floor(np.nan_to_num(H)/.1);im[1:,1:][(q[1:,1:]!=q[:-1,1:])|(q[1:,1:]!=q[1:,:-1])]//=2
    for i in range(0,1200,10):
        a,b=int((geo.C[i][0]-X0)/G),int((geo.C[i][2]-Z0)/G);cv2.circle(im,(a,b),1,(255,255,255),-1)
    cv2.imwrite('out/scratch/height.png',cv2.resize(im,None,fx=3,fy=3,interpolation=cv2.INTER_NEAREST))
