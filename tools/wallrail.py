# 牆上物件的高度：把畫素射線交到「牆腳折線往內偏 d」的鉛直面。wallrail.py d 格:u,v;u,v… …
import sys,numpy as np;sys.path.insert(0,'tools');import geo,ground
W=np.array([(4.3,-19.12),(2.97,-18.45),(1.71,-17.55),(1.17,-17.27),(.26,-17.18),(-.62,-17.38),(-1.52,-17.68),(-2.45,-18.05),(-3.4,-18.72),(-4.75,-19.70),(-5.8,-20.42),(-6.67,-21.17),(-7.15,-22.2),(-7.22,-23.4),(-6.86,-25.8),(-6.52,-27.6),(-6.3,-29),(-5.95,-31),(-5.66,-32.7),(-5.55,-34)])
from scipy.interpolate import CubicSpline
s=np.r_[0,np.cumsum(np.hypot(*np.diff(W,axis=0).T))];C=CubicSpline(s,W);t=np.linspace(0,s[-1],1200);P=C(t);T=C(t,1);N=np.stack([-T[:,1],T[:,0]],1);N/=np.linalg.norm(N,axis=1)[:,None]
d=float(sys.argv[1]);N*=np.sign((N*(np.array([2,-28])-P)).sum(1))[:,None];Q=P+N*d
for a in sys.argv[2:]:
    n,l=a.split(':');n=int(n);o=geo.C[n][[0,2]]
    for uv in l.split(';'):
        r=geo.ray(n,[list(map(float,uv.split(',')))])[0];h=r[[0,2]];v=Q-o;c=v[:,0]*h[1]-v[:,1]*h[0];f=(v@h)>0;k=np.flatnonzero((c[:-1]*c[1:]<=0)&f[:-1])
        if not len(k):print(n,uv,'無交點');continue
        i=min(k,key=lambda i:np.hypot(*v[i]));y=geo.C[n][1]+r[1]*np.hypot(*v[i])/np.hypot(*h);g=float(ground.ev(ground.cA,P[i][0],P[i][1]));print(f'{n} {uv:>10} 牆腳 ({P[i][0]:.2f},{P[i][1]:.2f}) s={t[i]:.2f} 高 {y:.3f} 離地 {y-g:.3f}')
