import sys,numpy as np,cv2,concurrent.futures as cf;sys.path.insert(0,'tools');import geo
from scipy.ndimage import distance_transform_edt,gaussian_filter
q=np.load('out/scratch/height.npz');H=q['H'];X0,Z0,G=float(q['X0']),float(q['Z0']),float(q['G']);g=.02
ix=distance_transform_edt(~np.isfinite(H),return_distances=False,return_indices=True);Hf=H[tuple(ix)];Hs=Hf
nz,nx=H.shape;S=int(round(G/g));HH=cv2.resize(Hs.astype(np.float32),(nx*S,nz*S),interpolation=cv2.INTER_LINEAR);far=cv2.resize(distance_transform_edt(~np.isfinite(H)).astype(np.float32),(nx*S,nz*S))
def job(ns):
    best=np.zeros(HH.shape,np.float32);col=np.zeros(HH.shape+(3,),np.uint8)
    for n in ns:
        C=geo.C[n];R=9.;i0,i1=max(0,int((C[0]-R-X0)/g)),min(nx*S,int((C[0]+R-X0)/g));j0,j1=max(0,int((C[2]-R-Z0)/g)),min(nz*S,int((C[2]+R-Z0)/g))
        jj,ii=np.mgrid[j0:j1,i0:i1];X=np.stack([X0+(ii+.5)*g,HH[j0:j1,i0:i1],Z0+(jj+.5)*g],-1).reshape(-1,3);uv,z=geo.proj(n,X);ds=np.linalg.norm(X-C,axis=1);D=np.load(f'out/depth/{n:04d}.npz')['z']
        ok=(z>.3)&(ds<11)&(uv[:,0]>3)&(uv[:,0]<1076)&(uv[:,1]>3)&(uv[:,1]<1916)&(far[j0:j1,i0:i1].ravel()<6);u=np.where(ok,uv[:,0],0);v=np.where(ok,uv[:,1],0)
        dz=D[(v/2).astype(int).clip(0,959),(u/2).astype(int).clip(0,539)];ok&=(dz==0)|(np.abs(dz-z)<.06+.03*z)
        w=np.where(ok,(C[1]-X[:,1]).clip(.05)/ds**2.5,0).astype(np.float32).reshape(jj.shape);im=cv2.imread(geo.img(n));s=cv2.remap(im,u.astype(np.float32).reshape(jj.shape),v.astype(np.float32).reshape(jj.shape),cv2.INTER_AREA)
        b=best[j0:j1,i0:i1];k=w>b;b[k]=w[k];col[j0:j1,i0:i1][k]=s[k]
    return best,col
if __name__=='__main__':
    N=list(range(0,1200,10))
    with cf.ProcessPoolExecutor(6) as ex:r=list(ex.map(job,[N[i::6] for i in range(6)]))
    B,Cc=r[0]
    for b,c in r[1:]:k=b>B;B[k]=b[k];Cc[k]=c[k]
    cv2.imwrite('out/scratch/ortho.png',Cc);print(Cc.shape)
    np.savez('out/scratch/ortho.npz',X0=X0,Z0=Z0,g=g)
