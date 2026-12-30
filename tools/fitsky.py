# 由天空全景擬合雲的橢圓（方位 仰角 半寬 半高 傾斜 濃度），寫 data/clouds.txt。只留 110 個以內的低頻橢圓，細節由雜訊補
import numpy as np,cv2
from scipy.optimize import nnls
z=np.load('out/scratch/pano.npz');M=z['M'];c=z['c'];S=6;A0,E1=-110,75
B,G,R=[M[...,i] for i in range(3)];ok=np.isfinite(R)&(c>=1);ok=cv2.erode(ok.astype(np.uint8),np.ones((5,5)))>0
H,W=R.shape;el=E1-(np.arange(H)+.5)/S;az=A0+(np.arange(W)+.5)/S
ok[:, az>60]=False
# 藍底：各仰角最藍的 8%
blue=[]
for e in range(8,48,4):
    k=ok&(np.abs(el[:,None]-e)<2.5)
    if k.sum()<200:continue
    r=R[k];t=np.percentile(r,8);q=k&(R<=t);blue.append((e,np.median(R[q]),np.median(G[q]),np.median(B[q])));print('blue',[round(float(x)) for x in blue[-1]],'白 95%',[round(float(np.percentile(X[k],95))) for X in (R,G,B)])
print('實際採用（排除受雲與暗角影響的仰角）');b=np.array([(8,140,192,240),(12,124,184,250),(16,107,176,250),(20,91,167,250),(24,77,158,245),(28,66,151,241),(32,60,142,230),(36,54,133,221),(44,46,122,210)],float);Rb=np.interp(el,b[:,0],b[:,1])[:,None];al=np.clip((R-Rb)/(238-Rb),0,.985);al[~ok]=0
# 反解濃度：al=1-exp(-1.5 t²/(.35+t))
y=-np.log(1-al)/1.5;t=(y+np.sqrt(y*y+4*y*.35))/2;t=cv2.GaussianBlur(np.where(ok,t,0).astype(np.float32),(0,0),2)/np.maximum(1e-3,cv2.GaussianBlur(ok.astype(np.float32),(0,0),2));t=np.minimum(t,2.2)
st=3;yy,xx=np.mgrid[0:H:st,0:W:st];k=ok[::st,::st];T=t[::st,::st][k];X=az[xx[k]];Y=el[yy[k]];ca=np.cos(np.radians(Y));print('樣點',len(T))
def atom(p):
    a,e,ra,re,ro=p;x=(X-a)*np.cos(np.radians(Y));yv=Y-e;cr,sr=np.cos(np.radians(ro)),np.sin(np.radians(ro));u=(x*cr+yv*sr)/ra;v=(-x*sr+yv*cr)/re;return np.exp(-(u*u+v*v))
cand=[(a,e,ra,re,ro) for ra,re in((7,3.5),(10,1.6),(6,1.3),(4,2),(4,4),(2.4,1.2),(3.2,.8),(1.6,1.6),(1.2,.8)) for ro in((0,) if ra/re>3.5 else (0,20,-20) if ra!=re else (0,)) for a in np.arange(-50,60,max(1.,ra*.6)) for e in np.arange(6,49,max(.8,re*.7))]
D=[];P=[]
for p in cand:
    # 只留落在觀測區附近的
    if np.min((X-p[0])**2+(Y-p[1])**2)<1.:D.append(atom(p));P.append(p)
D=np.array(D,np.float32).T;print('候選',D.shape);nr=np.linalg.norm(D,axis=0)+1e-6;sel=[];res=T.copy()
for it in range(34):
    g=(D.T@res)/nr;g[sel]=0
    for j in np.argsort(-g)[:60]:
        if all((P[j][0]-P[i][0])**2+(P[j][1]-P[i][1])**2>(.8*min(P[i][2],P[j][2]))**2 for i in sel[-6:]) or len(sel)==0:sel.append(int(j))
        if len(sel)>=(it+1)*6:break
    w,_=nnls(D[:,sel],T);sel=[s for s,x in zip(sel,w) if x>.02];w=np.array([x for x in w if x>.02]);res=T-D[:,sel]@w
o=np.argsort(-w)[:180];sel=[sel[i] for i in o];w,_=nnls(D[:,sel],T);res=T-D[:,sel]@w;print('橢圓',len(sel),'殘差 rms',res.std(),'原 rms',T.std())
# 明暗：濃處的亮度（0＝灰底 196,206,224、1＝白 246,247,250）減去預設 .72-.10S，用同一組橢圓的權重 w 表示
Rk=cv2.GaussianBlur(np.where(ok,R,0).astype(np.float32),(0,0),3)/np.maximum(1e-3,cv2.GaussianBlur(ok.astype(np.float32),(0,0),3));al2=1-np.exp(-1.5*T*T/(.35+T));cc=(Rk[::st,::st][k]-(1-al2)*np.interp(Y,b[:,0],b[:,1]))/np.maximum(al2,.2);sh=np.clip((cc-196)/50,-.4,1.15);S_=D[:,sel]@w;dk=sh-(.72-.10*S_);wt=np.clip((al2-.45)*3,0,1);A=D[:,sel]*wt[:,None];ww=np.linalg.solve(A.T@A+6*np.eye(len(sel)),A.T@(dk*wt));print('明暗殘差',(dk*wt).std(),'→',(dk*wt-A@ww).std());ww=np.clip(ww,-1.5,1.5)
with open('data/clouds.txt','w') as f:
    f.write('# 雲：cloud 方位 仰角 半寬 半高 傾斜 濃度 邊緣硬度（由天空全景量得的低頻橢圓）；blue 仰角 r g b（sRGB）\n')
    f.write('blue 0 205 220 238\n');
    for q in b:f.write('blue %d %d %d %d\n'%tuple(q))
    f.write('blue 90 28 84 176\n')
    for s,x,v in zip(sel,w,ww):
        if x>.02:f.write('cloud %.1f %.1f %.1f %.1f %d %.2f 1 %.2f\n'%(*P[s],x,v))
open('data/clouds.txt','a').write('# 東側開口外的整片白雲（由 1085～1150 格看到）\ncloud 78 14 12 9 0 2.2 1\ncloud 90 20 14 12 10 2.0 1\ncloud 84 32 16 9 0 1.4 1\ncloud 100 30 14 12 0 1.2 1\n')
r=np.zeros((H//st+1,W//st+1));r[yy[k]//st,xx[k]//st]=D[:,sel]@w;r2=np.zeros_like(r);r2[yy[k]//st,xx[k]//st]=T;cv2.imwrite('out/scratch/skyfit.png',np.clip(np.vstack([r2,r])*110,0,255)[:, 120:360].astype(np.uint8))
