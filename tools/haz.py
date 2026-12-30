# 遠處鉛直物的平面位置：各格只用水平角（最小平方），再由任一格的列座標算高度。haz.py 名=格:u,v/格:u,v[;v2,v3]…  分號後為第一格上要換算高度的列座標
import sys,numpy as np;sys.path.insert(0,'tools');import geo
for a in sys.argv[1:]:
    k,o=a.split('=');o,_,vs=o.partition(';');P=[(int(q.split(':')[0]),*map(float,q.split(':')[1].split(','))) for q in o.split('/')];A=[];b=[]
    for n,u,v in P:
        d=geo.ray(n,[u,v])[0];m=np.array([d[2],-d[0]])/np.hypot(d[0],d[2]);A.append(m);b.append(m@geo.C[n][[0,2]])
    A=np.array(A);b=np.array(b);x,_,_,s=np.linalg.lstsq(A,b,rcond=None);r=np.degrees((A@x-b)/np.array([np.hypot(*(x-geo.C[n][[0,2]])) for n,_,_ in P]))
    n,u,v0=P[0];H=np.hypot(*(x-geo.C[n][[0,2]]));ys=[]
    for v in [v0]+[float(q) for q in vs.split(',') if q]:
        d=geo.ray(n,[u,v])[0];ys.append(round(float(geo.C[n][1]+d[1]/np.hypot(d[0],d[2])*H),2))
    print(f'{k:8s} x {x[0]:.1f} z {x[1]:.1f} 距 {H:.1f} 角差(度)',np.round(r,2),'條件',round(float(s[0]/s[1])),'高',ys)
