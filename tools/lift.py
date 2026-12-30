# 像素折線落到地面：lift.py 影格 層(A/B/y=高度) u,v u,v …
import sys,numpy as np;sys.path.insert(0,'tools');import geo,ground
n=int(sys.argv[1]);L=sys.argv[2];p=np.array([list(map(float,a.split(','))) for a in sys.argv[3:]])
if L[0]=='y':X=geo.onplane(n,p,[0,float(L[2:]),0],np.array([0,1.,0]))
else:X=ground.lift(n,p,L)
print(n,L,' '.join(f'{x:.2f} {z:.2f}' for x,_,z in X));print('   y',' '.join(f'{x[1]:.2f}' for x in X))
