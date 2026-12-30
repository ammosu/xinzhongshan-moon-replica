# 建世界座標（x 東、y 上、z 南，公尺；原點＝第 0 格鏡頭正下方地面），平滑鏡頭位置後重解旋轉，寫 data/camera.txt
import sys,numpy as np,cv2;sys.path.insert(0,'tools')
from scipy.signal import savgol_filter
from scipy.spatial.transform import Rotation as Ro
SC=5.43;NORTH=4.9;CAMH=1.50   # 比例、真北修正（度）、第 0 格鏡頭離地
d=np.load('out/sfm/poses.npz');x=d['x'];prm=d['prm'];up=np.load('out/scratch/up.npy');a=np.cross(up,[1,0,0]);a/=np.linalg.norm(a);b=np.cross(up,a)
t=np.radians(NORTH);E=a*np.cos(t)-b*np.sin(t);Nn=b*np.cos(t)+a*np.sin(t)      # 方位 = 原基底方位 + NORTH
# 確認：基底方位 az 的向量 -> 世界方位 az+NORTH
E=a*np.cos(t)-b*np.sin(t);Nn=a*np.sin(t)+b*np.cos(t)
B=np.stack([E,up,-Nn])   # 世界 = SC*B@(X-O)
if np.linalg.det(B)<0:raise SystemExit('座標系左手')
R=np.array([cv2.Rodrigues(q[:3])[0] for q in x]);C=np.array([-r.T@q[3:] for r,q in zip(R,x)]);O=C[0]-up*CAMH/SC
W=lambda X:(np.asarray(X)-O)@B.T*SC
Cw=W(C);Rw=R@B.T        # 世界到鏡頭
jit=np.linalg.norm(Cw[2:]-2*Cw[1:-1]+Cw[:-2],axis=1);Cs=savgol_filter(Cw,15,3,axis=0);print('位置二階差中位(mm) %.2f → %.2f，平滑位移中位(mm) %.2f 最大 %.2f'%(np.median(jit)*1e3,np.median(np.linalg.norm(Cs[2:]-2*Cs[1:-1]+Cs[:-2],axis=1))*1e3,np.median(np.linalg.norm(Cs-Cw,axis=1))*1e3,np.linalg.norm(Cs-Cw,axis=1).max()*1e3))
# 位置變動後旋轉補償：以約 8 公尺外的景物為準
Z=8.;Rs=[]
for i in range(len(Cw)):
    c=Rw[i]@(Cs[i]-Cw[i]);w=np.array([c[1]/Z,-c[0]/Z,0]);Rs.append(cv2.Rodrigues(w)[0]@Rw[i])
Rs=np.array(Rs)
with open('data/camera.txt','w') as f:
    f.write('# focal %.4f  每列：影格 位置xyz(m) 四元數wxyz(鏡頭到世界；鏡頭 x 右 y 上 z 後) 主點偏移(px)；由 COLMAP＋逐格 PnP 量得\n'%prm[0])
    for i in range(len(Cs)):
        c2w=Rs[i].T@np.diag([1,-1,-1.]);q=Ro.from_matrix(c2w).as_quat();f.write('%d %.5f %.5f %.5f %.7f %.7f %.7f %.7f 0 0\n'%(i,*Cs[i],q[3],q[0],q[1],q[2]))
ctx=d['ctx'];np.savez('out/sfm/world.npz',B=B,O=O,SC=SC,prm=prm,R=Rs,C=Cs,ctx=ctx,ctxR=d['ctxR']@B.T,ctxC=W(d['ctxC']))
print('內參',prm);print('鏡頭路徑',Cs[::100].round(2).tolist())
