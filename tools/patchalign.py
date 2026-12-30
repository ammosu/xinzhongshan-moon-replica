# 局部對位：把重現圖中某些立體點附近的小塊，拿到原片同位置附近找最佳吻合，回報像素差並反推該點的真正方位。
# patchalign.py 圖資料夾 點檔(每行 x y z) 格,格… [半窗=40] [搜尋=36]  → 印各格中位差；結果存 out/scratch/pa.npy (格,點號,x,y,z,重現u,v,原片u,v,相關)
import sys,cv2,numpy as np
sys.path.insert(0,'tools');import geo
d,P,F=sys.argv[1],np.loadtxt(sys.argv[2]).reshape(-1,3),[int(v) for v in sys.argv[3].split(',')];H=int(sys.argv[4]) if len(sys.argv)>4 else 40;S=int(sys.argv[5]) if len(sys.argv)>5 else 36
def gr(p):
    g=cv2.cvtColor(cv2.imread(p),cv2.COLOR_BGR2GRAY).astype(np.float32);g=cv2.GaussianBlur(g,(0,0),1.6);x=cv2.Sobel(g,5,1,0);y=cv2.Sobel(g,5,0,1);m=np.hypot(x,y);return m/(cv2.GaussianBlur(m,(0,0),20)+4)
R=[]
for f in F:
    a=gr(f'{d}/{f:04d}.png');b=gr(f'ref/f1080/{f:04d}.jpg');uv,z=geo.proj(f,P);r=[]
    for i,((u,v),zz) in enumerate(zip(uv,z)):
        if not(zz>.5 and H+S<u<1080-H-S and H+S<v<1920-H-S):continue
        u0,v0=int(round(u)),int(round(v));t=a[v0-H:v0+H,u0-H:u0+H];w=b[v0-H-S:v0+H+S,u0-H-S:u0+H+S];c=cv2.matchTemplate(w,t,cv2.TM_CCOEFF_NORMED);_,s,_,(mx,my)=cv2.minMaxLoc(c)
        if 0<mx<2*S and 0<my<2*S:
            gx=lambda q0,q1,q2:0 if abs(q0-2*q1+q2)<1e-6 else .5*(q0-q2)/(q0-2*q1+q2);dx=mx-S+gx(c[my,mx-1],c[my,mx],c[my,mx+1]);dy=my-S+gx(c[my-1,mx],c[my,mx],c[my+1,mx]);r.append((f,i,*P[i],u,v,u+dx,v+dy,s));
    R+=r;q=np.array([x for x in r if x[-1]>.45])
    if len(q):print(f'{f:5d} {len(q):3d}點  dx {np.median(q[:,7]-q[:,5]):6.1f}  dy {np.median(q[:,8]-q[:,6]):6.1f}  散佈 {np.std(q[:,7]-q[:,5]):5.1f} {np.std(q[:,8]-q[:,6]):5.1f}  相關 {np.median(q[:,-1]):.2f}')
np.save('out/scratch/pa.npy',np.array(R))
