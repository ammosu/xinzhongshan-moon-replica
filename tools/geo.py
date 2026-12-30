# 量測共用：讀世界座標鏡頭、像素↔射線、投影
import numpy as np,cv2,functools
w=np.load('out/sfm/world.npz');prm=w['prm'];K=np.array([[prm[0],0,prm[2]],[0,prm[1],prm[3]],[0,0,1.]]);D=np.array(prm[4:8]);R={i:r for i,r in enumerate(w['R'])};C={i:c for i,c in enumerate(w['C'])}
for k,r,c in zip(w['ctx'],w['ctxR'],w['ctxC']):R[str(k)]=r;C[str(k)]=c
def img(k):return f'ref/f1080/{k:04d}.jpg' if isinstance(k,(int,np.integer)) else f'ref/context/{k}.jpg'
def ray(n,uv):
    uv=np.asarray(uv,np.float64).reshape(-1,1,2);q=cv2.undistortPoints(uv,K,D)[:,0];r=np.c_[q,np.ones(len(q))]@R[n];return r/np.linalg.norm(r,axis=1,keepdims=True)
def proj(n,X):
    X=np.asarray(X,np.float64).reshape(-1,3);Y=(X-C[n])@R[n].T;uv=cv2.projectPoints(Y,np.zeros(3),np.zeros(3),K,D)[0][:,0];uv[Y[:,2]<.02]=np.nan;return uv,Y[:,2]
def tri(obs): # [(格,u,v),…] 多格三角測量，回傳點與各格殘差(px)
    A=np.zeros((3,3));b=np.zeros(3)
    for n,u,v in obs:
        d=ray(n,[u,v])[0];P=np.eye(3)-np.outer(d,d);A+=P;b+=P@C[n]
    X=np.linalg.solve(A,b)
    for _ in range(4): # 依距離加權（角度誤差）
        A[:]=0;b[:]=0
        for n,u,v in obs:
            d=ray(n,[u,v])[0];P=(np.eye(3)-np.outer(d,d))/np.linalg.norm(X-C[n])**2;A+=P;b+=P@C[n]
        X=np.linalg.solve(A,b)
    return X,[round(float(np.hypot(*(proj(n,X)[0][0]-[u,v]))),1) for n,u,v in obs]
def onplane(n,uv,p,nn):
    d=ray(n,uv);return C[n]+d*(((np.asarray(p)-C[n])@nn)/(d@nn))[:,None]
import os
if os.path.exists('out/sfm/ctx.npz'):   # 片段開始前的情境影格 a_0316 起（tools/sfm_ctx.py、ctx_align.py）
    _c=np.load('out/sfm/ctx.npz');XC,XCrgb=_c['X'],_c['rgb']
    for k,r,c in zip(_c['name'],_c['R'],_c['C']):R[str(k)]=r;C[str(k)]=c
