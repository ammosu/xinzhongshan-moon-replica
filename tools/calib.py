# 顏色校正：依材質編號比較原片與重製的中位數。calib.py 重製目錄 id目錄 格,格… [最少畫素]
import sys,numpy as np,cv2,collections;from multiprocessing import Pool;cv2.setNumThreads(1)
d,idd,fr=sys.argv[1:4];mn=int(sys.argv[4]) if len(sys.argv)>4 else 1500
mt={int(l.split()[0]):l.split()[1:] for l in open(f'{idd}/materials.txt')};T=collections.defaultdict(list)
def one(n):
    R=[];a=cv2.imread(f'ref/f1080/{n:04d}.jpg');b=cv2.imread(f'{d}/{n:04d}.png');i=cv2.imread(f'{idd}/{n:04d}.png').astype(np.int32);i=i[...,2]|(i[...,1]<<8)|(i[...,0]<<16)
    f=lambda x:cv2.resize(x,(540,960),interpolation=cv2.INTER_AREA);a,b=f(a),f(b);i=i[1::2,1::2] if i.shape[1]==1080 else i
    k=cv2.erode((cv2.morphologyEx(i.astype(np.float32),cv2.MORPH_GRADIENT,np.ones((3,3)))==0).astype(np.uint8),np.ones((3,3)))>0
    u,c=np.unique(i[k],return_counts=True)
    for m in u[(c>=mn)]:
        q=k&(i==m);R.append((m,(n,q.sum(),np.percentile(a[q][:,::-1],(20,50,80),axis=0),np.percentile(b[q][:,::-1],(20,50,80),axis=0))))
    return R
with Pool(8) as P:
    for R in P.map(one,map(int,fr.split(','))):
        for m,x in R:T[m].append(x)
for m,r in sorted(T.items(),key=lambda x:-sum(q[1] for q in x[1])):
    c=[round(255*max(0,float(v))**(1/2.2)) for v in mt[m][1:]] if m in mt else '';print(f'#{m} '+(f'鋪面{m-4001} ' if m>4000 else '')+f'型{mt[m][0] if m in mt else "?"} 色{c}')
    for n,s,p,q in r:print(f'   {n:4d} {s:6d}  原 '+' | '.join('%3d,%3d,%3d'%tuple(x) for x in p)+'   製 '+' | '.join('%3d,%3d,%3d'%tuple(x) for x in q))
