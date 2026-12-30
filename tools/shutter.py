# 由鋪面紋理在運動方向上的模糊量推估每格快門（以一格時間為 1）。shutter.py 根目錄 快門,快門… 格,格…（根目錄/快門值/%04d.png）
import sys,cv2,numpy as np;sys.path.insert(0,'tools');import geo;from multiprocessing import Pool;cv2.setNumThreads(1)
root,S,F=sys.argv[1],sys.argv[2].split(','),list(map(int,sys.argv[3].split(',')))
R=[(120,1450,420,1750),(420,1550,720,1850),(660,1450,960,1750)]
def ani(f,n):
    g=cv2.imread(f,0).astype(np.float32);o=[]
    for x0,y0,x1,y1 in R:
        u,v=(x0+x1)/2,(y0+y1)/2;d=geo.ray(n,[(u,v)])[0];C=geo.C[n];P=C+d*(-1.45/d[1]);m=geo.proj(min(1199,n+1),P[None])[0][0]-geo.proj(n,P[None])[0][0];L=np.hypot(*m);m=m/max(L,1e-6)
        p=g[y0:y1,x0:x1];p=p-cv2.GaussianBlur(p,(0,0),5);gx=cv2.Sobel(p,cv2.CV_32F,1,0,ksize=3)[4:-4,4:-4];gy=cv2.Sobel(p,cv2.CV_32F,0,1,ksize=3)[4:-4,4:-4]
        a=np.median(np.abs(gx*m[0]+gy*m[1]));b=np.median(np.abs(-gx*m[1]+gy*m[0]));o.append((L,a/b))
    return o
def one(n):
    A=ani(f'ref/f1080/{n:04d}.jpg',n);B=[ani(f'{root}/{s}/{n:04d}.png',n) for s in S];r=[]
    for i in range(3):r.append(('%.0f px 原 %.2f | '%(A[i][0],A[i][1]))+' '.join('%.2f'%b[i][1] for b in B))
    return n,r
if __name__=='__main__':
    with Pool(8) as P:
        for n,r in P.map(one,F):print(n,'   '.join(r))
