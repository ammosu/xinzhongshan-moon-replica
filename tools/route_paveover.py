# 鋪面描線檢查：把 data/route_pave.txt 的色塊與縫疊在正射圖上。route_paveover.py 段名 [x0 x1 z0 z1] [輸出] [每公尺像素]
import sys;sys.path.insert(0,'tools')
import cv2,numpy as np,re
t=open('tools/route_ortho.py').read();SEG=eval(re.search(r'SEG=(\{.*?\})\n',t,re.S).group(1));S=40
def draw(n,box=None,k=30,line=True):
    im=cv2.imread(f'out/scratch/orthoraw_{n}.png');x0,x1,z0,z1=SEG[n];b=box or SEG[n]
    im=im[max(0,int((b[2]-z0)*S)):int((b[3]-z0)*S),max(0,int((b[0]-x0)*S)):int((b[1]-x0)*S)];im=cv2.resize(im,None,fx=k/S,fy=k/S,interpolation=cv2.INTER_AREA)
    P=lambda v:np.array([[(x-b[0])*k,(z-b[2])*k] for x,z in zip(v[::2],v[1::2])],np.int32)
    if line:
        C=[(255,255,0),(0,200,255),(0,0,255),(255,0,255)]
        for l in open('data/route_pave.txt'):
            a=l.split()
            if not a or a[0]=='#':continue
            if a[0]=='area':cv2.polylines(im,[P([float(q) for q in a[3:]])],True,C[int(a[1])],1,cv2.LINE_AA)
    for x in range(int(np.ceil(b[0])),int(b[1])+1):
        u=int((x-b[0])*k);cv2.line(im,(u,0),(u,8 if x%2 else 14),(0,255,0),1)
        if x%2==0:cv2.putText(im,str(x),(u-10,26),0,.4,(0,255,0),1)
        cv2.line(im,(u,im.shape[0]-1),(u,im.shape[0]-8),(0,255,0),1)
    for z in range(int(np.ceil(b[2])),int(b[3])+1):
        v=int((z-b[2])*k);cv2.line(im,(0,v),(8 if z%2 else 14,v),(0,255,0),1)
        if z%2==0:cv2.putText(im,str(z),(16,v+4),0,.4,(0,255,0),1)
        if z%2==0:
            for x in range(int(np.ceil(b[0])),int(b[1])+1,2):cv2.circle(im,(int((x-b[0])*k),v),1,(0,255,0),-1)
    return im
if __name__=='__main__':
    n=sys.argv[1];box=[float(v) for v in sys.argv[2:6]] if len(sys.argv)>5 else None;o=sys.argv[6] if len(sys.argv)>6 else f'out/scratch/pv_{n}.png'
    im=draw(n,box,int(sys.argv[7]) if len(sys.argv)>7 else 30);cv2.imwrite(o,im);print(o,im.shape,SEG[n])
