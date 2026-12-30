# 月球顏色比對：同一批方位/仰角在原片與重製的中位色。moonfit.py 重製目錄
import subprocess,sys,cv2,numpy as np
d=sys.argv[1];P=[]
for F,A in [('580,600,620',[(a,e) for a in range(195,300,15) for e in (20,5,-10,-25)]),('170,200,210',[(a,e) for a in range(135,215,15) for e in (40,25,10,-5,-20,-35)])]:
    p=[subprocess.Popen(['.venv/bin/python','tools/moonmap.py',s,o,F]) for s,o in (('ref','out/scratch/mfa.png'),(d,'out/scratch/mfb.png'))];[q.wait() for q in p]
    a,b=cv2.imread('out/scratch/mfa.png').astype(float),cv2.imread('out/scratch/mfb.png').astype(float)
    R=[]
    for az,el in A:
        x,y=int((az-120)*4),int((80-el)*4);u,v=(i[y-20:y+20,x-20:x+20].reshape(-1,3)[:,::-1] for i in (a,b));u=u[u.sum(1)>60];v=v[v.sum(1)>60]
        if len(u)>600 and len(v)>600:R.append((az,el,np.median(u,0),np.median(v,0),u.mean(1).std(),v.mean(1).std()))
    print('==',F);[print(az,el,u.astype(int),v.astype(int),'比',(np.log((u+3)/(v+3))*2.2).round(2),'起伏 %.0f/%.0f'%(s,t)) for az,el,u,v,s,t in R];print('平均比',np.mean([np.log((u+3)/(v+3))*2.2 for _,_,u,v,_,_ in R],0).round(2))
