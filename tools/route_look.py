# 露餡檢查：沿路線每 STEP 公尺一點，各看前、右、後、左。route_look.py 輸出前綴 [起=0] [迄=590] [間隔=8] [側移=0] [每列點數=2]
# 用 ./build/walk --shot（走路視角 1.6 公尺高），拼成「每列兩個點 × 四個方向」的表，左上角寫路線公尺數與座標
import sys,subprocess,numpy as np,cv2,os,glob
o=sys.argv[1];a=lambda i,d:type(d)(sys.argv[i]) if len(sys.argv)>i else d
s0,s1,st,off,nc=a(2,0.),a(3,590.),a(4,8.),a(5,0.),a(6,2)
P=np.loadtxt('data/route_path.txt',comments='#');S=[];lab=[]
for s in np.arange(max(s0,4),min(s1,len(P)-5),st):
    i=int(s);d=P[i+3]-P[i-3];y=np.degrees(np.arctan2(d[0],-d[1]));r=np.array([np.cos(np.radians(y)),np.sin(np.radians(y))]);p=P[i]+r*off
    for k in range(4):S.append('%.2f %.2f %.0f -2'%(p[0],p[1],(y+90*k)%360))
    lab.append('%dm (%.0f,%.0f)'%(s,p[0],p[1]))
d='out/scratch/look';os.makedirs(d,exist_ok=True)
for f in glob.glob(d+'/*.png'):os.remove(f)
r=subprocess.run(['taskset','-c','0-7','./build/walk','--size','448x252','--spp','2','--fov','74','--hold','36','--shot',d+'/%03d.png',' '.join(S)],capture_output=True,text=True)
if r.returncode:print(r.stderr[-800:]);sys.exit(1)
for l in r.stderr.split('\n'):
    if '站不住' in l:print(l)
rows=[]
for n,l in enumerate(lab):
    t=[cv2.imread(f'{d}/{n*4+k:03d}.png') for k in range(4)];t=[cv2.resize(x,(320,180),interpolation=cv2.INTER_AREA) for x in t];x=np.hstack(t);cv2.putText(x,l,(4,14),0,.45,(0,0,0),3);cv2.putText(x,l,(4,14),0,.45,(0,255,255),1);rows.append(np.vstack([x,np.zeros((4,x.shape[1],3),np.uint8)]))
while len(rows)%nc:rows.append(np.zeros_like(rows[0]))
g=[np.hstack(rows[i:i+nc]) for i in range(0,len(rows),nc)]
for k in range(0,len(g),7):cv2.imwrite(f'{o}_{k//7}.jpg',np.vstack(g[k:k+7]),[1,88]);print(f'{o}_{k//7}.jpg')
