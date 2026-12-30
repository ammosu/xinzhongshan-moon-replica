# 量尺圖：把實測地面的公尺格線投影到原片，直接讀座標。route_ruler.py 輸出.jpg 格[,格…] [每格寬=560] [每列=4] [離地高=0] [可視距離=22]
# 黃線 x、青線 z，每公尺一線，每 2 公尺（遠處 5 公尺）標數字；「離地高」可畫在牆頂或平台高度
import sys,cv2,numpy as np
sys.path.insert(0,'tools');import geo
from concurrent.futures import ThreadPoolExecutor as T
cv2.setNumThreads(1);o=sys.argv[1];w=int(sys.argv[3]) if len(sys.argv)>3 else 560;nc=int(sys.argv[4]) if len(sys.argv)>4 else 4;up=float(sys.argv[5]) if len(sys.argv)>5 else 0;far=float(sys.argv[6]) if len(sys.argv)>6 else 22;h=w*16//9
def grid(n):
    v=np.array(open(n).read().split('\n',1)[1].split(),float);a,b,q,n,m=v[:5];return a,b,q,int(n),int(m),v[5:].reshape(int(m),int(n))*.01
G=[grid('data/route_ground_s.txt'),grid('data/route_ground_n.txt')]
def gy(x,z):
    a,b,q,n,m,H=G[0] if np.mean(z)>0 else G[1];u=np.clip((x-a)/q,0,n-1.01);v=np.clip((z-b)/q,0,m-1.01);i=u.astype(int);j=v.astype(int);u=u-i;v=v-j;return (H[j,i]*(1-u)+H[j,i+1]*u)*(1-v)+(H[j+1,i]*(1-u)+H[j+1,i+1]*u)*v
def f(n):
    n='r:'+n if n[:2]!='r:' else n;im=cv2.imread(geo.img(n));s=w/1080;im=cv2.resize(im,(w,h),interpolation=cv2.INTER_AREA);C=geo.C[n];R=geo.R[n];d=R[2];cx,cz=C[0]+d[0]*far*.45,C[2]+d[2]*far*.45;r=int(far*.6)
    X0,Z0=int(round(cx)),int(round(cz))
    def P(x,z):
        x=np.asarray(x,float);z=np.asarray(z,float);p=np.c_[x,gy(x,z)+up,z];uv,D=geo.proj(n,p);q=(p-C)@R.T;bad=(D<.35)|(np.abs(q[:,0])>1.2*D)|(np.abs(q[:,1])>1.6*D);uv=uv*s;uv[bad]=np.nan;return uv
    t=np.arange(-r,r+.01,.25)
    for ax in (0,1):
        for k in range(-r,r+1):
            c=(X0 if ax==0 else Z0)+k;uv=P(np.full_like(t,c),Z0+t) if ax==0 else P(X0+t,np.full_like(t,c));col=(0,220,255) if ax==0 else (255,220,0);th=2 if c%5==0 else 1
            for a,b in zip(uv[:-1],uv[1:]):
                if np.isfinite(a).all() and np.isfinite(b).all() and np.abs(a-b).max()<400:cv2.line(im,tuple(int(v) for v in a),tuple(int(v) for v in b),col,th,cv2.LINE_AA)
    for a in range(-r,r+1):
        for b in range(-r,r+1):
            x,z=X0+a,Z0+b;D=np.hypot(x-C[0],z-C[2]);st=1 if D<4 else 2 if D<11 else 5
            if x%st or z%st:continue
            u=P([x],[z])[0]
            if np.isfinite(u).all() and 0<u[0]<w-20 and 10<u[1]<h:
                q=f'{x},{z}';p=(int(u[0])+2,int(u[1])-2);cv2.putText(im,q,p,0,.36,(0,0,0),3,cv2.LINE_AA);cv2.putText(im,q,p,0,.36,(255,255,255),1,cv2.LINE_AA)
    cv2.putText(im,n[2:],(5,18),0,.6,(0,0,0),4);cv2.putText(im,n[2:],(5,18),0,.6,(0,255,0),1);return im
with T(4) as t:I=list(t.map(f,sys.argv[2].split(',')))
while len(I)%nc:I.append(np.zeros_like(I[0]))
cv2.imwrite(o,np.vstack([np.hstack(I[k:k+nc]) for k in range(0,len(I),nc)]),[1,90])
