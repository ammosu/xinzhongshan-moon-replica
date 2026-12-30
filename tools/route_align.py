# 全程鏡頭對齊世界座標 → out/sfm/route.npz（name,R,C,X,rgb）
# 作法：五段解各自準確，但接點與長距離會漂移比例。先用共同影格接起來，再沿路線用「鏡頭離地高度」校正比例、「建築垂直線＋沿街水平線」校正傾斜（只用垂直線時前後俯仰會偏 1–2 度，200 公尺就差好幾公尺），往兩端累積
import sys,numpy as np,cv2,glob,re,os,pickle;sys.path.insert(0,'tools');import sfmio
from concurrent.futures import ThreadPoolExecutor as T
from scipy.spatial import cKDTree
from scipy.ndimage import gaussian_filter1d,median_filter
w=np.load('out/sfm/world.npz');f=w['prm'][0];D='out/sfm/route/'
def rd(p):
    m,K,P=sfmio.load(D+p);X=[];c=[];o=[];nm={i.image_id:os.path.basename(i.name)[:-4] for i in m.images.values()}
    for q in m.points3D.values():
        if q.error<1.5 and q.track.length()>=3:X.append(q.xyz);c.append(q.color);s=sorted(nm[e.image_id] for e in q.track.elements);o.append(s[len(s)//2])
    return P,np.array(X),np.array(c),np.array(o)
SEG=[('M','model3/0','a_0313x10','a_0483x99'),('S','model2/1','a_0001','a_0313x09'),('J','jq/0','a_0484','a_0498x99'),('N2','model2/2','a_0499','b_0150'),('N','model3/1','b_0150x01','b_0402')]
JO={'S':('M','a_0313x10','a_0322'),'J':('M','a_0462','a_0483'),'N2':('J','a_0499','a_0540'),'N':('N2','b_0110','b_0190')}
with T(5) as e:Q=dict(zip([s[0] for s in SEG],e.map(rd,[s[1] for s in SEG])))
def join(a,P0,k):
    P,X,c,o=Q[a];A=np.array([P[i][1] for i in k]);B=np.array([P0[i][1] for i in k]);x=A-A.mean(0);y=B-B.mean(0);M=sum(P0[i][0].T@P[i][0] for i in k);U,_,V=np.linalg.svd(M);R=U@np.diag([1,1,np.linalg.det(U@V)])@V
    s=(y*(x@R.T)).sum()/(x**2).sum();t=B.mean(0)-s*R@A.mean(0);W=lambda v:s*np.asarray(v)@R.T+t;e=np.linalg.norm(W(A)-B,axis=1);print(a,'共同',len(k),'比例 %.4g 位置差 中位 %.3f 最大 %.3f m'%(s,np.median(e),e.max()));return {i:(P[i][0]@R.T,W(P[i][1])) for i in P},W(X),c,o
th=lambda g:cv2.resize(cv2.imread(g,0),(135,240),interpolation=cv2.INTER_AREA).astype(np.float32)
def match(k):
    n=15*(int(k[2:])-400)+7;q=th(f'ref/route/{k}.jpg');return k,min((np.abs(q-th(f'ref/f1080/{j:04d}.jpg')).mean(),j) for j in range(max(0,n-3),min(1200,n+4)))
with T(8) as e:co=[(k,j) for k,(d,j) in e.map(match,[f'a_{i:04d}' for i in range(400,480)]) if d<1.5]
G={'M':join('M',{k:(w['R'][j],w['C'][j]) for k,j in co},[k for k,j in co])}
for a in ('S','J','N2','N'):b,l,h=JO[a];G[a]=join(a,G[b][0],[k for k in sorted(Q[a][0]) if l<=k<=h and k in G[b][0]])
P={};X=[];Cc=[];Ob=[]
for a,_,l,h in SEG:
    g=G[a];P.update({k:v for k,v in g[0].items() if l<=k<=h});m=(g[3]>=l)&(g[3]<=h);X.append(g[1][m]);Cc.append(g[2][m]);Ob.append(g[3][m])
X=np.vstack(X);Cc=np.vstack(Cc);Ob=np.concatenate(Ob);nm=sorted(P);ix={k:i for i,k in enumerate(nm)};R=np.array([P[k][0] for k in nm]);C=np.array([P[k][1] for k in nm]);ob=np.array([ix[o] for o in Ob]);n=len(nm);tm=np.array([(0 if k[0]=='a' else 617)+int(k[2:6])+(int(k[7:])/15 if 'x' in k else 0) for k in nm])
m0,m1=ix['a_0313x10'],ix['a_0480']
# 垂直線（每格一次、存快取，方向以鏡頭座標記）
cf='out/scratch/route_lines_all.pkl'
def lines(k):
    g=cv2.GaussianBlur(cv2.imread(f'ref/route/{k}.jpg',0),(0,0),1);L=cv2.createLineSegmentDetector().detect(g)[0];o=[]
    for x0,y0,x1,y1 in L.reshape(-1,4):
        if np.hypot(x1-x0,y1-y0)<60 or (y0+y1)/2>1000:continue
        c=np.cross([(x0-540)/f,(y0-960)/f,1],[(x1-540)/f,(y1-960)/f,1]);o.append(c/np.linalg.norm(c))
    return np.array(o).reshape(-1,3)
Lc=pickle.load(open(cf,'rb')) if os.path.exists(cf) else {}
with T(8) as e:
    k=[k for k in nm if 'x' not in k and k not in Lc];Lc.update(zip(k,e.map(lines,k)))
pickle.dump(Lc,open(cf,'wb'))
def height(R,C,X,ob):   # 走過之前就看到的腳下地面點
    tr=cKDTree(X[:,[0,2]]);h=np.full(n,np.nan)
    for i in range(n):
        k=np.array(tr.query_ball_point(C[i][[0,2]],1.0),int);k=k[np.abs(tm[ob[k]]-tm[i])<25];y=X[k,1];y=y[(y<C[i,1]-.5)]
        if len(y)>=6:h[i]=C[i,1]-np.median(y)
    return h
rng=np.random.default_rng(0)
def street(R,c,hw):   # 沿街水平線（窗列、樓板）的消失方向：方位 -16..0 度
    I=[i for i in range(n) if nm[i] in Lc and abs(tm[i]-c)<hw];N=np.vstack([Lc[nm[i]]@R[i] for i in I]);N=N[np.abs(N[:,1])>.05];a=rng.integers(0,len(N),(20000,2));V=np.cross(N[a[:,0]],N[a[:,1]]);l=np.linalg.norm(V,axis=1);V=V[l>.05]/l[l>.05][:,None];V*=-np.sign(V[:,2:3]);az=np.degrees(np.arctan2(V[:,0],-V[:,2]));V=V[(az>-16)&(az<0)&(np.abs(V[:,1])<.12)]
    if not len(V):return None,0
    q=np.zeros(len(V))
    for j in range(0,len(N),4000):q+=(np.abs(V@N[j:j+4000].T)<.006).sum(1)
    v=V[q.argmax()]
    for _ in range(4):
        u=N[np.abs(N@v)<.006];v=np.linalg.svd(u)[2][-1]
    v*=-np.sign(v[2]);return (v,len(u)) if abs(v[1])<.14 else (None,0)
def tilt(R,c,hw):
    I=[i for i in range(n) if nm[i] in Lc and abs(tm[i]-c)<hw];N=np.vstack([Lc[nm[i]]@R[i] for i in I]);v=np.array([0,1.,0]);u=N[:0]
    d,nd=street(R,c,hw)
    for t in (6,4,3,2,1.5,1,1):
        u=N[np.abs(N@v)<np.sin(np.radians(t))]
        if len(u)<30:return v,len(u)
        A=u/np.sqrt(len(u))
        if nd>150:A=np.vstack([A,d*2])
        v=np.linalg.svd(A)[2][-1];v*=np.sign(v[1])
    return v,len(u)
def smooth(v,h,c,hw):
    g=np.abs(tm-c)<hw;q=h[g];q=q[np.isfinite(q)];return np.median(q) if len(q)>5 else np.nan
H0=None
for it in range(5):
    h=height(R,C,X,ob);cs=np.arange(5,tm[-1],10.);hs=np.array([smooth(None,h,c,14) for c in cs]);ok=np.isfinite(hs)
    if H0 is None:H0=np.nanmedian(h[m0:m1+1]);print('基準離地高度 %.2f'%H0)
    vs=[tilt(R,c,14) for c in cs];V=np.array([v for v,_ in vs]);nl=np.array([q for _,q in vs]);
    k=np.interp(tm,cs[ok],gaussian_filter1d(np.clip(H0/hs[ok],.4,2.5),1.0));gd=nl>60;Vi=np.array([np.interp(tm,cs[gd],gaussian_filter1d(V[gd][:,j],1.0)) for j in range(3)]).T;Vi/=np.linalg.norm(Vi,axis=1,keepdims=True)
    # 中段固定；兩側由接點往外累積
    k[m0:m1+1]=1;Vi[m0:m1+1]=[0,1,0];Y=np.array([0,1.,0]);Z=[]
    for v in Vi:
        a=np.cross(v,Y);s=np.linalg.norm(a);Z.append(cv2.Rodrigues(a/s*np.arcsin(s))[0] if s>1e-9 else np.eye(3))
    Z=np.array(Z);C2=C.copy()
    for i in range(m1+1,n):C2[i]=C2[i-1]+k[i]*Z[i]@(C[i]-C[i-1])
    for i in range(m0-1,-1,-1):C2[i]=C2[i+1]+k[i]*Z[i]@(C[i]-C[i+1])
    X=C2[ob]+k[ob][:,None]*np.einsum('nij,nj->ni',Z[ob],X-C[ob]);R=np.einsum('nij,nkj->nik',R,Z);C=C2;print('第',it+1,'輪：比例修正 %.3f–%.3f，傾斜修正最大 %.2f 度'%(k.min(),k.max(),np.degrees(np.arccos(Vi[:,1].clip(-1,1))).max()))
np.savez('out/sfm/route.npz',name=nm,R=R,C=C,X=X,rgb=Cc,obs=np.array(nm)[ob])
h=height(R,C,X,ob);print('段       x      z     y  離地  傾斜(東,南)度 線數')
for c in np.arange(10,tm[-1],25.):
    i=int(np.argmin(abs(tm-c)));v,q=tilt(R,c,12);print(nm[i],'%7.1f%7.1f%6.2f  %5.2f  (%5.2f,%5.2f)  %d'%(*C[i][[0,2,1]],smooth(None,h,c,12),*np.degrees(v[[0,2]]),q))
al=[re.sub(r'.*/|\.jpg','',g) for g in glob.glob('ref/route/*.jpg')];print('未註冊（整 0.5 秒格）',sorted(k for k in al if 'x' not in k and k not in P))
s=np.array([np.linalg.norm(C[ix[a]]-C[ix[b]]) for a,b in zip(nm,nm[1:])]);print('總長 %.0f m（平均 %.2f m/s），起迄直線 %.0f m'%(s.sum(),s.sum()/510,np.linalg.norm(C[0]-C[-1])))
# 俯視圖（上：點雲與路線，左南右北）與高度剖面
px=4;x0=-60;sc=lambda q:np.c_[(210-q[:,2])*px,(q[:,0]-x0)*px].astype(int);im=np.full((130*px,560*px,3),20,np.uint8);uv=sc(X);yb=np.interp(-X[:,2],np.maximum.accumulate(-C[:,2]),C[:,1]);g=(uv[:,0]>=0)&(uv[:,0]<im.shape[1])&(uv[:,1]>=0)&(uv[:,1]<im.shape[0])&(X[:,1]<yb+7);im[uv[g,1],uv[g,0]]=Cc[g][:,::-1];pf=np.full((60*px,560*px,3),20,np.uint8)
cv2.polylines(im,[sc(C)],0,(0,0,255),1);cv2.polylines(pf,[np.c_[(210-C[:,2])*px,(12-(C[:,1]-H0))*10].astype(int)],0,(255,255,255),1)
for y in range(-10,11,2):cv2.putText(pf,str(y),(2,(12-y)*10),0,.35,(120,120,120));
for i in range(0,n,50):
    q=sc(C[i:i+1])[0];cv2.putText(im,nm[i],(int(q[0]),int(q[1])-6),0,.32,(0,255,255));cv2.putText(pf,nm[i],(int(q[0]),int((12-(C[i,1]-H0))*10)-6),0,.32,(0,255,255))
cv2.imwrite('out/scratch/route_map.png',np.vstack([im,pf]))
