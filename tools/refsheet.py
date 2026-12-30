# 原片總覽表：refsheet.py 輸出 a|b 起 迄 間隔 [每列格數=8] [每格寬=270]
import sys,cv2,numpy as np
from concurrent.futures import ThreadPoolExecutor as T
cv2.setNumThreads(1);o,s=sys.argv[1:3];i0,i1,st=map(int,sys.argv[3:6]);nc=int(sys.argv[6]) if len(sys.argv)>6 else 8;w=int(sys.argv[7]) if len(sys.argv)>7 else 270;h=w*16//9
def f(i):
    q=cv2.imread(f'ref/route/{s}_{i:04d}.jpg');q=np.zeros((h,w,3),np.uint8) if q is None else cv2.resize(q,(w,h),interpolation=cv2.INTER_AREA);cv2.putText(q,f'{s}{i}',(5,20),0,.6,(0,0,0),4);cv2.putText(q,f'{s}{i}',(5,20),0,.6,(0,255,255),1);return q
with T(4) as e:R=list(e.map(f,range(i0,i1+1,st)))
while len(R)%nc:R.append(np.zeros((h,w,3),np.uint8))
cv2.imwrite(o,np.vstack([np.hstack(R[k:k+nc]) for k in range(0,len(R),nc)]),[1,88])
