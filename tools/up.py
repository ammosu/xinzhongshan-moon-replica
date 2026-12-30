# 用建築垂直線解向上軸：各格抽 LSD 線段，RANSAC 找共同的垂直消失方向（世界座標），再最小平方精修
import cv2,numpy as np,pycolmap,sys
mp=sys.argv[1] if len(sys.argv)>1 else 'ref/sfm/out/1'
m=pycolmap.Reconstruction(mp);cam=list(m.cameras.values())[0];f=cam.params[0]
ims=[]
for i in m.images.values():
    if not i.has_pose or 'context' in i.name:continue
    n=int(i.name[-8:-4])
    if n%20:continue
    T=i.cam_from_world();ims.append((n,T.rotation.matrix(),'ref/f1080/%04d.jpg'%n))
ims.sort();N=[];W=[];F=[]
lsd=cv2.createLineSegmentDetector()
for n,R,p in ims:
    g=cv2.imread(p,0);g=cv2.GaussianBlur(g,(0,0),1);L=lsd.detect(g)[0].reshape(-1,4)
    for x0,y0,x1,y1 in L:
        l=np.hypot(x1-x0,y1-y0)
        if l<70 or (y0+y1)/2>1000:continue
        a=np.array([(x0-540)/f,(y0-960)/f,1]);b=np.array([(x1-540)/f,(y1-960)/f,1]);c=np.cross(a,b);c/=np.linalg.norm(c);N.append(R.T@c);W.append(l);F.append(n)
N=np.array(N);W=np.array(W);F=np.array(F)
up0=np.mean([-(R[1]) for n,R,p in ims],0);up0/=np.linalg.norm(up0);best=(0,None);rng=np.random.default_rng(1)
for k in range(6000):
    i,j=rng.integers(0,len(N),2);v=np.cross(N[i],N[j]);l=np.linalg.norm(v)
    if l<.05:continue
    v/=l;v*=np.sign(v@up0)
    if v@up0<np.cos(np.radians(25)):continue
    s=(W*(abs(N@v)<.006)).sum()
    if s>best[0]:best=(s,v)
v=best[1]
for it in range(20):
    w=W/(1+(N@v/.004)**2)**2;A=(N*w[:,None]).T@N;e,V=np.linalg.eigh(A);u=V[:,0];v=u*np.sign(u@up0)
r=np.degrees(np.arcsin(N@v));ok=abs(r)<.6
print('線段',len(N),'內點',ok.sum(),'殘差中位 %.3f 度'%np.median(abs(r[ok])),'up',v.round(5).tolist(),'與平均鏡頭上軸差 %.2f 度'%np.degrees(np.arccos(v@up0)))
for a in range(0,1200,200):
    q=ok&(F>=a)&(F<a+200)
    if q.sum()>15:print(' 格',a,'-',a+199,'內點',q.sum(),'平均殘差 %.3f'%np.average(r[q],weights=W[q]))
np.save('out/scratch/up.npy',v)
