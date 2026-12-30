# 右側長牆：量牆頂線與綠籬頂線的高度差（原片與重製用同一偵測法相減）。walltop.py 重製目錄
import sys,re,cv2,numpy as np
sys.path.insert(0,'tools');import geo
d=sys.argv[1];src=open('src/walls.hpp').read();W=re.search(r'W1=\{(.*?)\};',src,re.S)[1]
P=np.array([[float(v.strip('f ')) for v in re.findall(r'-?\d*\.?\d+f?',p)][:4] for p in re.findall(r'\{([^{}]*)\}',W)])
i0=[i for i,p in enumerate(P) if p[0]<-3][0];P=P[i0:]
import bisect
s=np.r_[0,np.cumsum(np.hypot(*np.diff(P[:,[0,1]],axis=0).T))];S=np.arange(0,s[-1],.25);Q=np.stack([np.interp(S,s,P[:,j]) for j in range(4)],1)
T=np.gradient(Q[:,:2],axis=0);T/=np.linalg.norm(T,axis=1)[:,None];N=np.stack([-T[:,1],T[:,0]],1);N*=np.sign((N*(np.array([2,-22])-Q[:,:2])).sum(1))[:,None]
top=np.stack([Q[:,0]+N[:,0]*(Q[:,3]+.03),Q[:,2],Q[:,1]+N[:,1]*(Q[:,3]+.03)],1)
proj=geo.proj
def edge(im,x,y,r=110):   # 上方綠籬、下方牆：找分界；再往上找綠籬頂
    x=int(round(x));y=int(round(y))
    if not(8<x<1072 and r+300<y<1920-r):return None
    c=im[y-r:y+r,x-6:x+7].astype(float).mean(1);l=c.mean(1);g=(c[:,1]-c[:,0])/(l+20);f=np.clip(l/120,0,1.4)-4*np.clip(g,0,.5)   # 牆亮且無彩
    w=np.ones(22)/22;a=np.convolve(f,w,'valid');k=np.arange(22,2*r-22);v=np.array([f[i:i+22].mean()-f[i-22:i].mean() for i in k]);j=v.argmax();return None if v[j]<.35 else y-r+k[j]
if __name__=='__main__':
    R=[[] for _ in S]
    for n in range(440,690,10):
        a=cv2.imread(f'ref/f1080/{n:04d}.jpg');b=cv2.imread(f'{d}/{n:04d}.png')
        if b is None:continue
        uv,z=proj(n,top)
        for i in range(len(S)):
            if z[i]<.6 or z[i]>9 or not np.isfinite(uv[i]).all():continue
            ea=edge(a,*uv[i]);eb=edge(b,*uv[i])
            if ea is None or eb is None:continue
            R[i].append((ea-eb,-(ea-eb)*z[i]/1160,z[i]))
    for i,r in enumerate(R):
        if len(r)<2:continue
        r=np.array(r);print('s%.2f (%.2f,%.2f) 頂%.2f  n%d  dy %.0f px  dh %.3f ±%.3f'%(S[i],Q[i,0],Q[i,1],Q[i,2],len(r),np.median(r[:,0]),np.median(r[:,1]),r[:,1].std()))
