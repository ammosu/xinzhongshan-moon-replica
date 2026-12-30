# 把 fitgain 建議的倍率寫回 data/gain.txt（格點線性內插；指定範圍與阻尼）。setgain.py [阻尼] [起格 迄格]
import re,sys,subprocess,numpy as np
k=float(sys.argv[1]) if len(sys.argv)>1 else .8;a,b=(int(sys.argv[2]),int(sys.argv[3])) if len(sys.argv)>3 else (0,1199)
o=subprocess.run(['.venv/bin/python','tools/fitgain.py'],capture_output=True,text=True).stdout;F=[];R=[]
for l in o.splitlines():
    v=re.findall(r'[\d.]+',l);F.append(int(v[0]));R.append([float(x) for x in v[1:4]])
F=np.array(F);R=np.log(np.array(R))*k;L=[]
G=[l for l in open('data/gain.txt')];head=[l for l in G if l[0]=='#'];D=np.array([[float(x) for x in l.split()] for l in G if l[0]!='#'])
fr=sorted(set(D[:,0].astype(int))|set(F.tolist()));out=[]
for n in fr:
    r=np.array([np.interp(n,D[:,0],D[:,j]) for j in range(1,D.shape[1])])
    if a<=n<=b:r[:3]*=np.exp([np.interp(n,F,R[:,j]) for j in range(3)])
    out.append(f'{n} '+' '.join('%.3g'%x for x in r)+'\n')
open('data/gain.txt','w').write(''.join(head)+''.join(out))
