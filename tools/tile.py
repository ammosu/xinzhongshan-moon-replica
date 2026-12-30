# 多格並排：tile.py 輸出 寬 檔案…
import cv2,sys,numpy as np
w=int(sys.argv[2]);a=[]
for p in sys.argv[3:]:
    im=cv2.imread(p);im=cv2.resize(im,(w,int(im.shape[0]*w/im.shape[1])),interpolation=cv2.INTER_AREA);cv2.putText(im,p.split('/')[-1][:-4],(8,24),0,.7,(0,0,255),2);a.append(im)
cv2.imwrite(sys.argv[1],np.hstack(a),[cv2.IMWRITE_JPEG_QUALITY,92])
