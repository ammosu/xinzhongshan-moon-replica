# 把 data/paving.txt 疊回原片檢查：over.py 輸出 影格…；可加 crop=x0,y0,x1,y1 放大
import sys,cv2,numpy as np;sys.path.insert(0,'tools');import geo,ground
L=[]
for l in open('data/paving.txt'):
    t=l.split()
    if not t or t[0][0]=='#':continue
    k=t[0];v=t[2:] if k in('dark','tone','drain') else t[1:];p=np.array(v,float).reshape(-1,2);L.append((k,np.vstack([p,p[:1]]) if k in('dark','tone') else p))
crop=None;fr=[]
for a in sys.argv[2:]:
    if a.startswith('crop='):crop=list(map(int,a[5:].split(',')))
    else:fr.append(int(a) if a.isdigit() else a)
R=[]
for n in fr:
    im=cv2.imread(geo.img(n))
    for k,p in L:
        q=[]
        for a,b in zip(p[:-1],p[1:]):
            m=max(2,int(np.hypot(*(b-a))/.05));q+=[a+(b-a)*i/m for i in range(m)]
        q=np.array(q+[p[-1]]);X=np.c_[q[:,0],ground.ev(ground.cA,q[:,0],q[:,1]),q[:,1]];uv,z=geo.proj(n,X);d=np.linalg.norm(X-geo.C[n],axis=1)
        for i in range(len(q)-1):
            if z[i]>.3 and z[i+1]>.3 and d[i]<16 and abs(uv[i]).max()<4000 and abs(uv[i+1]).max()<4000:cv2.line(im,tuple(int(v*16) for v in uv[i]),tuple(int(v*16) for v in uv[i+1]),{'dark':(0,0,255),'tone':(255,0,255),'joint':(0,255,255),'drain':(0,255,0)}[k],1,cv2.LINE_AA,4)
    if crop:x0,y0,x1,y1=crop;im=cv2.resize(im[y0:y1,x0:x1],None,fx=2,fy=2,interpolation=cv2.INTER_CUBIC)
    else:im=im[900:]
    R.append(im)
cv2.imwrite(sys.argv[1],np.hstack(R) if len(R)<4 else np.vstack([np.hstack(R[:len(R)//2]),np.hstack(R[len(R)//2:])]))
