# 點雲正投影小圖：plot.py 輸出 模式 中心與範圍。plan x0 x1 z0 z1 y0 y1 每公尺像素；sec ax az 方向度 厚 d0 d1 y0 y1 每公尺像素（過 (ax,az)、水平方向 dir 的垂直剖面）
import sys,numpy as np,cv2
D=np.load('out/scratch/cloud.npz.f.npz');X=D['X'];c=D['c'];a=sys.argv
def draw(u,v,col,W,H,s,u0,v0,lab):
    im=np.zeros((H,W,3),np.uint8);i=((u-u0)*s).astype(int);j=((v-v0)*s).astype(int);k=(i>=0)&(j>=0)&(i<W-1)&(j<H-1);i,j,col=i[k],j[k],col[k];im[j,i]=col;im[j,i+1]=col;im[j+1,i]=col
    return im
def grid(im,s,u0,v0,W,H,flip,st=1.):
    for x in np.arange(np.ceil(u0/st)*st,u0+W/s,st):i=int((x-u0)*s);cv2.line(im,(i,0),(i,H),(90,90,0),1);cv2.putText(im,f'{x:g}',(i+2,12),0,.42,(0,255,255),1)
    for y in np.arange(np.ceil(v0/st)*st,v0+H/s,st):j=int((y-v0)*s);cv2.line(im,(0,j),(W,j),(90,90,0),1);cv2.putText(im,f'{-y if flip else y:g}',(2,j-2),0,.42,(0,255,255),1)
if a[2]=='plan':
    x0,x1,z0,z1,y0,y1,s=map(float,a[3:10]);k=(X[:,1]>y0)&(X[:,1]<y1)&(X[:,0]>x0)&(X[:,0]<x1)&(X[:,2]>z0)&(X[:,2]<z1);W,H=int((x1-x0)*s),int((z1-z0)*s);o=np.argsort(X[k,1]);im=draw(X[k,0][o],X[k,2][o],c[k][o],W,H,s,x0,z0,'');grid(im,s,x0,z0,W,H,False)
    if len(a)>10: # 依高度著色
        v=((X[k,1][o]-y0)/(y1-y0)*255).clip(0,255).astype(np.uint8);im=draw(X[k,0][o],X[k,2][o],cv2.applyColorMap(v[:,None],cv2.COLORMAP_TURBO)[:,0],W,H,s,x0,z0,'');grid(im,s,x0,z0,W,H,False)
    cv2.imwrite(a[1],im)
else:
    P=[]
    ax,az,dr,th,d0,d1,y0,y1,s=map(float,a[3:12]);r=np.radians(dr);e=np.array([np.sin(r),-np.cos(r)]);nn=np.array([-e[1],e[0]]);p=X[:,[0,2]]-[ax,az];u=p@e;t=p@nn;k=(abs(t)<th)&(u>d0)&(u<d1)&(X[:,1]>y0)&(X[:,1]<y1);W,H=int((d1-d0)*s),int((y1-y0)*s);im=draw(u[k],-X[k,1],c[k].clip(60),W,H,s,d0,-y1,'');grid(im,s,d0,-y1,W,H,True,float(a[12]) if len(a)>12 else .5);cv2.imwrite(a[1],im)
