# 由 patchalign 的結果，求一組點應有的平移／水平轉角／縮放：simfit.py [相關下限=.55] [固定縮放=0]
import sys,numpy as np
sys.path.insert(0,'tools');import geo
from scipy.optimize import least_squares
q=np.load('out/scratch/pa.npy');th=float(sys.argv[1]) if len(sys.argv)>1 else .55;fx=len(sys.argv)>2 and sys.argv[2]=='1'
q=q[(q[:,-1]>th)]
for f in np.unique(q[:,0]): # 剔除單格內離群
    m=q[:,0]==f;dx=q[m,7]-q[m,5];dy=q[m,8]-q[m,6];b=(abs(dx-np.median(dx))>9)|(abs(dy-np.median(dy))>9);q=np.delete(q,np.where(m)[0][b],0)
P=q[:,2:5];c=P.mean(0)
def tf(p,X):
    y=p[3];s,sy=(1,1) if fx else (1+p[4],1+p[5]);D=(X-c)*[s,sy,s];return np.c_[D[:,0]*np.cos(y)+D[:,2]*np.sin(y),D[:,1],-D[:,0]*np.sin(y)+D[:,2]*np.cos(y)]+c+p[:3]
def res(p):
    X=tf(p,P);r=[]
    for f in np.unique(q[:,0]):
        m=q[:,0]==f;uv,_=geo.proj(int(f),X[m]);w=1/np.sqrt(m.sum());r.append(((uv-q[m,7:9])*w).ravel())
    return np.nan_to_num(np.concatenate(r),nan=50)
r0=res(np.zeros(6));s=least_squares(res,np.zeros(6),loss='soft_l1',f_scale=1.5,x_scale=[1,1,1,.05,.05,.05]);p=s.x
print('中心',c.round(3),'平移',p[:3].round(3),'轉角(度)',round(np.degrees(p[3]),3),'縮放 xz',1+round(p[4],4),'y',1+round(p[5],4))
X=tf(p,P)
for f in np.unique(q[:,0]):
    m=q[:,0]==f;uv,_=geo.proj(int(f),X[m]);d=q[m,7:9]-uv;e=q[m,7:9]-q[m,5:7];print(int(f),m.sum(),'前',np.median(e,0).round(1),'後',np.median(d,0).round(1))
np.save('out/scratch/simfit.npy',np.r_[c,p])
