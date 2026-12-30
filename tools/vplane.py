# 像素落到鉛直面：vplane.py 影格 ax az bx bz u,v …（面過 A、B；輸出 沿面距離 s、高度 y、z）
import sys,numpy as np;sys.path.insert(0,'tools');import geo
n=int(sys.argv[1]);ax,az,bx,bz=map(float,sys.argv[2:6]);p=np.array([list(map(float,a.split(','))) for a in sys.argv[6:]]);e=np.array([bx-ax,0,bz-az]);e/=np.linalg.norm(e);X=geo.onplane(n,p,[ax,0,az],np.array([-e[2],0,e[0]]))
print(n,' | '.join(f'{(x-[ax,0,az])@e:.2f} {x[1]:.2f} ({x[0]:.2f},{x[2]:.2f})' for x in X))
