# 看正射圖的一塊：oview.py 輸出 x0 x1 z0 z1 每公尺像素；附座標格線
import sys,cv2,numpy as np
o=cv2.imread('out/scratch/ortho.png');X0,Z0,g=-22.,-60.,.02;x0,x1,z0,z1,s=map(float,sys.argv[2:7]);a=o[int((z0-Z0)/g):int((z1-Z0)/g),int((x0-X0)/g):int((x1-X0)/g)];im=cv2.resize(a,(int((x1-x0)*s),int((z1-z0)*s)),interpolation=cv2.INTER_AREA if s<50 else cv2.INTER_CUBIC)
for x in range(int(np.ceil(x0)),int(x1)+1):cv2.line(im,(int((x-x0)*s),0),(int((x-x0)*s),im.shape[0]),(0,255,255) if x%5==0 else (0,110,110),1);cv2.putText(im,str(x),(int((x-x0)*s)+2,12),0,.42,(0,0,255),1)
for z in range(int(np.ceil(z0)),int(z1)+1):cv2.line(im,(0,int((z-z0)*s)),(im.shape[1],int((z-z0)*s)),(0,255,255) if z%5==0 else (0,110,110),1);cv2.putText(im,str(z),(2,int((z-z0)*s)-2),0,.42,(0,0,255),1)
cv2.imwrite(sys.argv[1],im)
