# 全程地形：0.5 公尺格網，由貼地點雲＋鏡頭高（離地 1.48 m）解出，沒量到的地方沿路線方向平緩外推 → data/route_ground_{s,n}.txt（公分整數）
# 用法：route_terrain.py s|n。台階、花台等突變不在這裡，由 src/route*.hpp 另外疊上
import sys;sys.path.insert(0,'tools')
import numpy as np,geo,cv2
from scipy.sparse import coo_matrix,vstack,diags
from scipy.sparse.linalg import spsolve
from scipy.spatial import cKDTree
BOX={'s':(-34,52,42,216),'n':(-74,30,-332,-46)};n=sys.argv[1];x0,x1,z0,z1=BOX[n];s=.5;nx=int((x1-x0)/s)+1;nz=int((z1-z0)/s)+1
ks=sorted(k for k in geo.C if str(k).startswith('r:') and 'x' not in k);C=np.array([geo.C[k] for k in ks]);X=geo.XR;d,i=cKDTree(C[:,[0,2]]).query(X[:,[0,2]]);dy=X[:,1]-(C[i,1]-1.48)
box=lambda q:(q[:,0]>x0+.1)&(q[:,0]<x1-.6)&(q[:,2]>z0+.1)&(q[:,2]<z1-.6)
P=X[(d<9)&(np.abs(dy)<.30+.03*d)&box(X)];cam=C[box(C)]-[0,1.48,0];ix=np.arange(nx*nz).reshape(nz,nx);L=[]
for a,b,c in ((ix[:,:-2],ix[:,1:-1],ix[:,2:]),(ix[:-2],ix[1:-1],ix[2:])):
    a,b,c=a.ravel(),b.ravel(),c.ravel();r=np.arange(len(a));L.append(coo_matrix((np.r_[np.ones(len(a)),-2*np.ones(len(a)),np.ones(len(a))],(np.r_[r,r,r],np.r_[a,b,c])),(len(a),nx*nz)))
L=vstack(L);LL=(L.T@L).tocsr();gx,gz=np.meshgrid(x0+np.arange(nx)*s,z0+np.arange(nz)*s);G=np.c_[gx.ravel(),gz.ravel()]
# 先驗：離路線愈遠愈靠近「同一沿街位置的路面高」（街道橫向大致水平）
SD=np.array([.16347,.98655]);cd=C[:,[0,2]]@SD;o=np.argsort(cd);kd=np.arange(cd.min(),cd.max(),1.);kh=np.array([np.median(C[np.argsort(np.abs(cd-q))[:9],1])-1.48 for q in kd]);pr=np.interp(G@SD,kd,np.convolve(np.pad(kh,5,'edge'),np.ones(11)/11,'valid'))
D=cKDTree(np.vstack([P[:,[0,2]],cam[:,[0,2]]])).query(G)[0];wp=np.where(D<1.5,1e-5,np.minimum(.03,.002*D))
Q=np.vstack([P,np.repeat(cam,3,0)]);u=(Q[:,0]-x0)/s;v=(Q[:,2]-z0)/s;iu,iv=u.astype(int),v.astype(int);fu,fv=u-iu,v-iv;r=np.arange(len(Q));A=coo_matrix((np.r_[(1-fu)*(1-fv),fu*(1-fv),(1-fu)*fv,fu*fv],(np.r_[r,r,r,r],np.r_[iv*nx+iu,iv*nx+iu+1,(iv+1)*nx+iu,(iv+1)*nx+iu+1])),(len(Q),nx*nz)).tocsr();w=np.ones(len(Q))
for _ in range(4):
    W=A.multiply(w[:,None]).tocsr();h=spsolve((W.T@A+2*LL+diags(wp)).tocsc(),W.T@Q[:,1]+wp*pr);e=A@h-Q[:,1];w=1/(1+(e/.05)**2)
H=h.reshape(nz,nx)
with open(f'data/route_ground_{n}.txt','w') as f:
    f.write(f'# 全程地形（tools/route_terrain.py {n}）：x0 z0 格距 nx nz，之後每列一個 z、單位公分\n{x0} {z0} {s} {nx} {nz}\n');[f.write(' '.join(str(int(round(q*100))) for q in l)+'\n') for l in H]
b=lambda p:cv2.remap(H.astype(np.float32),((p[:,0]-x0)/s).astype(np.float32).reshape(-1,1),((p[:,2]-z0)/s).astype(np.float32).reshape(-1,1),cv2.INTER_LINEAR)[:,0]
ec=np.abs(b(cam)-cam[:,1]);print(n,f'{nx}x{nz}，貼地點',len(P),'殘差中位 %.3f p90 %.3f m'%tuple(np.percentile(np.abs(e[:len(P)]),[50,90])),'| 沿路線與鏡頭高差 中位 %.3f p95 %.3f 最大 %.3f'%(np.median(ec),np.percentile(ec,95),ec.max()));bad=np.argsort(-ec)[:8];kk=[k for k,m in zip(ks,box(C)) if m];print('  差最多：',[(kk[j][2:],round(float(ec[j]),2)) for j in bad])
g=np.hypot(*np.gradient(H,s));near=D.reshape(nz,nx)<1.5;print('  量到範圍內坡度 中位 %.1f%% p95 %.1f%% 最大 %.0f%%；全區高 %.2f～%.2f'%(100*np.median(g[near]),100*np.percentile(g[near],95),100*g[near].max(),H.min(),H.max()))
c=cv2.applyColorMap(np.clip((H-H.min())/(H.max()-H.min())*255,0,255).astype(np.uint8),cv2.COLORMAP_TURBO);c[~near]=c[~near]//2;cv2.imwrite(f'out/scratch/terrain_{n}.png',cv2.resize(c,None,fx=4,fy=4,interpolation=cv2.INTER_NEAREST))
