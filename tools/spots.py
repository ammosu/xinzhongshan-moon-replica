# 樹蔭裡的小光點：多格正射到地面取中位數，減去大範圍中位數後找亮斑，寫成樹冠空隙（只輸出位置與半徑）
# spots.py 輸出圖 [append]   ；append 時把「- x z 半徑」接到 data/canopy.txt 的 # 小光點 段
import os;os.environ.setdefault("OPENBLAS_NUM_THREADS","4")
import sys,warnings;warnings.simplefilter('ignore');sys.path.insert(0,'tools');import geo,ground,cv2,numpy as np
s=50;x0,x1,z0,z1=-6.5,3.4,-20.5,-10.2;W,H=int((x1-x0)*s),int((z1-z0)*s)
X,Z=np.meshgrid(x0+(np.arange(W)+.5)/s,z0+(np.arange(H)+.5)/s);P=np.stack([X,ground.ev(ground.cA,X,Z),Z],-1).reshape(-1,3)
def ortho(load,frames):
    acc=[]
    for n in frames:
        uv,d=geo.proj(n,P);u,v,d=uv[:,0].reshape(H,W),uv[:,1].reshape(H,W),d.reshape(H,W);im=load(n)
        im=cv2.remap(im,u.astype(np.float32),v.astype(np.float32),cv2.INTER_LINEAR).astype(np.float32).mean(2);im=np.log(np.maximum(im,2))
        im[(d<.3)|(u<2)|(u>1077)|(v<2)|(v>1917)|(d>8.5)]=np.nan;acc.append(im)
    A=np.array(acc);r=np.nanmedian(A,0)
    for k in range(len(A)):A[k]-=np.nanmedian(A[k]-r)
    c=np.isfinite(A).sum(0);m=np.nanmedian(A,0);m[c<2]=np.nan;return m
def orig(n):return cv2.imread(geo.img(n))
F=range(156,420,12);m=ortho(orig,F);ok=np.isfinite(m);m0=np.where(ok,m,np.nanmedian(m)).astype(np.float32);g=cv2.GaussianBlur(m0,(0,0),1.8)
u8=np.clip((g-2.5)/3*255,0,255).astype(np.uint8);bg=cv2.medianBlur(u8,51).astype(np.float32)/255*3+2.5;e=g-bg;e[cv2.erode(ok.astype(np.uint8),np.ones((9,9)))==0]=0
v=np.clip((np.exp(g)-25)/130*255,0,255).astype(np.uint8);v=cv2.cvtColor(v,cv2.COLOR_GRAY2BGR);out=[]
mk=(e>.16).astype(np.uint8);k,lab,st,cen=cv2.connectedComponentsWithStats(mk)
for i in range(1,k):
    a=st[i,4]/s/s
    if a<.007 or a>.35:continue
    t=(lab==i).astype(np.uint8)
    while 1:   # 長形亮斑用數個圓填
        d=cv2.distanceTransform(cv2.copyMakeBorder(t,1,1,1,1,cv2.BORDER_CONSTANT),cv2.DIST_L2,5)[1:-1,1:-1];j=int(d.argmax());y,x=divmod(j,W);r=d[y,x]/s
        if r<.018:break
        out.append((x0+x/s,z0+y/s,max(r-.02,.02)));cv2.circle(t,(x,y),int(r*s*1.5)+1,0,-1);cv2.circle(v,(x,y),int(r*s)+1,(0,0,255),1)
print(len(out),'spots');cv2.imwrite(sys.argv[1],v)
if 'append' in sys.argv:
    L=[l for l in open('data/canopy.txt')];c=[i for i,l in enumerate(L) if l.startswith('# 小光點')]
    if c:L=L[:c[0]]
    open('data/canopy.txt','w').write(''.join(L)+'# 小光點\n'+''.join('- %.2f %.2f %.3f\n'%q for q in out))
