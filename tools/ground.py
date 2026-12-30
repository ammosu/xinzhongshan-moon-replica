import numpy as np
g=np.load('out/scratch/ground.npz');U0,V0,S,nu,nv=float(g['U0']),float(g['V0']),float(g['S']),int(g['nu']),int(g['nv']);cA=g['cA'].reshape(nv,nu);cB=g['cB'].reshape(nv,nu);curb=g['curb']
def ev(c,x,z):
    x,z=np.broadcast_arrays(np.asarray(x,float),np.asarray(z,float));u=((x-U0)/S).clip(0,nu-4.001);v=((z-V0)/S).clip(0,nv-4.001);i=np.floor(u).astype(int);j=np.floor(v).astype(int)
    b=lambda f:((1-f)**3/6,(3*f**3-6*f**2+4)/6,(-3*f**3+3*f**2+3*f+1)/6,f**3/6);bu=b(u-i);bv=b(v-j);r=0
    for a in range(4):
        for e in range(4):r=r+bv[a]*bu[e]*c[j+a,i+e]
    return r
def isleft(x,z):return (x<np.interp(-np.asarray(z),-curb[:,1],curb[:,0]))&(np.asarray(z)<-14.8)
def h(x,z):return np.where(isleft(x,z),ev(cB,x,z),ev(cA,x,z))
def lift(n,uv,layer='A',dh=0.): # 像素落到地面
    import geo;r=geo.ray(n,uv);C=geo.C[n];c=cA if layer=='A' else cB;t=np.full(len(r),1.);y=C[1]-1.5
    for _ in range(40):
        t=(y-C[1])/np.minimum(r[:,1],-1e-3);X=C+r*t[:,None];y=.5*y+.5*(ev(c,X[:,0],X[:,2])+dh)
    return C+r*t[:,None]
