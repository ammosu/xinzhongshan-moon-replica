# 新路段正射圖：fit → 由點雲擬合地面高度格網；segs → 列出各段；段名 → 投影影格取中位數，加 1 公尺刻度
# 上北右東。輸出 out/scratch/ortho_段名.jpg（每公尺 40 px）。地面以上的東西會往外倒，只看貼地的線
import sys;sys.path.insert(0,'tools')
import numpy as np,cv2,geo
cv2.setNumThreads(2);S=40;import os;OUT=os.environ.get('OUT','out/scratch');GF='out/scratch/ground_grid.npz'
SEG={'s1':(12,40,186,207),'s2':(4,30,160,190),'s3':(0,22,132,164),'s4':(0,26,102,136),'s5':(0,26,72,106),'s6':(-3,18,42,78),'n1':(-16,6,-78,-46),'n2':(-20,4,-106,-74),'n3':(-22,2,-134,-100),'n4':(-34,-6,-166,-130),'n5':(-40,-12,-190,-156),'n6':(-36,-12,-222,-186),'n7':(-44,-14,-254,-218),'n8':(-50,-24,-282,-248),'n9':(-60,-32,-314,-276)}
ks=sorted(k for k in geo.C if str(k).startswith('r:') and 'x' not in k);C=np.array([geo.C[k] for k in ks])
def fit():
    from scipy.sparse import coo_matrix,vstack
    from scipy.sparse.linalg import spsolve
    from scipy.spatial import cKDTree
    X=geo.XR;t=cKDTree(C[:,[0,2]]);d,i=t.query(X[:,[0,2]],k=1);dy=X[:,1]-(C[i,1]-1.48);m=(d<9)&(np.abs(dy)<.30+.03*d);P=X[m];out={}
    for n,(x0,x1,z0,z1) in SEG.items():
        s=.5;nx=int((x1-x0)/s)+1;nz=int((z1-z0)/s)+1;q=P[(P[:,0]>x0)&(P[:,0]<x1-s)&(P[:,2]>z0)&(P[:,2]<z1-s)];cam=C[(C[:,0]>x0)&(C[:,0]<x1-s)&(C[:,2]>z0)&(C[:,2]<z1-s)]-[0,1.48,0];ix=np.arange(nx*nz).reshape(nz,nx)
        L=[]
        for a,b,c in ((ix[:,:-2],ix[:,1:-1],ix[:,2:]),(ix[:-2],ix[1:-1],ix[2:])):
            a,b,c=a.ravel(),b.ravel(),c.ravel();r=np.arange(len(a));L.append(coo_matrix((np.r_[np.ones(len(a)),-2*np.ones(len(a)),np.ones(len(a))],(np.r_[r,r,r],np.r_[a,b,c])),(len(a),nx*nz)))
        L=vstack(L);Q=np.vstack([q,np.repeat(cam,3,0)]);u=(Q[:,0]-x0)/s;v=(Q[:,2]-z0)/s;iu=u.astype(int);iv=v.astype(int);fu=u-iu;fv=v-iv;r=np.arange(len(Q))
        A=coo_matrix((np.r_[(1-fu)*(1-fv),fu*(1-fv),(1-fu)*fv,fu*fv],(np.r_[r,r,r,r],np.r_[iv*nx+iu,iv*nx+iu+1,(iv+1)*nx+iu,(iv+1)*nx+iu+1])),(len(Q),nx*nz)).tocsr();w=np.ones(len(Q))
        for _ in range(6):   # 逐次降低離群點（人腳、花台）的權重
            W=A.multiply(w[:,None]).tocsr();h=spsolve((W.T@A+3*(L.T@L)).tocsc(),W.T@Q[:,1]);e=A@h-Q[:,1];w=1/(1+(e/.05)**2)
        out[n]=h.reshape(nz,nx);print(n,'點',len(q),'殘差中位 %.3f m'%np.median(np.abs(e)),'高 %.2f–%.2f'%(h.min(),h.max()))
    np.savez(GF,**out)
def coarse(k,g,q=8):   # 每 8 格投影一次再內插（地面平滑，誤差遠小於 1 px），比逐格投影快很多
    h,w=g.shape[:2];ys=np.unique(np.r_[np.arange(0,h,q),h-1]);xs=np.unique(np.r_[np.arange(0,w,q),w-1]);uv,z=geo.proj(k,g[np.ix_(ys,xs)].reshape(-1,3));u=np.c_[uv,z].reshape(len(ys),len(xs),3).astype(np.float32)
    mx,my=np.meshgrid(np.interp(np.arange(w),xs,np.arange(len(xs))),np.interp(np.arange(h),ys,np.arange(len(ys))));r=cv2.remap(u,mx.astype(np.float32),my.astype(np.float32),cv2.INTER_LINEAR);return r[...,:2],np.nan_to_num(r[...,2])
def ortho(n):
    x0,x1,z0,z1=SEG[n];H=np.load(GF)[n];w,h=int((x1-x0)*S),int((z1-z0)*S);gx,gz=np.meshgrid(x0+(np.arange(w)+.5)/S,z0+(np.arange(h)+.5)/S);gy=cv2.remap(H.astype(np.float32),((gx-x0)/.5).astype(np.float32),((gz-z0)/.5).astype(np.float32),cv2.INTER_LINEAR,borderMode=cv2.BORDER_REPLICATE)
    G=np.stack([gx,gy,gz],-1);K=5;bd=np.full((K,h,w),1e9,np.float32);bc=np.zeros((K,h,w,3),np.uint8);near=[k for k,c in zip(ks,C) if x0-8<c[0]<x1+8 and z0-8<c[2]<z1+8]
    for k in near:
        c=geo.C[k];a=[max(0,int((c[0]-9-x0)*S)),min(w,int((c[0]+9-x0)*S)),max(0,int((c[2]-9-z0)*S)),min(h,int((c[2]+9-z0)*S))]
        if a[0]>=a[1] or a[2]>=a[3]:continue
        g=G[a[2]:a[3],a[0]:a[1]];uv,z=coarse(k,g);d=np.linalg.norm(g-c,axis=-1).astype(np.float32);ok=(z>.3)&np.isfinite(uv[...,0])&(uv[...,0]>3)&(uv[...,0]<1076)&(uv[...,1]>3)&(uv[...,1]<1916)&(d<9);d=np.where(ok,d,1e9)
        if not ok.any():continue
        im=cv2.remap(cv2.imread(geo.img(k)),np.nan_to_num(uv[...,0]),np.nan_to_num(uv[...,1]),cv2.INTER_AREA)
        B=bd[:,a[2]:a[3],a[0]:a[1]];Q=bc[:,a[2]:a[3],a[0]:a[1]];j=B.argmax(0);y,x=np.nonzero(d<B.max(0));jj=j[y,x];B[jj,y,x]=d[y,x];Q[jj,y,x]=im[y,x]
    v=(bd<1e8);o=np.zeros((h,w,3),np.uint8);cnt=v.sum(0);ar=np.where(v[...,None],bc,255).astype(np.uint8);ar=np.sort(ar,0);pick=np.maximum(0,(cnt-1)//2);o=np.take_along_axis(ar,pick[None,...,None].repeat(3,-1),0)[0];o[cnt==0]=0
    cv2.imwrite(f'{OUT}/orthoraw_{n}.png',o)
    for x in range(int(np.ceil(x0)),int(x1)+1):
        u=int((x-x0)*S);five=x%5==0;cv2.line(o,(u,0),(u,h),(0,255,255) if five else (110,110,60),1)
        if x%2==0:[cv2.putText(o,str(x),(u+2,y),0,.45,(0,255,255),1) for y in range(14,h,400)]
    for z in range(int(np.ceil(z0)),int(z1)+1):
        q=int((z-z0)*S);cv2.line(o,(0,q),(w,q),(0,255,255) if z%5==0 else (110,110,60),1)
        if z%2==0:[cv2.putText(o,str(z),(x,q-2),0,.45,(0,255,255),1) for x in range(2,w,400)]
    p=((C[:,[0,2]]-[x0,z0])*S).astype(int);cv2.polylines(o,[p.reshape(-1,1,2)],0,(0,0,255),1)
    for i in range(0,len(ks),10):
        if 0<=p[i][0]<w and 0<=p[i][1]<h:cv2.putText(o,ks[i][2:],tuple(int(q) for q in p[i]),0,.45,(80,80,255),1)
    cv2.imwrite(f'{OUT}/ortho_{n}.jpg',o,[1,88]);print(n,o.shape,'用',len(near),'格，覆蓋 %.0f%%'%(100*(cnt>0).mean()))
if __name__=='__main__':
    a=sys.argv[1]
    if a=='fit':fit()
    elif a=='segs':print('\n'.join(SEG))
    else:ortho(a)
