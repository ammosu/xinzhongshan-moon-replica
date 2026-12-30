# 電線三維直線擬合：以細暗線濾波後沿投影線取平均響應，多格最佳化。wirefit.py 格起 格迄 間隔 x1 y1 z1 x2 y2 z2
import sys,numpy as np,cv2;sys.path.insert(0,'tools');import geo
from scipy.optimize import differential_evolution,minimize
a=sys.argv;F=range(*map(int,a[1:4]));p=list(map(float,a[4:10]));B={}
for n in F:
    g=cv2.cvtColor(cv2.imread(geo.img(n)),cv2.COLOR_BGR2HSV);im=cv2.imread(geo.img(n))[...,0].astype(np.float32);sky=cv2.erode((cv2.GaussianBlur(im,(0,0),9)>170).astype(np.uint8),np.ones((9,9))).astype(np.float32)
    r=np.clip(cv2.GaussianBlur(im,(0,0),5)-cv2.GaussianBlur(im,(0,0),1.2),0,25)*sky;B[n]=(r,sky)
def score(q,sig=0):
    P=np.array([[q[0],q[1],p[2]],[q[2],q[3],p[5]]]);t=np.linspace(-.35,1.2,220)[:,None];X=P[0]+(P[1]-P[0])*t;s=0;w=1e-6
    for n in F:
        uv,z=geo.proj(n,X);uv=np.nan_to_num(uv,nan=-1).astype(int);k=(z>.5)&(uv[:,0]>2)&(uv[:,0]<1077)&(uv[:,1]>2)&(uv[:,1]<1400);u=uv[k]
        if len(u)<6:continue
        r,m=R[n];mm=m[u[:,1],u[:,0]]>0
        if mm.sum()<5:continue
        s+=r[u[:,1],u[:,0]][mm].mean();w+=1
    return -s/w if w>len(list(F))*.5 else 0.
q=[p[0],p[1],p[3],p[4]];wd=float(a[10]) if len(a)>10 else 2.5
for sig in (6,2.5,1):
    R={n:(cv2.GaussianBlur(r,(0,0),sig)*sig,m) for n,(r,m) in B.items()}
    o=differential_evolution(score,[(v-wd,v+wd) for v in q],popsize=24,maxiter=60,seed=1,tol=1e-6);q=list(o.x);wd*=.25;print(sig,np.round(q,3),round(o.fun,2))
print('線段',(round(q[0],2),round(q[1],2),p[2]),(round(q[2],2),round(q[3],2),p[5]))
