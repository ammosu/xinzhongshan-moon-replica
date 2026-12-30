# 逐格配適殘留的直線模糊：把重製畫面依候選長度、方向模糊後，與原片地面紋理的梯度共變異比較。fitblur.py 重製目錄 格,格…
import sys,cv2,numpy as np;from multiprocessing import Pool;cv2.setNumThreads(1)
d,F=sys.argv[1],list(map(int,sys.argv[2].split(',')))
def cov(g):
    g=g/(cv2.GaussianBlur(g,(0,0),8)+8);g=g-cv2.GaussianBlur(g,(0,0),4);gx=cv2.Sobel(g,cv2.CV_32F,1,0,ksize=3);gy=cv2.Sobel(g,cv2.CV_32F,0,1,ksize=3);c=[]
    for y in range(4,440,100):
        for x in range(4,900,100):a,b=gx[y:y+100,x:x+100],gy[y:y+100,x:x+100];c.append((np.mean(a*a),np.mean(a*b),np.mean(b*b)))
    return np.median(c,axis=0)
def ker(L,t):
    k=np.zeros((25,25),np.float32)
    for s in np.linspace(-.5,.5,81):x,y=12+L*s*np.cos(t),12+L*s*np.sin(t);i,j=int(x),int(y);u,v=x-i,y-j;k[j,i]+=(1-u)*(1-v);k[j,i+1]+=u*(1-v);k[j+1,i]+=(1-u)*v;k[j+1,i+1]+=u*v
    return k/k.sum()
def one(n):
    r=lambda f:cv2.imread(f,0).astype(np.float32)[1350:1850,60:1020];A=cov(r(f'ref/f1080/{n:04d}.jpg'));g=r(f'{d}/{n:04d}.png');best=None
    for L in (0,2,3,4,5,6,8,10,12,15):
        for t in np.radians(range(0,180,15)) if L else (0,):
            B=cov(cv2.filter2D(g,-1,ker(L,t)) if L else g);s=(A[0]+A[2])/(B[0]+B[2]);e=np.abs(A/(A[0]+A[2])-B/(B[0]+B[2])).sum()+.12*abs(np.log(s))   # 形狀為主、總能量為輔
            if best is None or e<best[0]:best=(e,L,np.degrees(t),s)
    return n,best
if __name__=='__main__':
    with Pool(9) as P:
        for n,(e,L,t,s) in P.imap(one,F):print(f'{n:4d} 長 {L:2d} 角 {t:3.0f} 能量比 {s:.2f} 誤差 {e:.2f}',flush=True)
