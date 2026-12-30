# 兩側臨街面：街道座標 d（沿街往南）、e（垂直街道往東），每 12 公尺一段，列出離路線兩側樓房高度帶的點最集中的 e
import sys;sys.path.insert(0,'tools')
import numpy as np,geo
SD=np.array([.16347,.98655]);SV=np.array([.98655,-.16347]);X=geo.XR;d=X[:,[0,2]]@SD;e=X[:,[0,2]]@SV;ks=sorted(k for k in geo.C if str(k).startswith('r:'));C=np.array([geo.C[k] for k in ks]);cd=C[:,[0,2]]@SD;ce=C[:,[0,2]]@SV
print('  d 範圍      路線e  地面y | 西側面 e(點數,最高點離地)… | 東側面 e(點數,最高點離地)…')
for a in np.arange(210,-324,-12):
    m=(cd<=a)&(cd>a-12)
    if not m.any():
        j=np.argmin(np.abs(cd-(a-6)));m=np.zeros(len(cd),bool);m[j]=1
    pe,g=np.median(ce[m]),np.median(C[m,1])-1.48;q=(d<=a)&(d>a-12)&(X[:,1]>g+3.2)&(X[:,1]<g+28);o=[]
    for s in (-1,1):
        r=(e[q]-pe)*s;k=(r>4)&(r<45);h,b=np.histogram(r[k],np.arange(4,45.5,.5));w=np.convolve(h,[1,1],'same');t=[];w=w.astype(float)
        for _ in range(3):
            i=int(w.argmax())
            if w[i]<18:break
            f=np.abs(r-b[i])<.6;t.append('%.1f(%d,%.0f)'%(pe+s*np.median(r[f]),w[i],np.percentile(X[q][f,1],97)-g));w[max(0,i-3):i+4]=0
        o.append(' '.join(t) or '-')
    print('%5d→%5d %7.1f %6.2f | %s | %s'%(a,a-12,pe,g,*o))
