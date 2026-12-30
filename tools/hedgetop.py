# 右側長牆上綠籬的頂高剖面：由牆頂往上找綠葉結束處，換算成綠籬中線上的高度。hedgetop.py 來源(ref|目錄)…
import sys,cv2,numpy as np
sys.path.insert(0,'tools');import geo
L=np.array([[-5.7,-21.2],[-5.95,-22.7],[-5.85,-24.2],[-5.52,-26.4],[-5.12,-28.6],[-4.75,-30.6],[-4.5,-32.2]]);s=np.r_[0,np.cumsum(np.hypot(*np.diff(L,axis=0).T))];S=np.arange(0,s[-1],.35);Q=np.stack([np.interp(S,s,L[:,j]) for j in (0,1)],1)
def run(src):
    T=[[] for _ in S]
    for n in range(500,690,10):
        im=cv2.imread(f'ref/f1080/{n:04d}.jpg' if src=='ref' else f'{src}/{n:04d}.png')
        if im is None:continue
        f=im.astype(np.float32);b,g,r=f[...,0],f[...,1],f[...,2];m=((g>b*1.08)&(g>=r*.93)&(f.mean(2)<165)|(f.mean(2)<42)).astype(np.float32);m=cv2.blur(m,(25,17))
        for i,(x,z) in enumerate(Q):
            H=np.arange(1.7,3.6,.02);uv,d=geo.proj(n,np.c_[np.full(len(H),x),H,np.full(len(H),z)])
            if d.min()<1 or d.max()>7 or not np.isfinite(uv).all():continue
            u=uv.astype(int);ok=(u[:,0]>14)&(u[:,0]<1066)&(u[:,1]>10)&(u[:,1]<1910)
            if not ok.all():continue
            v=m[u[:,1],u[:,0]];k=0
            while k<len(H) and v[k]<.5:k+=1
            j=k
            while j<len(H) and v[j]>.45:j+=1
            if k<len(H) and j<len(H) and H[k]<2.6:T[i].append(H[j])
    return T
A=[run(s) for s in sys.argv[1:]]
for i in range(len(S)):print('z %.2f '%Q[i,1],'  '.join('頂 %.2f ±%.2f n%d'%(np.median(t[i]),np.std(t[i]),len(t[i])) if t[i] else '-' for t in A))
