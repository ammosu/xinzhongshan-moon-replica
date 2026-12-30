# 原片像素描點 → 地面世界座標（射線與 data/route_ground_* 高度圖求交）。給 route_pave.py 補描用
import sys;sys.path.insert(0,'tools')
import numpy as np,geo
from route_pavephoto import gy
def trace(f,uv):
    n='r:'+f;c=geo.C[n];d=geo.ray(n,uv);out=[]
    for r in d:
        s=np.arange(.3,30,.02);P=c+r*s[:,None];h=gy(P[:,0],P[:,2]);k=np.nonzero(P[:,1]<h)[0]
        if len(k)==0:out.append((np.nan,np.nan));continue
        j=k[0];out.append((round(float(P[j,0]),2),round(float(P[j,2]),2)))
    return out
