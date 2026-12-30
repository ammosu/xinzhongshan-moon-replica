# 可走範圍俯視圖：先跑 ./build/walk --map out/scratch/map.png，再切成帶公尺格線的圖（綠＝可走、灰＝範圍外、紅＝障礙）
import cv2,numpy as np,sys
im=cv2.imread('out/scratch/map.png');im=cv2.resize(im,None,fx=.5,fy=.5,interpolation=cv2.INTER_AREA)
def tile(z0,z1,x0,x1):
    a=im[int((z0+326)*10):int((z1+326)*10),int((x0+64)*10):int((x1+64)*10)].copy()
    for x in range(int(np.ceil(x0/5)*5),x1,5):cv2.line(a,((x-x0)*10,0),((x-x0)*10,a.shape[0]),(0,200,255) if x%10==0 else (0,110,140),1);cv2.putText(a,str(x),((x-x0)*10+2,10),0,.38,(0,255,255),1)
    for z in range(int(np.ceil(z0/5)*5),z1,5):cv2.line(a,(0,(z-z0)*10),(a.shape[1],(z-z0)*10),(255,200,0) if z%10==0 else (140,110,0),1);cv2.putText(a,str(z),(1,(z-z0)*10-2),0,.38,(255,255,0),1)
    return a
S=[tile(130,206,0,42),tile(74,150,-4,40),tile(18,94,-10,34)];N=[tile(-128,-52,-26,16),tile(-204,-128,-40,2),tile(-264,-188,-48,-6),tile(-326,-250,-62,-20)]
sep=lambda L:np.hstack([np.hstack([t,np.zeros((t.shape[0],8,3),np.uint8)]) for t in L])
cv2.imwrite('out/scratch/mapS.png',sep(S));cv2.imwrite('out/scratch/mapN.png',sep(N))
