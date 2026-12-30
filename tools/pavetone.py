# 鋪面低頻明暗表：log(原/製) = 逐格曝光 + 材質／石料偏差 + 位置偏差（2 公尺格，石料共用，相鄰格平滑）。
# pavetone.py 重製目錄 id目錄 F0 F1 步距 [阻尼]：把位置偏差乘進 data/pavetone.txt（倍率，欄 x=-16..、列 z=-56..）
import sys,os,numpy as np,cv2;sys.path.insert(0,'tools');import geo,ground
d,idd=sys.argv[1:3];F=list(range(int(sys.argv[3]),int(sys.argv[4])+1,int(sys.argv[5])));K0=float(sys.argv[6]) if len(sys.argv)>6 else .85
X0,Z0,CE,NX,NZ=-16,-56,2.,13,34;lin=lambda x:np.log((((x/255)+.055)/1.055)**2.4);O=[];vv,uu=np.meshgrid(np.arange(480)*4+2,np.arange(270)*4+2,indexing='ij')
for n in F:
    f=lambda x:cv2.resize(x,(270,480),interpolation=cv2.INTER_AREA).astype(float);a=f(cv2.imread(geo.img(n)));b=f(cv2.imread(f'{d}/{n:04d}.png'))
    i=cv2.imread(f'{idd}/{n:04d}.png').astype(np.int32);i=i[...,2]|(i[...,1]<<8)|(i[...,0]<<16);i=cv2.resize(i.astype(np.float32),(540,960),interpolation=0);k=cv2.erode((cv2.morphologyEx(i,cv2.MORPH_GRADIENT,np.ones((3,3)))==0).astype(np.uint8),np.ones((3,3)))>0;i=i[::2,::2].astype(int);k=k[::2,::2]
    k&=(a.min(2)>9)&(b.min(2)>9)&(a.max(2)<247)&(b.max(2)<247);y=(lin(a)-lin(b))[...,::-1];r=geo.ray(n,np.c_[uu.ravel(),vv.ravel()].astype(float)).reshape(480,270,3);C=geo.C[n];h=.35;pv=(i>4000)&(i<4010)&(r[...,1]<-.05);P=np.zeros((480,270,2))
    for _ in range(4):
        t=(h-C[1])/np.where(r[...,1]<-.05,r[...,1],-1);P[...,0]=C[0]+r[...,0]*t;P[...,1]=C[2]+r[...,2]*t;h=ground.ev(ground.cA,P[...,0],P[...,1])
    cx=np.floor((P[...,0]-X0)/CE).astype(int);cz=np.floor((P[...,1]-Z0)/CE).astype(int);ok=pv&(cx>=0)&(cx<NX)&(cz>=0)&(cz<NZ);cell=np.where(ok,cz*NX+cx,-1)
    key=np.where(k,i*1000+cell+1,-1)
    for q in np.unique(key[key>0]):
        s=key==q;c=s.sum()
        if c>=25 and not(q//1000>4000 and q%1000==0):O.append((n,q//1000,q%1000-1,min(c,1500)**.5,*np.median(y[s],0)))
O=np.array(O,float);f=np.searchsorted(F,O[:,0]);M=np.unique(O[:,1]);m=np.searchsorted(M,O[:,1]);c=O[:,2].astype(int);pv=c>=0;w0=O[:,3];Y3=O[:,4:7];Y=Y3.mean(1);g=np.zeros(len(F));A=np.zeros(len(M));L=np.zeros(NX*NZ);w=w0.copy();LAM=25.
nb=lambda T:(np.pad(T,1,mode='edge')[:-2,1:-1]+np.pad(T,1,mode='edge')[2:,1:-1]+np.pad(T,1,mode='edge')[1:-1,:-2]+np.pad(T,1,mode='edge')[1:-1,2:])
def solve(Y,w,rob):
    g=np.zeros(len(F));A=np.zeros(len(M));L=np.zeros(NX*NZ)
    for it in range(400):
        lc=np.where(pv,L[np.maximum(c,0)],0);r=Y-A[m]-lc;g=np.bincount(f,w*r,len(F))/np.bincount(f,w,len(F));r=Y-g[f]-lc;A=np.bincount(m,w*r,len(M))/(np.bincount(m,w,len(M))+24)
        r=Y-g[f]-A[m];num=np.bincount(c[pv],(w*r)[pv],NX*NZ);den=np.bincount(c[pv],w[pv],NX*NZ);N=nb(L.reshape(NZ,NX)).ravel();L=(num+LAM*N)/(den+4*LAM+6)
        if rob and it>50:w=w0/(1+(np.abs(Y-g[f]-A[m]-np.where(pv,L[np.maximum(c,0)],0))/.25)**2)
    return g,A,L,w
g,A,L,w=solve(Y,w,1);LC=np.stack([solve(Y3[:,c]-Y,w,0)[2] for c in range(3)],-1)
rs=lambda e:float((w0*np.minimum(np.abs(e),1)).sum()/w0.sum());print('殘差 無位置項 %.3f 有位置項 %.3f'%(rs((Y-g[f]-A[m])[pv].repeat(1)) if 0 else (w0[pv]*np.abs((Y-g[f]-A[m])[pv])).sum()/w0[pv].sum(),(w0[pv]*np.abs((Y-g[f]-A[m]-L[np.maximum(c,0)])[pv])).sum()/w0[pv].sum()))
p='data/pavetone.txt';T=np.loadtxt(p).reshape(NZ,NX,3) if os.path.exists(p) else np.ones((NZ,NX,3));T=np.clip(T*np.exp(K0*(L[:,None]+LC)).reshape(NZ,NX,3),.45,1.7)
np.savetxt(p,T.reshape(NZ,-1),fmt='%.2f',header='鋪面低頻明暗與色偏倍率（r g b）：每格 2 公尺，欄為 x=-16 起往東，列為 z=-56 起往南（tools/pavetone.py 量得）');print('色偏範圍',np.exp(LC).min(0).round(2),np.exp(LC).max(0).round(2))
