# 把 data/route_pave.txt 的色塊邊線疊到原片影格上，檢查描線：route_pavephoto.py 輸出 格,格… 寬 每列
import sys;sys.path.insert(0,'tools')
import cv2,numpy as np,geo
def grid(n):
    v=np.array(open(n).read().split('\n',1)[1].split(),float);a,b,q,n,m=v[:5];return a,b,q,int(n),int(m),v[5:].reshape(int(m),int(n))*.01
G=[grid('data/route_ground_s.txt'),grid('data/route_ground_n.txt')]
def gy(x,z):
    a,b,q,n,m,H=G[0] if z.mean()>0 else G[1];return H[np.clip(((z-b)/q+.5).astype(int),0,m-1),np.clip(((x-a)/q+.5).astype(int),0,n-1)]
A=[]
for l in open('data/route_pave.txt'):
    a=l.split()
    if a and a[0]=='area':A.append((int(a[1]),np.array(a[3:],float).reshape(-1,2)))
def main(o,fs,w,cols):
    col={1:(0,255,255),2:(255,60,255),3:(60,255,60),0:(255,200,0)};T=[]
    for f in fs:
        n='r:'+f;c=geo.C[n];im=cv2.imread(f'ref/route/{f}.jpg');im=cv2.resize(im,(w,w*16//9),interpolation=cv2.INTER_AREA);k_=w/1080
        for i,(k,p) in enumerate(A):
            if np.abs(p-c[[0,2]]).max(1).min()>14:continue
            q=np.vstack([p,p[:1]]);P=[]
            for a,b in zip(q[:-1],q[1:]):m=max(1,int(np.hypot(*(b-a))/.15));P.append(a+(b-a)*np.linspace(0,1,m,endpoint=False)[:,None])
            P=np.vstack(P);uv,D=geo.proj(n,np.c_[P[:,0],gy(P[:,0],P[:,1]),P[:,1]]);uv=uv*k_
            ok=(D>.4)&(uv[:,0]>-50)&(uv[:,0]<w+50)&(uv[:,1]>0)&(uv[:,1]<im.shape[0]+50)
            for j in range(len(P)-1):
                if ok[j] and ok[j+1]:cv2.line(im,tuple(int(t) for t in uv[j]),tuple(int(t) for t in uv[j+1]),col[k],1,cv2.LINE_AA)
            if ok.any():
                t=np.nonzero(ok)[0];m=uv[t].mean(0)
                if 0<m[0]<w and 0<m[1]<im.shape[0]:cv2.putText(im,str(i),(int(m[0]),int(m[1])),0,.4,col[k],1,cv2.LINE_AA)
        cv2.putText(im,f,(4,16),0,.5,(0,0,255),1);T.append(im)
    while len(T)%cols:T.append(np.zeros_like(T[0]))
    cv2.imwrite(o,np.vstack([np.hstack(T[k:k+cols]) for k in range(0,len(T),cols)]))
if __name__=='__main__':main(sys.argv[1],sys.argv[2].split(','),int(sys.argv[3]),int(sys.argv[4]))
