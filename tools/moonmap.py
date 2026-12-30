# 月球表面展開（方位×仰角）：量月海、坑洞、斑紋的位置與顏色。moonmap.py 來源(ref|目錄) 輸出 格,格…
import sys,cv2,numpy as np
sys.path.insert(0,'tools');import geo
src,out,F=sys.argv[1],sys.argv[2],[int(x) for x in sys.argv[3].split(',')];C=np.array([-1.638,4.735,-28.107]);R=2.315
A=np.radians(np.arange(120,330,.25));E=np.radians(np.arange(80,-60,-.25));a,e=np.meshgrid(A,E);N=np.stack([np.cos(e)*np.sin(a),np.sin(e),-np.cos(e)*np.cos(a)],-1).reshape(-1,3);X=C+R*N
S=np.zeros((len(X),3));W=np.zeros(len(X))
for n in F:
    im=cv2.imread(f'ref/f1080/{n:04d}.jpg' if src=='ref' else f'{src}/{n:04d}.png').astype(np.float32);uv,z=geo.proj(n,X);V=geo.C[n]-X;V/=np.linalg.norm(V,axis=1)[:,None];c=(V*N).sum(1);uv=np.nan_to_num(uv,nan=-9)
    s=cv2.remap(im,uv[:,0].astype(np.float32).reshape(a.shape),uv[:,1].astype(np.float32).reshape(a.shape),cv2.INTER_LINEAR,borderValue=0).reshape(-1,3);w=np.clip(c-.25,0,1)**2*(uv[:,0]>4)*(uv[:,0]<1076)*(uv[:,1]>4)*(uv[:,1]<1916)
    g=s.mean(1);w=w*(s[:,2]>s[:,0]*.98)   # 排除天空與綠葉
    w=w*(s[:,1]<s[:,2]*1.02);S+=s*w[:,None];W+=w
o=(S/np.maximum(W,1e-3)[:,None]*(W>.01)[:,None]).reshape(a.shape+(3,));o=np.clip(o,0,255).astype(np.uint8)
for d in range(120,330,30):cv2.putText(o,str(d),((d-120)*4,12),0,.4,(0,255,0),1);cv2.line(o,((d-120)*4,0),((d-120)*4,5),(0,255,0),1)
for d in range(60,-60,-20):cv2.putText(o,str(d),(0,(80-d)*4),0,.4,(0,255,0),1)
cv2.imwrite(out,o)
