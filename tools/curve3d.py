# 曲線的多格對極交會：各格手點折線，沿參考格的視線找一個深度，使投影到其他格都落在同一條曲線上
import sys;sys.path.insert(0,'tools')
from geo import *
import numpy as np
def dist(P,L):  # 點到折線距離（L 為 Nx2），端點外延伸處不算
    a=L[:-1][None];b=L[1:][None];p=P[:,None];ab=b-a;t=np.clip(((p-a)*ab).sum(-1)/(ab*ab).sum(-1),0,1);q=a+ab*t[...,None];d=np.linalg.norm(p-q,axis=-1);i=d.argmin(1)
    e=((i==0)&(t[np.arange(len(P)),i]<=0))|((i==len(L)-2)&(t[np.arange(len(P)),i]>=1));return np.where(e,np.nan,d.min(1))
def curve(S,ref,t0=1.5,t1=14,step=40,tol=6):
    L=np.array(S[ref],float);seg=np.r_[0,np.cumsum(np.linalg.norm(np.diff(L,axis=0),axis=1))];s=np.arange(0,seg[-1]+1,step);P=np.c_[np.interp(s,seg,L[:,0]),np.interp(s,seg,L[:,1])]
    T=np.geomspace(t0,t1,900);out=[]
    for p in P:
        d=ray(ref,[p])[0];d/=np.linalg.norm(d);X=C[ref]+d*T[:,None];e=np.zeros(len(T));c=np.zeros(len(T))
        for n,l in S.items():
            if n==ref:continue
            uv=proj(n,X)[0];v=dist(uv,np.array(l,float));k=np.isfinite(v);e[k]+=np.minimum(v[k],40)**2;c+=k
        ok=c>0
        if not ok.any():continue
        m=np.where(ok,e/np.maximum(c,1)+(c.max()-c)*30,1e9);i=m.argmin()
        if np.sqrt(e[i]/max(c[i],1))<tol:out.append((X[i],float(np.sqrt(e[i]/c[i])),int(c[i]),p))
    return out
