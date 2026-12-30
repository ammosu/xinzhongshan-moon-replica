# 由深度圖取三維點：pick.py 影格 u v [u v …]；附地面落點（A/B 層）。深度圖每 10 格一張
import sys,numpy as np;sys.path.insert(0,'tools');import geo,ground
def pick(n,u,v,r=4):
    z=np.load(f'out/depth/{n:04d}.npz');z=z[z.files[0]].astype(float);a,b=int(v/2),int(u/2);w=z[max(0,a-r):a+r+1,max(0,b-r):b+r+1];w=w[(w>.1)&np.isfinite(w)]
    d=geo.ray(n,[u,v])[0]
    if len(w)<3:return None
    m=np.median(w);f=geo.R[n]@d;return geo.C[n]+d*(m/f[2]),len(w),np.percentile(w,90)-np.percentile(w,10)
if __name__=='__main__':
    n=int(sys.argv[1]);p=np.array(sys.argv[2:],float).reshape(-1,2)
    for u,v in p:
        q=pick(n,u,v);g=ground.lift(n,[u,v],'A')[0];gb=ground.lift(n,[u,v],'B')[0]
        print(f'{u:.0f},{v:.0f}',' 深度 '+(' '.join(f'{x:.2f}' for x in q[0])+f' (n{q[1]} 散{q[2]:.2f})' if q else '無'),' 地A',f'{g[0]:.2f} {g[2]:.2f}',' 地B',f'{gb[0]:.2f} {gb[2]:.2f}')
