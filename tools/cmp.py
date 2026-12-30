# 並排比對：cmp.py 輸出 重製目錄 格,格,… [高=1100] [crop=x0,y0,x1,y1] [diff]；每格左原片、右重製
import sys,cv2,numpy as np
out,d,fr=sys.argv[1:4];H=1100;crop=None;R=[]
for a in sys.argv[4:]:
    if a.startswith('crop='):crop=list(map(int,a[5:].split(',')))
    elif a.isdigit():H=int(a)
for n in fr.split(','):
    n=int(n);a=cv2.imread(f'ref/f1080/{n:04d}.jpg');b=cv2.imread(f'{d}/{n:04d}.png');
    if b is None:continue
    if b.shape!=a.shape:b=cv2.resize(b,(1080,1920),interpolation=cv2.INTER_CUBIC)
    if crop:x0,y0,x1,y1=crop;a=a[y0:y1,x0:x1];b=b[y0:y1,x0:x1]
    s=H/a.shape[0];f=lambda i:cv2.resize(i,None,fx=s,fy=s,interpolation=cv2.INTER_AREA if s<1 else cv2.INTER_CUBIC)
    p=np.hstack([f(a),np.full((round(a.shape[0]*s),3,3),255,np.uint8),f(b)]);cv2.putText(p,str(n),(6,24),0,.7,(0,0,255),2);R+=[p,np.zeros((p.shape[0],8,3),np.uint8)]
cv2.imwrite(out,np.hstack(R[:-1]),[1,92])
