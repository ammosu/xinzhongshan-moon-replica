# 正射圖加強對比（去除大範圍明暗），看鋪面色塊用。route_enh.py 段名 [x0 x1 z0 z1 每公尺像素 輸出 不疊線]
import sys;sys.path.insert(0,'tools')
import cv2,numpy as np,re
t=open('tools/route_ortho.py').read();SEG=eval(re.search(r'SEG=(\{.*?\})\n',t,re.S).group(1));S=40
C=[(255,255,0),(0,200,255),(60,60,255),(255,0,255)]
def enh(n,b=None,k=30,o=None,line=True):
    b=b or SEG[n];o=o or f'out/scratch/en_{n}.png'
    im=cv2.imread(f'out/scratch/orthoraw_{n}.png');x0,x1,z0,z1=SEG[n]
    L=cv2.cvtColor(im,cv2.COLOR_BGR2GRAY).astype(np.float32);m=(L>8).astype(np.float32);L=cv2.bilateralFilter(cv2.medianBlur(L.astype(np.uint8),9),9,18,9).astype(np.float32)
    lo=np.log(L+4)*m;s=2.2*S;B=cv2.GaussianBlur(lo,(0,0),s)/np.maximum(cv2.GaussianBlur(m,(0,0),s),1e-3)
    v=np.clip(128+(lo-B*.75-np.median((lo-B*.75)[m>0]))*330,0,255)*m
    v=v[max(0,int((b[2]-z0)*S)):int((b[3]-z0)*S),max(0,int((b[0]-x0)*S)):int((b[1]-x0)*S)];v=cv2.resize(v,None,fx=k/S,fy=k/S,interpolation=cv2.INTER_AREA).astype(np.uint8);v=cv2.cvtColor(v,cv2.COLOR_GRAY2BGR)
    if line:
        for l in open('data/route_pave.txt'):
            a=l.split()
            if a and a[0]=='area':q=[float(t) for t in a[3:]];cv2.polylines(v,[np.array([[(x-b[0])*k,(z-b[2])*k] for x,z in zip(q[::2],q[1::2])],np.int32)],True,C[int(a[1])],1,cv2.LINE_AA)
    for x in range(int(np.ceil(b[0])),int(b[1])+1):
        for z in range(int(np.ceil(b[2])),int(b[3])+1):
            p=(int((x-b[0])*k),int((z-b[2])*k));cv2.circle(v,p,2 if x%2==0 and z%2==0 else 1,(0,0,255) if x%2==0 and z%2==0 else (0,160,255),-1)
            if x%2==0 and z%2==0:cv2.putText(v,f'{x},{z}',(p[0]+3,p[1]-3),0,.36,(0,255,255),1,cv2.LINE_AA)
    cv2.imwrite(o,v);print(o,v.shape)

if __name__=='__main__':
    a=sys.argv;enh(a[1],tuple(float(v) for v in a[2:6]) if len(a)>5 else None,int(a[6]) if len(a)>6 else 30,a[7] if len(a)>7 else None,len(a)<9)
