# 局部聯合求解：指定格段內 log(原/製) = 逐格曝光 + 材質偏差 + 鋪面位置偏差（1 公尺格，依石料分開）。
# latefit.py 重製目錄 id目錄 F0 F1 步距 [材質先驗] ；輸出 out/scratch/latefit.npz 與文字表
import sys,numpy as np,cv2;sys.path.insert(0,'tools');import geo,ground
d,idd=sys.argv[1:3];F=list(range(int(sys.argv[3]),int(sys.argv[4])+1,int(sys.argv[5])));RID=float(sys.argv[6]) if len(sys.argv)>6 else 3.
lin=lambda x:np.log((((x/255)+.055)/1.055)**2.4);CE=float(sys.argv[7]) if len(sys.argv)>7 else 1.;X0,Z0,NX,NZ=(-12,-56,20,16) if CE==1 else (-16,-56,int(26/CE),int(68/CE));O=[]
names={int(l.split()[0]):l.split()[1:] for l in open(f'{idd}/materials.txt')}
vv,uu=np.meshgrid(np.arange(480)*4+2,np.arange(270)*4+2,indexing='ij')
for n in F:
    a=cv2.resize(cv2.imread(geo.img(n)),(270,480),interpolation=cv2.INTER_AREA).astype(float);b=cv2.imread(f'{d}/{n:04d}.png');b=cv2.resize(b,(270,480),interpolation=cv2.INTER_AREA).astype(float)
    i=cv2.imread(f'{idd}/{n:04d}.png').astype(np.int32);i=i[...,2]|(i[...,1]<<8)|(i[...,0]<<16);i=cv2.resize(i.astype(np.float32),(540,960),interpolation=0);k=cv2.erode((cv2.morphologyEx(i,cv2.MORPH_GRADIENT,np.ones((3,3)))==0).astype(np.uint8),np.ones((3,3)))>0;i=i[::2,::2].astype(int);k=k[::2,::2]
    k&=(a.min(2)>9)&(b.min(2)>9)&(a.max(2)<247)&(b.max(2)<247);y=(lin(a)-lin(b))[...,::-1]
    r=geo.ray(n,np.c_[uu.ravel(),vv.ravel()].astype(float)).reshape(480,270,3);C=geo.C[n];h=.35
    pv=(i>4000)&(i<4010)&(r[...,1]<-.05);P=np.zeros((480,270,2))
    for _ in range(4):
        t=(h-C[1])/np.where(r[...,1]<-.05,r[...,1],-1);P[...,0]=C[0]+r[...,0]*t;P[...,1]=C[2]+r[...,2]*t;h=ground.ev(ground.cA,P[...,0],P[...,1])
    cx=np.floor((P[...,0]-X0)/CE).astype(int);cz=np.floor((P[...,1]-Z0)/CE).astype(int);ok=pv&(cx>=0)&(cx<NX)&(cz>=0)&(cz<NZ)
    key=np.where(ok,1000000+(i-4001)*10000+cz*NX+cx,np.where((i<4000),i,-1));key[~k]=-1
    for q in np.unique(key[key>=0]):
        s=key==q;c=s.sum()
        if c>=25:O.append((n,q,min(c,1500)**.5,*np.median(y[s],0)))
O=np.array(O,float);f=np.searchsorted(F,O[:,0]);K=np.unique(O[:,1]);m=np.searchsorted(K,O[:,1]);w0=O[:,2];Y=O[:,3:];g=np.zeros((len(F),3));A=np.zeros((len(K),3));w=w0.copy()
for it in range(400):
    for j in range(3):
        r=Y[:,j]-A[m,j];g[:,j]=np.bincount(f,w*r,len(F))/np.bincount(f,w,len(F));r=Y[:,j]-g[f,j];A[:,j]=np.bincount(m,w*r,len(K))/(np.bincount(m,w,len(K))+RID*8)
    if it>50:w=w0/(1+(np.abs((Y-g[f]-A[m]).mean(1))/.25)**2)
print('曝光',' '.join(f'{n}:{np.exp(g[k]).mean():.2f}' for k,n in enumerate(F)));print('曝光色偏',' '.join('%d:%s'%(n,(np.exp(g[k]-g[k].mean())).round(2)) for k,n in enumerate(F) if k%5==0))
W=np.bincount(m,w0,len(K))
for i in np.argsort(-W):
    if K[i]<1e6 and W[i]>120:print('%6.0f'%W[i],int(K[i]),np.exp(A[i]).round(2),names[int(K[i])][0],'%02x%02x%02x'%tuple(int(255*float(v)+.5) for v in names[int(K[i])][1:4]))
for c in range(7):
    T=np.full((NZ,NX),np.nan)
    for i,q in enumerate(K):
        if q>=1e6 and int(q-1e6)//10000==c:e=int(q-1e6)%10000;T[e//NX,e%NX]=np.exp(A[i].mean())
    if np.isfinite(T).sum()>5:
        print('石料',c,'欄 x=',X0,'..');[print('z%4d '%(Z0+j*CE),' '.join('%4.2f'%v if v==v else ' -- ' for v in T[j])) for j in range(NZ) if np.isfinite(T[j]).any()]
np.savez('out/scratch/latefit.npz',F=F,g=g,K=K,A=A,W=W)
pv=K>=1e6;c0=pv&(K<1010000);q=W[c0];a=A[c0].mean(1);mu=(q*a).sum()/q.sum();print('淺色鋪面位置離散 %.3f 平均 %.3f；其餘材質離散 %.3f'%(((q*(a-mu)**2).sum()/q.sum())**.5,mu,((W[~pv]*np.minimum(np.abs(A[~pv].mean(1)),1)**2).sum()/W[~pv].sum())**.5))
