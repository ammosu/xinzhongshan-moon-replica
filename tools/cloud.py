# 合併稠密點雲（只供量測，不進成品）：3 公分體素取平均，存 out/scratch/cloud.npz
import sys,numpy as np,cv2,glob,concurrent.futures as cf;sys.path.insert(0,'tools');import geo
uu,vv=np.meshgrid(np.arange(540),np.arange(960));uv=np.stack([uu*2+.5,vv*2+.5],-1).reshape(-1,2).astype(float);q=cv2.undistortPoints(uv[:,None],geo.K,geo.D)[:,0]
def job(p):
    n=int(p[-8:-4]);z=np.load(p)['z'];med=cv2.medianBlur(z,5);k=(z>0)&(np.abs(z-med)<.02*z+.01)&(z<30);im=cv2.imread(geo.img(n));im=cv2.resize(im,(540,960),interpolation=cv2.INTER_AREA)
    k=k.ravel();Z=z.ravel()[k];X=(np.c_[q[k],np.ones(k.sum())]*Z[:,None])@geo.R[n]+geo.C[n];c=im.reshape(-1,3)[k];w=1/Z**2;V=.03*(1+(Z>8)*1.+(Z>16)*2.)
    key=np.floor(X/V[:,None]).astype(np.int64);h=(key[:,0]&0xfffff)|((key[:,1]&0xfffff)<<20)|((key[:,2]&0xfffff)<<40);o=np.argsort(h,kind='stable');s=np.flatnonzero(np.r_[True,h[o][1:]!=h[o][:-1]]);W=np.add.reduceat(w[o],s)
    return (np.add.reduceat(X[o]*w[o,None],s)/W[:,None]).astype(np.float32),(np.add.reduceat(c[o]*w[o,None],s)/W[:,None]).astype(np.uint8),W.astype(np.float32),np.full(len(s),n,np.int16)
if __name__=='__main__':
    with cf.ProcessPoolExecutor(8) as ex:r=list(ex.map(job,sorted(glob.glob('out/depth/*.npz'))))
    X,c,w,n=[np.concatenate(a) for a in zip(*r)];print(len(X),X.min(0),X.max(0));np.savez('out/scratch/cloud.npz',X=X,c=c,w=w,n=n)
