# 立面正射圖（量測用）：facade.py 輸出 ax az bx bz y0 y1 每公尺像素 影格清單(逗號) [偏移(公尺，向觀者)]；s 由 A 起算
import sys,cv2,numpy as np;sys.path.insert(0,'tools');import geo
a=sys.argv;ax,az,bx,bz,y0,y1,s=map(float,a[2:9]);fr=[int(v) if v.isdigit() else v for v in a[9].split(',')];A=np.array([ax,az]);B=np.array([bx,bz]);L=np.hypot(*(B-A));e=(B-A)/L;off=float(a[10]) if len(a)>10 else 0.
W,H=int(L*s),int((y1-y0)*s);S,Y=np.meshgrid((np.arange(W)+.5)/s,y1-(np.arange(H)+.5)/s);nn=np.array([-e[1],e[0]]) # 觀者側（A 左 B 右時朝外）
P=np.stack([A[0]+S*e[0]+nn[0]*off,Y,A[1]+S*e[1]+nn[1]*off],-1).reshape(-1,3);best=np.zeros((H,W),np.float32);col=np.zeros((H,W,3),np.uint8)
for n in fr:
    C=geo.C[n];uv,z=geo.proj(n,P);ok=(z>.5)&(uv[:,0]>2)&(uv[:,0]<1077)&(uv[:,1]>2)&(uv[:,1]<1917);d=np.linalg.norm(P-C,axis=1);cs=abs((np.array([C[0],C[2]])-A)@nn)/d;w=np.where(ok,cs/d,0).astype(np.float32).reshape(H,W);k=w>best
    if not k.any():continue
    u=np.where(ok,uv[:,0],0).astype(np.float32).reshape(H,W);v=np.where(ok,uv[:,1],0).astype(np.float32).reshape(H,W);t=cv2.remap(cv2.imread(geo.img(n)),u,v,cv2.INTER_LINEAR);best[k]=w[k];col[k]=t[k]
st=1 if s>=25 else 5
for x in range(0,int(L)+1,st):cv2.line(col,(int(x*s),0),(int(x*s),H),(0,150,150) if x%5==0 else (0,90,90),1);cv2.putText(col,str(x),(int(x*s)+2,12),0,.42,(0,0,255),1)
for y in range(int(np.ceil(y0)),int(y1)+1,st):cv2.line(col,(0,int((y1-y)*s)),(W,int((y1-y)*s)),(0,150,150) if y%5==0 else (0,90,90),1);cv2.putText(col,str(y),(2,int((y1-y)*s)-2),0,.42,(0,0,255),1)
cv2.imwrite(a[1],col)
