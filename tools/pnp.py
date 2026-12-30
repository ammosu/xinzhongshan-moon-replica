# 其餘影格：由資料庫配對取得 2D-3D 對應，固定內參與點雲解 PnP，再精修；輸出 out/sfm/poses.npz（全部 1200 格＋情境影格）
import sys,numpy as np,pycolmap,sqlite3,pathlib
from scipy.optimize import least_squares
sys.path.insert(0,'tools');import sfmio
mp=sys.argv[1];m,K,P=sfmio.load(mp);cam=list(m.cameras.values())[0];db=sqlite3.connect('out/sfm/db.db');ID={n:i for i,n in db.execute('select image_id,name from images')}
kp={}
def KP(i):
    if i not in kp:
        r,c,d=db.execute('select rows,cols,data from keypoints where image_id=?',(i,)).fetchone();kp[i]=np.frombuffer(d,np.float32).reshape(r,c)[:,:2]
    return kp[i]
# 關鍵格 keypoint -> 3D
P3={}
for im in m.images.values():
    if not im.has_pose:continue
    a=np.full(len(im.points2D),-1,np.int64)
    for j,p in enumerate(im.points2D):
        if p.has_point3D():a[j]=p.point3D_id
    P3[ID[im.name]]=a
XYZ={i:p.xyz for i,p in m.points3D.items()};ERR={i:p.error for i,p in m.points3D.items()}
def pairs(i):
    for pid,r,c,d in db.execute('select pair_id,rows,cols,data from two_view_geometries where rows>0 and (pair_id/2147483647=? or pair_id%2147483647=?)',(i,i)):
        a,b=pid//2147483647,pid%2147483647;M=np.frombuffer(d,np.uint32).reshape(r,c);yield (b,M) if a==i else (a,M[:,::-1])
prm=cam.params.copy();out={}
def proj(R,t,X,q=prm):
    Y=X@R.T+t;x,y=Y[:,0]/Y[:,2],Y[:,1]/Y[:,2];return np.array(cam.img_from_cam(np.stack([x,y],1))) if False else dist(x,y,q)
def dist(x,y,q):
    fx,fy,cx,cy,k1,k2,p1,p2=q;r=x*x+y*y;g=k1*r+k2*r*r;return np.stack([fx*(x+x*g+2*p1*x*y+p2*(r+2*x*x))+cx,fy*(y+y*g+p1*(r+2*y*y)+2*p2*x*y)+cy],1)
import cv2
st=[]
idx={im.name:im for im in m.images.values() if im.has_pose}
for n in range(1200):
    name=f'f1080/{n:04d}.jpg'
    i=ID[name];u=[];X=[];seen=set()
    if i in P3:
        a=P3[i];k=KP(i)
        for j in np.nonzero(a>=0)[0]:
            if ERR[a[j]]<1.2:u.append(k[j]);X.append(XYZ[a[j]])
    else:
        k=KP(i)
        for b,M in pairs(i):
            if b not in P3:continue
            a=P3[b]
            for j,q in M:
                if q<len(a) and a[q]>=0 and ERR[a[q]]<1.2 and (j,a[q]) not in seen:seen.add((j,a[q]));u.append(k[j]);X.append(XYZ[a[q]])
    u=np.array(u,np.float64);X=np.array(X);b0=min(P,key=lambda q:abs(q-n) if isinstance(q,int) else 9999);R,C=P[b0];rv=cv2.Rodrigues(R)[0][:,0];t=-R@C;x=np.r_[rv,t]
    def res(x,ui,Xi):return (proj(cv2.Rodrigues(x[:3])[0],x[3:6],Xi)-ui).ravel()
    ok=np.ones(len(u),bool)
    for th in (40,8,2.0,1.5):
        r=least_squares(res,x,args=(u[ok],X[ok]),loss='soft_l1',f_scale=.5,max_nfev=30);x=r.x;e=np.hypot(*(proj(cv2.Rodrigues(x[:3])[0],x[3:6],X)-u).T);ok=e<th
    e=e[ok];st.append((n,ok.sum(),np.median(e)));out[n]=x
    if n%100==0:print(n,ok.sum(),'/',len(u),'%.3f'%np.median(e),flush=True)
st=np.array(st);print('對應數最少',st[:,1].min(),'誤差中位最大',st[:,2].max())
ks=[k for k in P if not isinstance(k,int)]
np.savez('out/sfm/poses.npz',x=np.array([out[n] for n in range(1200)]),prm=prm,ctx=np.array(ks),ctxR=np.array([P[k][0] for k in ks]),ctxC=np.array([P[k][1] for k in ks]),n=st)
