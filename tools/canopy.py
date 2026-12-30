# 由日照圖求樹冠空隙與畫面外葉團：data/canopy.txt 每列「- 落點x 落點z 半徑」或「+ x y z 半徑 密度」
# canopy.py [append] 日照npz… ：葉團高度取「所有影格都看不到」的最低值
import sys,numpy as np,cv2;sys.path.insert(0,'tools');import geo,ground
# 影子落點＝(x+.569h, z-1.4825h)
S1=np.array([-.5691,1.4825]);keep=sys.argv[1]=='append';files=sys.argv[1+keep:]
C=np.array([geo.C[n] for n in range(0,1200,6)])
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
gap,add=[],[]
for f in files:
    q=np.load(f);x0,x1,z0,z1,s=q['box'];a=np.exp(q['S']);b=np.exp(q['M']);H,W=a.shape
    a=np.where(a>1.12,np.nan,a);X,Z=np.meshgrid(x0+(np.arange(W)+.5)/s,z0+(np.arange(H)+.5)/s)
    ok=np.isfinite(a)&np.isfinite(b);ok&=~((Z>-11)&(X<-2.45))&(Z>-41.5)
    fo=np.clip((a-.45)/.42,0,1);fm=np.clip((b-.45)/.45,0,1);fo=np.where(ok,fo,np.nan)
    G=ok&(fo>np.where(Z>-5.0,.95,np.where(Z>-7.4,.86,.58)))&(cv2.dilate((np.nan_to_num(fm,nan=1)<np.where(np.nan_to_num(fo,nan=0)>.82,.90,.75)).astype(np.uint8),np.ones((9,9)))>0)
    f0=np.nan_to_num(fo,nan=0);lo=cv2.GaussianBlur(f0.astype(np.float32),(0,0),9)/np.maximum(cv2.GaussianBlur(ok.astype(np.float32),(0,0),9),1e-3);G2=ok&(Z<-10.5)&(f0-lo>.09)&(f0>.20)&(np.nan_to_num(fm,nan=1)<.55)   # 樹蔭裡的小光點
    A=ok&(fo<np.where(Z>-5.0,.75,np.where(Z>-7.4,.3,.42)))&(np.nan_to_num(fm,nan=0)>.55)&(f==files[0])
    A=cv2.morphologyEx(A.astype(np.uint8),cv2.MORPH_OPEN,np.ones((3,3)));G=cv2.morphologyEx(G.astype(np.uint8),cv2.MORPH_OPEN,np.ones((3,3)))|G2.astype(np.uint8)
    print(f,'gap area',G.sum()/s/s,'add area',A.sum()/s/s)
    for x,y,r in discs(G,s,.075,260,.9):gap.append((x0+x/s,z0+y/s,r))
    for x,y,r in discs(A,s,.15,110,1.0):
        px,pz=x0+x/s,z0+y/s;gy=float(np.ravel(ground.ev(ground.cA,np.array([px]),np.array([pz])))[0])
        for h in np.arange(4.2,11,.4):
            p=np.array([px+S1[0]*h,gy+h,pz+S1[1]*h])
            if not visible(p,r):add.append((*p,r,1-float(np.nan_to_num(fo[y,x],nan=.3))));break
        else:print('no hidden height',px,pz)
old=[l for l in open('data/canopy.txt') if l.strip()] if keep else ['# 樹冠量測：「- 日照落點 x z 半徑」為樹冠空隙，「+ x y z 半徑 密度」為畫面外葉團\n']
c=next((i for i,l in enumerate(old) if l.startswith('# 小光點')),len(old));old,tail=old[:c],old[c:]
open('data/canopy.txt','w').write(''.join(old)+''.join('- %.2f %.2f %.2f\n'%g for g in gap)+''.join('+ %.2f %.2f %.2f %.2f %.2f\n'%g for g in add)+''.join(tail));print(len(gap),'gaps',len(add),'adds; heights',np.round(sorted({round(a[1],1) for a in add}),1)[:20])
