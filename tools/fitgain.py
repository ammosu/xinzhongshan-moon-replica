# 依 calib.txt 建議逐格增益倍率：fitgain.py [格起 格迄]。只用鋪面與 R9 牆，中位數比值；印出倍率與殘差
import re,sys,numpy as np,collections
W={4001:3,4002:2,4003:2,4004:2,4007:2,5:2,23:1.5,24:1.5,25:1.5,27:1.5};T=collections.defaultdict(list);m=None
for l in open('out/scratch/calib.txt'):
    if l[0]=='#':m=int(re.match(r'#(\d+)',l)[1]);continue
    if m not in W:continue
    n=int(l.split()[0]);q=[[int(v) for v in p.split(',')] for p in re.findall(r'\s*(\d+,\s*\d+,\s*\d+)',l)];T[n].append((m,int(l.split()[1]),q[:3],q[3:]))
for n in sorted(T):
    r=[];w=[]
    for m,s,a,b in T[n]:
        for k in range(3):r.append(2.2*np.log((np.array(a[k])+4)/(np.array(b[k])+4)));w.append(W[m]*s**.5)
    r=np.array(r);w=np.array(w);e=(r*w[:,None]).sum(0)/w.sum();print(n,'倍率',np.exp(e).round(2),'散布',round(float(np.sqrt(((r-e)**2*w[:,None]).sum()/w.sum()/3)),2))
