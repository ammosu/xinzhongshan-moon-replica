# 點雲俯視圖：看樓房、牆、樹的平面位置。route_plan.py 輸出 x0 x1 z0 z1 [每公尺像素=11] [最低離地=2.5] [最高=60]
# 畫面右為東、上為北；顏色取點雲原色，亮度依點數；每 10 公尺標座標，紅線為路線
import sys,numpy as np,cv2
sys.path.insert(0,'tools');import geo
o=sys.argv[1];x0,x1,z0,z1=map(float,sys.argv[2:6]);s=float(sys.argv[6]) if len(sys.argv)>6 else 11;h0=float(sys.argv[7]) if len(sys.argv)>7 else 2.5;h1=float(sys.argv[8]) if len(sys.argv)>8 else 60
P=np.array([[float(a) for a in l.split()] for l in open('data/route_path.txt') if l[0]!='#'])
def grid(n):
    L=open(n).read().split('\n',1);v=np.array(L[1].split(),float) if L[0].startswith('#') else None;x,z,q,a,b=v[:5];return x,z,q,int(a),int(b),v[5:].reshape(int(b),int(a))*.01
G=[grid('data/route_ground_s.txt'),grid('data/route_ground_n.txt')]
def gy(X):
    r=np.zeros(len(X))
    for k,(a,b,q,n,m,H) in enumerate(G):
        i=np.clip(((X[:,0]-a)/q).astype(int),0,n-1);j=np.clip(((X[:,2]-b)/q).astype(int),0,m-1);w=(X[:,2]>40) if k==0 else (X[:,2]<-46);r[w]=H[j,i][w]
    return r
X=geo.XR;m=(X[:,0]>x0)&(X[:,0]<x1)&(X[:,2]>z0)&(X[:,2]<z1);X=X[m];C=geo.XRrgb[m].astype(float);h=X[:,1]-gy(X);m=(h>h0)&(h<h1);X=X[m];C=C[m]
W=int((x1-x0)*s);H=int((z1-z0)*s);i=((X[:,0]-x0)*s).astype(int).clip(0,W-1);j=((X[:,2]-z0)*s).astype(int).clip(0,H-1)
n=np.zeros((H,W));A=np.zeros((H,W,3));np.add.at(n,(j,i),1);np.add.at(A,(j,i),C);k=np.ones((3,3));n2=cv2.filter2D(n,-1,k,borderType=cv2.BORDER_CONSTANT);A=cv2.filter2D(A,-1,k,borderType=cv2.BORDER_CONSTANT)/np.maximum(n2,1)[...,None]
if A.max()<=1.01:A*=255
im=(A[...,::-1]*np.clip(.35+n2/6,0,1)[...,None]*(n2>0)[...,None]*1.25).clip(0,255).astype(np.uint8)
for v in np.arange(np.ceil(x0/5)*5,x1,5):
    q=int((v-x0)*s);cv2.line(im,(q,0),(q,H),(70,70,70) if v%10==0 else (38,38,38),1)
    if v%10==0:cv2.putText(im,f'{v:.0f}',(q+2,12),0,.42,(0,255,255),1)
for v in np.arange(np.ceil(z0/5)*5,z1,5):
    q=int((v-z0)*s);cv2.line(im,(0,q),(W,q),(70,70,70) if v%10==0 else (38,38,38),1)
    if v%10==0:cv2.putText(im,f'{v:.0f}',(2,q-2),0,.42,(0,255,255),1)
cv2.polylines(im,[((P-[x0,z0])*s).astype(np.int32)],False,(60,60,255),1);cv2.imwrite(o,im,[1,90]);print(o,im.shape,len(X))
