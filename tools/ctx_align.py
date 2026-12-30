# 情境模型對齊世界座標（以共同的片段格做相似變換）→ out/sfm/ctx.npz；點雲只供量測
import sys,numpy as np,pycolmap,pathlib;sys.path.insert(0,'tools');import sfmio
w=np.load('out/sfm/world.npz');m,K,P=sfmio.load('out/sfm/ctx/model/1');cn=[n for n in P if isinstance(n,int)];ix={n:i for i,n in enumerate(range(len(w['C'])))}
A=np.array([P[n][1] for n in cn]);B=np.array([w['C'][n] for n in cn]);a=A-A.mean(0);b=B-B.mean(0)
# 位置幾乎在一直線上：把鏡頭朝向也放進來一起解旋轉
M=np.zeros((3,3));sc=np.linalg.norm(b)/np.linalg.norm(a)
for n in cn:M+=2*(w['R'][n].T@P[n][0])
M+=(b.T@(a*sc))/len(cn)*.2;U,_,Vt=np.linalg.svd(M);R=U@np.diag([1,1,np.linalg.det(U@Vt)])@Vt;s=(b*(a@R.T)).sum()/(a**2).sum();t=B.mean(0)-s*R@A.mean(0)
W=lambda X:s*np.asarray(X)@R.T+t;e=np.linalg.norm(W(A)-B,axis=1);ang=[np.degrees(np.arccos(np.clip((np.trace((P[n][0]@R.T)@w['R'][n].T)-1)/2,-1,1))) for n in cn]
print('共同格',len(cn),'比例 %.3f 位置差中位 %.3f 最大 %.3f m；角度差中位 %.2f 最大 %.2f 度'%(s,np.median(e),e.max(),np.median(ang),np.max(ang)))
X=[];N=[];Cc=[]
for p in m.points3D.values():
    if p.error<1.5 and p.track.length()>=3:X.append(p.xyz);Cc.append(p.color)
nm=[k for k in P if not isinstance(k,int)];np.savez('out/sfm/ctx.npz',name=nm,R=[P[k][0]@R.T for k in nm],C=W([P[k][1] for k in nm]),X=W(X),rgb=Cc)
for k in sorted(nm)[::6]:print(k,W(P[k][1]).round(2))
