# 每格地面紋理的梯度共變異：原片相對重製多出的方向性模糊（畫素向量），用來定 data/gain.txt 的快門與手震模糊。blur.py 重製目錄 格,格…
import sys,cv2,numpy as np;from multiprocessing import Pool;cv2.setNumThreads(1)
d,F=sys.argv[1],list(map(int,sys.argv[2].split(',')))
def cov(f):
    g=cv2.imread(f,0).astype(np.float32)[1350:1850,60:1020];g=g/(cv2.GaussianBlur(g,(0,0),8)+8);g-=cv2.GaussianBlur(g,(0,0),4);gx=cv2.Sobel(g,cv2.CV_32F,1,0,ksize=3);gy=cv2.Sobel(g,cv2.CV_32F,0,1,ksize=3)
    c=[]
    for y in range(4,440,100):
        for x in range(4,900,100):
            a,b=gx[y:y+100,x:x+100],gy[y:y+100,x:x+100];c.append((np.mean(np.clip(a,-1,1)**2),np.mean(a*b),np.mean(b**2)))
    return np.median(c,axis=0)
def one(n):
    A,B=cov(f'ref/f1080/{n:04d}.jpg'),cov(f'{d}/{n:04d}.png');M=lambda c:np.array([[c[0],c[1]],[c[1],c[2]]]);W=np.linalg.inv(np.linalg.cholesky(M(B)));Q=W@M(A)@W.T;w,V=np.linalg.eigh(Q);v=np.linalg.solve(np.linalg.cholesky(M(B)).T,V[:,0]) if 0 else V[:,0]
    return n,w[0],w[1],v
if __name__=='__main__':
    with Pool(8) as P:
        for n,a,b,v in P.map(one,F):print(f'{n:4d} 弱軸 {a:.2f} 強軸 {b:.2f} 比 {np.sqrt(a/b):.2f} 模糊方向 ({v[0]:+.2f},{v[1]:+.2f})'+('  ←' if np.sqrt(a/b)<.72 else ''))
