# 樹冠量測共用：由遮罩取圓盤、由落點反推看不到的葉團高度
import numpy as np,cv2,geo,ground
S1=np.array([-.5691,1.4825]);C=np.array([geo.C[n] for n in range(0,1200,6)])
def visible(p,r):
    for n in range(0,1200,6):
        uv,z=geo.proj(n,p[None]);z=float(np.ravel(z)[0]);u,v=np.ravel(uv)[:2]
        if z>.2:
            m=r*1160/z+60
            if -m<u<1080+m and -m<v<1920+m and np.linalg.norm(p-geo.C[n])<25:return True
    return False
def discs(mask,s,rmin,nmax,shrink):
    out=[];m=mask.astype(np.uint8).copy()
    while len(out)<nmax:
        d=cv2.distanceTransform(cv2.copyMakeBorder(m,1,1,1,1,cv2.BORDER_CONSTANT),cv2.DIST_L2,5)[1:-1,1:-1];j=int(d.argmax());y,x=divmod(j,m.shape[1]);r=min(d[y,x]/s,.85)
        if r<rmin:break
        out.append((x,y,r));cv2.circle(m,(x,y),max(1,int(r*s*shrink)),0,-1)
    return out
def clumps(L,dens=.85):
    out=[]
    for px,pz,r in L:
        gy=float(np.ravel(ground.ev(ground.cA,np.array([px]),np.array([pz])))[0])
        for h in np.arange(4.2,11,.4):
            p=np.array([px+S1[0]*h,gy+h,pz+S1[1]*h])
            if not visible(p,r):out.append((*p,r,dens));break
        else:print('找不到隱藏高度',px,pz)
    return out
