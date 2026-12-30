# 聯合求解：log(原/製) = 逐格曝光 g(格) + 材質偏差 a(材質)。jointfit.py [apply 阻尼]：把 g 寫回 data/gain.txt，並列出材質偏差
import re,sys,numpy as np
R=[];name={};m=None
for l in open('out/scratch/calib_all.txt'):
    if l[0]=='#':m=int(re.match(r'#(\d+)',l)[1]);name[m]=l.strip();continue
    q=[[int(v) for v in p.split(',')] for p in re.findall(r'\s*(\d+,\s*\d+,\s*\d+)',l)]
    if len(q)<6:continue
    n,s=map(int,l.split()[:2]);a,b=np.array(q[1],float),np.array(q[4],float)
    if a.max()>247 or b.max()>250 or min(a.min(),b.min())<9:continue
    lin=lambda x:np.log((((x/255)+.055)/1.055)**2.4)
    R.append((n,m,s**.5,lin(a)-lin(b)))
F=sorted({r[0] for r in R});M=sorted({r[1] for r in R});cnt={k:len({r[0] for r in R if r[1]==k}) for k in M};M=[k for k in M if cnt[k]>=4];R=[r for r in R if r[1] in M]
fi={k:i for i,k in enumerate(F)};mi={k:i for i,k in enumerate(M)};g=np.zeros((len(F),3));a=np.zeros((len(M),3))
f=np.array([fi[r[0]] for r in R]);m=np.array([mi[r[1]] for r in R]);w0=np.array([min(r[2],120) for r in R]);y=np.array([r[3] for r in R]);w=w0.copy()
for it in range(300):
    for j in range(3):
        r=y[:,j]-a[m,j];num=np.bincount(f,w*r,len(F));den=np.bincount(f,w,len(F));g[:,j]=num/den
        r=y[:,j]-g[f,j];num=np.bincount(m,w*r,len(M));den=np.bincount(m,w,len(M))+30;a[:,j]=num/den
    e=np.abs((y-g[f]-a[m]).mean(1));w=w0/(1+(e/.25)**2)
# 規範：以天空（0）與最常見材質的加權平均為零
W=np.bincount(m,w0,len(M));ref=(a*W[:,None]).sum(0)/W.sum() if '--sky' not in sys.argv else a[mi[0]];a-=ref;g+=ref
print('g');print(' '.join(f'{k}:{np.exp(g[fi[k]].mean()):.2f}' for k in F))
print('材質偏差（>1 表示原片較亮）')
for i in np.argsort(-W)[:int(60)]:print('%6.0f'%W[i],cnt[M[i]],np.exp(a[i]).round(2),name[M[i]][:70])
if 'apply' in sys.argv:
    k=float(sys.argv[sys.argv.index('apply')+1]);G=open('data/gain.txt').readlines();head=[l for l in G if l[0]=='#'];D=np.array([[float(x) for x in l.split()] for l in G if l[0]!='#']);fr=sorted(set(D[:,0].astype(int))|set(F));o=[]
    for n in fr:
        r=np.array([np.interp(n,D[:,0],D[:,j]) for j in range(1,D.shape[1])]);r[:3]*=np.exp([k*np.interp(n,F,g[:,j]) for j in range(3)]);o.append(f'{n} '+' '.join('%.3g'%x for x in r)+'\n')
    open('data/gain.txt','w').write(''.join(head)+''.join(o))
e1=np.abs((y-g[f]).mean(1));print('加權殘差：扣曝光後 %.3f，扣曝光與材質後 %.3f'%((w0*np.minimum(e1,1)).sum()/w0.sum(),(w0*np.minimum(np.abs((y-g[f]-a[m]).mean(1)),1)).sum()/w0.sum()))
