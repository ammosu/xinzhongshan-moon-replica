# 鋪面深淺校準：同一鏡位的原片與算圖，各取色塊內外的地面點，比較亮度比。route_tone.py 算圖資料夾(cmp_*) 格,格…
import sys;sys.path.insert(0,'tools')
import cv2,numpy as np,geo,os
from route_cmp import ID
def grid(n):
    v=np.array(open(n).read().split('\n',1)[1].split(),float);a,b,q,n,m=v[:5];return a,b,q,int(n),int(m),v[5:].reshape(int(m),int(n))*.01
G=[grid('data/route_ground_s.txt'),grid('data/route_ground_n.txt')]
def gy(x,z):
    a,b,q,n,m,H=G[0] if z.mean()>0 else G[1];return H[np.clip(((z-b)/q+.5).astype(int),0,m-1),np.clip(((x-a)/q+.5).astype(int),0,n-1)]
A=[]
for l in open('data/route_pave.txt'):
    a=l.split()
    if a and a[0]=='area':A.append((int(a[1]),np.array(a[3:],float).reshape(-1,2)))
d=sys.argv[1];R={1:[],2:[],3:[]}
for f in sys.argv[2].split(','):
    c=geo.C['r:'+f];im=[cv2.imread(f'ref/route/{f}.jpg'),cv2.imread(f'{d}/{ID[f]:04d}.png')];h,w=im[1].shape[:2];im[0]=cv2.resize(im[0],(w,h),interpolation=cv2.INTER_AREA)
    s=.06;xs=np.arange(c[0]-6,c[0]+6,s);zs=np.arange(c[2]-6,c[2]+6,s);X,Z=np.meshgrid(xs,zs);lab=np.zeros(X.shape,np.uint8);pts=[(k,np.c_[(p[:,0]-xs[0])/s,(p[:,1]-zs[0])/s].astype(np.int32)) for k,p in A]
    for k,p in pts:cv2.fillPoly(lab,[p],k)
    uv,D=geo.proj('r:'+f,np.stack([X,gy(X,Z),Z],-1).reshape(-1,3));u,v=uv[:,0]*w/1080,uv[:,1]*h/1920;ok=((D>.5)&(u>2)&(u<w-3)&(v>h*.45)&(v<h-3)).reshape(X.shape);Y=[]
    for q in im:
        g=((q[...,::-1]/255.)**2.2@[.2126,.7152,.0722]).astype(np.float32);g=cv2.blur(g,(3,3));Y.append(cv2.remap(g,u.reshape(X.shape).astype(np.float32),v.reshape(X.shape).astype(np.float32),cv2.INTER_LINEAR))
    for k,p in pts:
        if not k:continue
        m=np.zeros(lab.shape,np.uint8);cv2.fillPoly(m,[p],1);i=(cv2.erode(m,np.ones((5,5)))>0)&(lab==k)&ok;o=(cv2.dilate(m,np.ones((19,19)))>0)&(cv2.dilate(m,np.ones((5,5)))==0)&(lab==0)&ok
        if i.sum()>60 and o.sum()>60:R[k].append([np.median(y[i])/np.median(y[o]) for y in Y])
for k,v in R.items():
    if v:v=np.array(v);print('石料',k,len(v),'處　原片比值',np.round(np.percentile(v[:,0],[25,50,75]),3),'算圖',np.round(np.percentile(v[:,1],[25,50,75]),3))
