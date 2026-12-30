# 石粒對照表：每種鋪面找幾塊純區，上原片、下重製，並列各頻帶對比。grainsheet.py 輸出 重製目錄 id目錄 格,格… [類別,…]
import sys,cv2,numpy as np;from multiprocessing import Pool;cv2.setNumThreads(1)
out,d,idd,fr=sys.argv[1:5];S=150;CL=list(map(int,sys.argv[5].split(','))) if len(sys.argv)>5 else [0,1,2,3,4,6]
def bands(im):
    g=cv2.cvtColor(im,cv2.COLOR_BGR2GRAY).astype(np.float32);s=[g]+[cv2.GaussianBlur(g,(0,0),k) for k in (.8,1.6,3.2,6.4)];return ' '.join('%4.1f'%(s[i]-s[i+1])[6:-6,6:-6].std() for i in range(4))+' m%d'%g.mean()
def one(n):
    i=cv2.imread(f'{idd}/{n:04d}.png').astype(np.int32);i=i[...,2]|(i[...,1]<<8)|(i[...,0]<<16);h=S//2+4;R=[]
    a=cv2.imread(f'ref/f1080/{n:04d}.jpg');b=cv2.imread(f'{d}/{n:04d}.png');A=cv2.blur(cv2.resize(cv2.cvtColor(a,cv2.COLOR_BGR2GRAY),(540,960),interpolation=cv2.INTER_AREA),(31,31))
    for c in CL:
        e=cv2.erode((i==4001+c).astype(np.uint8),np.ones((h,h)));e[:600]=0;e[960-h//2:]=0;e[:,:h//2]=0;e[:,540-h//2:]=0;ys,xs=np.nonzero(e)
        if len(ys)<20:continue
        j=np.flatnonzero(ys>ys.max()-40);j=j[np.argmax(A[ys[j],xs[j]])];x,y=xs[j]*2-S//2,ys[j]*2-S//2
        p=[cv2.resize(t[y:y+S,x:x+S],None,fx=2.6,fy=2.6,interpolation=cv2.INTER_CUBIC) for t in (a,b)];cv2.putText(p[0],f'c{c} {n}',(4,22),0,.7,(0,0,255),2);R.append((c,n,f'{c} {n:4d} ({x},{y}) 原 {bands(a[y:y+S,x:x+S])}  製 {bands(b[y:y+S,x:x+S])}',np.vstack(p)))
    return R
if __name__=='__main__':
    with Pool(8) as P:Q=[r for R in P.map(one,map(int,fr.split(','))) for r in R]
    rows=[]
    for c in CL:
        q=[r for r in Q if r[0]==c]
        for r in q:print(r[2])
        p=[r[3] for r in q[:6]]
        if p:rows.append(np.hstack(p+[np.zeros_like(p[0])]*(6-len(p))))
    cv2.imwrite(out,np.vstack(rows))
