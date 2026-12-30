# 多格三角測量：tri.py 名稱=格:u,v/格:u,v… 
import sys;sys.path.insert(0,'tools');import geo
for a in sys.argv[1:]:
    n,o=a.split('=');q=[(int(p.split(':')[0]),*map(float,p.split(':')[1].split(','))) for p in o.split('/')];X,r=geo.tri(q);print(f'{n:12s}',X.round(2),r)
