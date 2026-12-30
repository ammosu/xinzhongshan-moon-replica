# 快速量測（座標用 480 寬量尺圖的畫素，可用 W= 改）。每行一題，從標準輸入讀：
#  h 格 u v x z      → 站在 (x,z) 的直立物，畫面 (u,v) 那點的高度 y（和離地高）
#  g 格 u v [離地高]  → 畫面那點落在實測地面（或地面上某高）的 x z
#  y 格 u v 高度y     → 畫面那點在水平面 y 上的 x z
#  t 格 u v 格 u v …  → 多格交會 x y z 與殘差
#  p 格 x y z         → 投影回畫面
#  l 格 u v x0 z0 x1 z1 → 落在過兩點的直立牆面上的位置（沿牆公尺、y、x、z）
#  H x z x z …         → 實測地面高
#  c x0 x1 z0 z1 [h0 h1] → 點雲統計：點數、y 的 5/50/95 百分位與最高
import sys,numpy as np
sys.path.insert(0,'tools');import geo
W=480
def grid(n):
    v=np.array(open(n).read().split('\n',1)[1].split(),float);a,b,q,n,m=v[:5];return a,b,q,int(n),int(m),v[5:].reshape(int(m),int(n))*.01
G=[grid('data/route_ground_s.txt'),grid('data/route_ground_n.txt')]
def gy(x,z):
    a,b,q,n,m,H=G[0] if z>0 else G[1];u=np.clip((x-a)/q,0,n-1.01);v=np.clip((z-b)/q,0,m-1.01);i=int(u);j=int(v);u-=i;v-=j;return (H[j,i]*(1-u)+H[j,i+1]*u)*(1-v)+(H[j+1,i]*(1-u)+H[j+1,i+1]*u)*v
def ray(f,u,v):
    k=1080/W;f='r:'+f;return geo.C[f],geo.ray(f,[float(u)*k,float(v)*k])[0]
for l in sys.stdin:
    a=l.split()
    if not a or a[0][0]=='#':continue
    if a[0].startswith('W='):W=int(a[0][2:]);continue
    try:
        if a[0]=='h':
            C,d=ray(*a[1:4]);x,z=map(float,a[4:6]);t=np.hypot(x-C[0],z-C[2])/np.hypot(d[0],d[2]);y=C[1]+d[1]*t;off=np.degrees(np.arctan2(d[0],-d[2])-np.arctan2(x-C[0],-(z-C[2])));print(l.strip(),'→ y %.2f 離地 %.2f（方位差 %.1f°）'%(y,y-gy(x,z),off))
        elif a[0]=='g':
            C,d=ray(*a[1:4]);up=float(a[4]) if len(a)>4 else 0;t=.3;p=C
            while t<150:
                p=C+d*t
                if p[1]<gy(p[0],p[2])+up:break
                t+=.02
            print(l.strip(),'→ %.2f %.2f（y %.2f）'%(p[0],p[2],p[1]))
        elif a[0]=='y':
            C,d=ray(*a[1:4]);t=(float(a[4])-C[1])/d[1];p=C+d*t;print(l.strip(),'→ %.2f %.2f'%(p[0],p[2]))
        elif a[0]=='t':
            o=[('r:'+a[i],float(a[i+1])*1080/W,float(a[i+2])*1080/W) for i in range(1,len(a),3)];X,e=geo.tri(o);print(l.strip(),'→ %.2f %.2f %.2f 離地 %.2f 殘差'%(*X,X[1]-gy(X[0],X[2])),e)
        elif a[0]=='p':
            uv,D=geo.proj('r:'+a[1],[float(q) for q in a[2:5]]);print(l.strip(),'→ %.0f %.0f 深 %.1f'%(*(uv[0]*W/1080),D[0]))
        elif a[0]=='l':
            C,d=ray(*a[1:4]);x0,z0,x1,z1=map(float,a[4:8]);e=np.array([x1-x0,z1-z0]);L=np.hypot(*e);e/=L;n=np.array([-e[1],e[0]]);t=((x0-C[0])*n[0]+(z0-C[2])*n[1])/(d[0]*n[0]+d[2]*n[1]);p=C+d*t;print(l.strip(),'→ 沿牆 %.2f y %.2f（%.2f %.2f）離地 %.2f'%((p[0]-x0)*e[0]+(p[2]-z0)*e[1],p[1],p[0],p[2],p[1]-gy(p[0],p[2])))
        elif a[0]=='H':print('地面',' '.join(f'({x},{z}):{gy(float(x),float(z)):.2f}' for x,z in zip(a[1::2],a[2::2])))
        elif a[0]=='c':
            v=list(map(float,a[1:]));X=geo.XR;m=(X[:,0]>v[0])&(X[:,0]<v[1])&(X[:,2]>v[2])&(X[:,2]<v[3]);g=gy((v[0]+v[1])/2,(v[2]+v[3])/2)
            if len(v)>4:m&=(X[:,1]-g>v[4])&(X[:,1]-g<v[5])
            Y=X[m][:,1];print(l.strip(),'→',len(Y),'點',np.round(np.percentile(Y,[5,50,95,99.5]),2) if len(Y) else '','地面 %.2f'%g)
    except Exception as e:print(l.strip(),'錯誤',e)
