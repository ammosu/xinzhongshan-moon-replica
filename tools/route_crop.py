# 帶畫素座標的原片拼圖，用來挑交會點：route_crop.py 輸出 格,格,… [每列=4] [x0 y0 x1 y1] [寬=640]
import cv2,sys,numpy as np
sys.path.insert(0,'tools');import geo
o=sys.argv[1];L=sys.argv[2].split(',');nc=int(sys.argv[3]) if len(sys.argv)>3 else 4;b=list(map(int,sys.argv[4:8])) if len(sys.argv)>7 else [0,0,1080,1920];W=int(sys.argv[8]) if len(sys.argv)>8 else 640
T=[]
for n in L:
    im=cv2.imread(geo.img('r:'+n))[b[1]:b[3],b[0]:b[2]];s=W/im.shape[1];im=cv2.resize(im,None,fx=s,fy=s,interpolation=cv2.INTER_AREA)
    for x in range((b[0]+99)//100*100,b[2],100):
        X=int((x-b[0])*s);cv2.line(im,(X,0),(X,im.shape[0]),(0,255,255),1) if x%200==0 else 0;cv2.putText(im,str(x),(X+1,10),0,.36,(0,255,255),1)
    for y in range((b[1]+99)//100*100,b[3],100):
        Y=int((y-b[1])*s);cv2.line(im,(0,Y),(im.shape[1],Y),(0,255,0),1) if y%200==0 else 0;cv2.putText(im,str(y),(1,Y-2),0,.36,(0,255,0),1)
    C=geo.C['r:'+n];cv2.putText(im,n+' %.1f,%.1f,%.1f'%tuple(C),(40,28),0,.55,(0,0,255),2);T.append(im)
while len(T)%nc:T.append(np.zeros_like(T[0]))
cv2.imwrite(o,np.vstack([np.hstack(T[i:i+nc]) for i in range(0,len(T),nc)]),[1,90])
