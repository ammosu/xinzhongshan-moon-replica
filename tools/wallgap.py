# 長牆日照比例：把牆面畫素沿日光投到地面座標（與樹冠空隙同一座標），比較原片與重製，找出該補的樹冠空隙
# wallgap.py 起格 迄格 間隔 [append]；先以 540 寬算正常、無葉影、深度、材質編號四組
import os;os.environ.setdefault("OPENBLAS_NUM_THREADS","2")
import sys,subprocess,numpy as np,cv2,concurrent.futures as cf,re;cv2.setNumThreads(1);sys.path.insert(0,'tools');import geo,ground
f0,f1,st=map(int,sys.argv[1:4]);F=list(range(f0,f1,st));x0,x1,z0,z1,s=-10.,5.,-42.,-16.,10;W,H=int((x1-x0)*s),int((z1-z0)*s);T='out/scratch/wg'
wid=[int(l.split()[0]) for l in open('out/scratch/ids/materials.txt')][:12]
def job(n):
    k=cv2.imread(f'{T}i/{n:04d}.png').astype(int);k=k[...,2]|(k[...,1]<<8)|(k[...,0]<<16);m=cv2.imread(f'{T}d/{n:04d}.png').astype(np.int64);D=2.**((m[...,2]+m[...,1]*256+m[...,0]*65536)/800000.-4)
    q=cv2.erode((k==8).astype(np.uint8),np.ones((5,5)))>0;v,u=np.nonzero(q);v,u=v[::3],u[::3]
    if len(u)<200:return None
    d=geo.ray(n,np.c_[u*2+1.,v*2+1.]);X=geo.C[n]+d*D[v,u][:,None];g=np.full(len(X),0.)
    for _ in range(3):a=X[:,0]+.5691*(X[:,1]-g);b=X[:,2]-1.4825*(X[:,1]-g);g=ground.ev(ground.cA,a,b)
    r=[]
    for p in (geo.img(n),f'{T}n/{n:04d}.png',f'{T}l/{n:04d}.png'):
        im=cv2.imread(p,0).astype(np.float32)
        if im.shape[1]!=540:im=cv2.resize(im,(540,960),interpolation=cv2.INTER_AREA)
        r.append(cv2.GaussianBlur(im,(0,0),2)[v,u])
    ro,rm=np.log(r[0]/r[2]),np.log(r[1]/r[2]);i=((a-x0)*s).astype(int);j=((b-z0)*s).astype(int);k=(i>=0)&(i<W)&(j>=0)&(j<H);c=(j*W+i)[k];N=np.bincount(c,minlength=W*H);A,B=[np.where(N>1,np.bincount(c,t[k],minlength=W*H)/np.maximum(N,1),np.nan) for t in (ro,rm)];return n,A,B
if __name__=='__main__':
    L=','.join(map(str,F));C=['./build/render','--list',L,'--width','540'];P=[subprocess.Popen(C+['--seq',T+a]+b,stderr=subprocess.DEVNULL) for a,b in (('n',['--spp','24']),('l',['--spp','24','--noleafshadow']),('d',['--spp','1','--depth']),('i',['--spp','1','--ids']))];[p.wait() for p in P]
    with cf.ProcessPoolExecutor(8) as ex:R=[x for x in ex.map(job,F) if x]
    A=np.array([r[1] for r in R]);B=np.array([r[2] for r in R]);g=np.zeros(len(R))
    import warnings;warnings.simplefilter('ignore')
    for _ in range(12):S=np.nanmedian(A-g[:,None],0);g=np.nan_to_num(np.nanmedian(A-S,1))
    S=np.nanmedian(A-g[:,None],0);M=np.nanmedian(B,0);r=np.repeat(z0+(np.arange(H)+.5)/s,W)>-24.;S-=np.nanpercentile(S[r],88);S,M=np.exp(S).reshape(H,W),np.exp(M).reshape(H,W);np.savez(T+'.npz',S=S,M=M,box=[x0,x1,z0,z1,s])
    def vis(q):
        im=cv2.cvtColor(cv2.resize(np.nan_to_num(np.clip(q,0,1.2)/1.2*255).astype(np.uint8),None,fx=6,fy=6,interpolation=cv2.INTER_NEAREST),cv2.COLOR_GRAY2BGR)
        for x in range(int(x0),int(x1)):cv2.line(im,(int((x-x0)*6*s),0),(int((x-x0)*6*s),9999),(0,120,120),1);cv2.putText(im,str(x),(int((x-x0)*6*s)+2,12),0,.5,(0,0,255),1)
        for z in range(int(z0),int(z1)):cv2.line(im,(0,int((z-z0)*6*s)),(9999,int((z-z0)*6*s)),(0,120,120),1);cv2.putText(im,str(z),(2,int((z-z0)*6*s)+14),0,.5,(0,0,255),1)
        return im
    cv2.imwrite(T+'.jpg',np.hstack([vis(S),vis(M)]))
    ok=np.isfinite(S)&np.isfinite(M);print('原片日照比例',float((S[ok]>.8).mean()),'重製',float((M[ok]>.8).mean()),'格增益',g.round(2))
    if len(sys.argv)>4:
        # 原片亮而重製暗 → 樹冠空隙；原片暗而重製亮 → 畫面外葉團
        import canopy_util as cu
        z=np.repeat(z0+(np.arange(H)+.5)/s,W).reshape(H,W);ok&=z>-26.5;k3=np.ones((3,3),np.uint8);near=lambda q:cv2.dilate(q.astype(np.uint8),k3)>0
        G=cv2.morphologyEx((ok&(S>.80)&near(np.nan_to_num(M,nan=1)<.80)).astype(np.uint8),cv2.MORPH_CLOSE,k3);A=cv2.morphologyEx((ok&(S<.62)&(np.nan_to_num(M,nan=0)>.72)).astype(np.uint8),cv2.MORPH_OPEN,k3)
        g=[(x0+(x+.5)/s,z0+(y+.5)/s,r) for x,y,r in cu.discs(G,s,.11,120,.75)];a=cu.clumps([(x0+(x+.5)/s,z0+(y+.5)/s,r) for x,y,r in cu.discs(A,s,.12,60,.8)])
        print('空隙',len(g),'補葉',len(a));open('data/canopy.txt','a').write(''.join('- %.2f %.2f %.2f\n'%q for q in g)+''.join('+ %.2f %.2f %.2f %.2f %.2f\n'%q for q in a))
