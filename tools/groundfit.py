# 地面起伏：高度圖中平緩的格子 → 三次 B 樣條控制點（間距 1 m）。A 層＝坡道與廣場，B 層＝坡道左側低處。寫 data/ground.txt
import numpy as np,scipy.sparse as sp,scipy.sparse.linalg as sl,cv2
from scipy.ndimage import gaussian_filter,minimum_filter
q=np.load('out/scratch/height.npz');H=q['H'];Hh=q['Hh'];X0,Z0,G=float(q['X0']),float(q['Z0']),float(q['G']);nz,nx=H.shape
XX=X0+(np.arange(nx)+.5)*G;ZZ=Z0+(np.arange(nz)+.5)*G;X,Z=np.meshgrid(XX,ZZ)
curb=np.array([(-4.0,-14.8),(-8.83,-18.7),(-11,-21.2),(-11.3,-24),(-10.5,-26.3),(-10,-29),(-10.5,-32.3),(-11,-38),(-11.1,-39.3),(-11.4,-43.3),(-12,-60)])
xl=np.interp(-Z,-curb[:,1],curb[:,0]);left=(X<xl)&(Z<-14.8)
def inside(P,x,z):
    r=np.zeros(x.shape,bool);j=len(P)-1
    for i in range(len(P)):
        a,b=P[i],P[j];r^=((a[1]>z)!=(b[1]>z))&(x<(b[0]-a[0])*(z-a[1])/(b[1]-a[1]+1e-12)+a[0]);j=i
    return r
# 右側牆腳、花台、出口牆：不算地面
ex=[[(-3.0,-3),(-2.4,-5),(-2.6,-9.5),(-3.6,-11.5),(-9,-11),(-9,0)],[(2.2,-13.8),(2.6,-9.4),(4.0,-7.4),(6,-7),(12,-7),(12,-15.5),(3,-15.5)],[(1.2,-7.6),(.9,-5),(6,-3),(6,-7.6)],
    [(12,-17.4),(1.6,-17.4),(-.6,-17.3),(-4.6,-20.6),(-6.6,-21.6),(-7.2,-22.6),(-7.3,-24.5),(-6.2,-30.5),(-5.6,-35),(-6.0,-38.2),(-6.5,-40),(-6.7,-45),(-6.2,-45.2),(-6.0,-44),(12,-40)]]
rng=np.nan_to_num(Hh-H,nan=9);gm=lambda m:m
bad=np.zeros(H.shape,bool)
for P in ex:bad|=inside(P,X,Z)
sx=np.abs(np.gradient(H,axis=1))/G;sz=np.abs(np.gradient(H,axis=0))/G;flat=np.isfinite(H)&(sx<.35)&(sz<.35)&(rng<.09)&~bad
S=1.0;U0,V0=-23.,-62.;nu,nv=38,72   # 控制點格
def basis(t):
    i=np.floor(t).astype(int);f=t-i;return i,np.stack([(1-f)**3/6,(3*f**3-6*f**2+4)/6,(-3*f**3+3*f**2+3*f+1)/6,f**3/6],-1)
def design(x,z):
    iu,bu=basis((x-U0)/S);iv,bv=basis((z-V0)/S);r=np.repeat(np.arange(len(x)),16);c=((iv[:,None,None]+np.arange(4)[None,:,None])*nu+iu[:,None,None]+np.arange(4)[None,None,:]).reshape(-1);return sp.csr_matrix(((bv[:,:,None]*bu[:,None,:]).reshape(-1),(r,c)),(len(x),nu*nv))
def reg():
    e=[];
    I=np.arange(nu*nv).reshape(nv,nu);R=[]
    for a,b,c in ((I[:,:-2],I[:,1:-1],I[:,2:]),(I[:-2],I[1:-1],I[2:])):
        a,b,c=a.ravel(),b.ravel(),c.ravel();n=len(a);r=np.arange(n);R.append(sp.csr_matrix((np.r_[np.ones(n),-2*np.ones(n),np.ones(n)],(np.r_[r,r,r],np.r_[a,b,c])),(n,nu*nv)))
    return sp.vstack(R)
RR=reg()
def fit(mask,lam):
    x,z,y=X[mask],Z[mask],H[mask];A=design(x,z);w=np.ones(len(y))
    for it in range(12):
        W=sp.diags(w);M=A.T@W@A+lam*RR.T@RR+1e-7*sp.eye(nu*nv);c=sl.spsolve(M.tocsc(),A.T@(w*y));r=y-A@c;w=1/(1+(r/.02)**2)
    print('格數',len(y),'殘差中位 %.1f mm、90%% %.1f mm'%(np.median(abs(r))*1e3,np.percentile(abs(r),90)*1e3));return c
cA=fit(flat&~left,8.);cB=fit(flat&left&(Z>-22.5),20.)
with open('data/ground.txt','w') as f:
    f.write('# 地面起伏：三次 B 樣條控制點（由多格三角測量的地面高度擬合）。u0 v0 間距 nu nv，接著 A 層（坡道、廣場）與 B 層（坡道左側低處）高度，單位公分\n%g %g %g %d %d\n'%(U0,V0,S,nu,nv))
    for c in (cA,cB):
        for r in c.reshape(nv,nu):f.write(' '.join('%.1f'%(v*100) for v in r)+'\n')
np.savez('out/scratch/ground.npz',cA=cA,cB=cB,U0=U0,V0=V0,S=S,nu=nu,nv=nv,curb=curb)
hA=(design(X.ravel(),Z.ravel())@cA).reshape(H.shape) if False else None
