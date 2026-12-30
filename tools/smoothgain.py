# 逐格增益沿時間平滑（高斯、對數域），重取樣成每 12 格一列，避免逐格擬合雜訊造成閃動。smoothgain.py [sigma格] [間隔]
import sys,numpy as np
sg=float(sys.argv[1]) if len(sys.argv)>1 else 7;st=int(sys.argv[2]) if len(sys.argv)>2 else 12
G=open('data/gain.txt').readlines();head=[l for l in G if l[0]=='#'];D=np.array([[float(x) for x in l.split()] for l in G if l[0]!='#']);t=np.arange(1200.);o=[]
F=sorted(set(range(0,1199,st))|{1199});V=np.array([np.interp(t,D[:,0],D[:,j]) for j in range(1,D.shape[1])]).T;V[:,:3]=np.log(V[:,:3])
for n in F:
    w=np.exp(-.5*((t-n)/sg)**2);v=(V*w[:,None]).sum(0)/w.sum();v[:3]=np.exp(v[:3]);o.append(f'{n} '+' '.join('%.3g'%x for x in v)+'\n')
open('data/gain.txt','w').write(''.join(head)+''.join(o));print(len(o),'列')
