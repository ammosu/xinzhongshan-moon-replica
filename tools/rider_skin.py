#!/usr/bin/env python3
# 修正滑板手小腿以下的權重：整隻鞋跟著腳掌與腳趾，褲管跟著小腿（下緣少量跟著腳）。只改 GLB 裡的權重，網格與貼圖不動。
# 用法：.venv/bin/python tools/rider_skin.py 輸入.glb 輸出.glb
import json,struct,sys,numpy as np
src,dst=sys.argv[1:3];d=bytearray(open(src,'rb').read());n=struct.unpack_from('<I',d,12)[0];J=json.loads(d[20:20+n]);O=28+n
T={5126:'<f4',5125:'<u4',5123:'<u2',5121:'u1'};C={'SCALAR':1,'VEC2':2,'VEC3':3,'VEC4':4}
def acc(i):
    a=J['accessors'][i];v=J['bufferViews'][a['bufferView']];assert 'byteStride' not in v;c=C[a['type']]
    return np.frombuffer(d,T[a['componentType']],a['count']*c,O+v.get('byteOffset',0)+a.get('byteOffset',0)).reshape(-1,c)
sm=lambda a,b,x:(lambda t:t*t*(3-2*t))(np.clip((x-a)/(b-a),0,1))
names=[J['nodes'][k]['name'] for k in J['skins'][0]['joints']];ix={k:i for i,k in enumerate(names)}
for p in J['meshes'][0]['primitives'][:1]:
    A=p['attributes'];P=acc(A['POSITION']).astype(float);jt=acc(A['JOINTS_0']);wt=acc(A['WEIGHTS_0']);assert wt.dtype==np.dtype('<f4')
    W=np.zeros((len(P),len(names)));np.add.at(W,(np.arange(len(P))[:,None],jt),wt);x,y,z=P.T
    hem=.088-.214*(z+.03)                                   # 褲腳下緣：前高後低（側視圖量的）
    cloth=sm(-.004,.005,y-hem)
    for s,sg in(('l_',-1),('r_',1)):
        o='r_' if s=='l_' else 'l_';me=(x*sg>0)&(y<.60)
        for k in('thigh','shin','foot','toe'):W[me,ix[s+k]]+=W[me,ix[o+k]];W[me,ix[o+k]]=0
        me=(x*sg>0)&(y<.62);th,sh,ft,to=(ix[s+k] for k in('thigh','shin','foot','toe'));low=W[:,sh]+W[:,ft]+W[:,to]
        toe=sm(-.030,-.085,z) if 0 else 1-sm(-.085,-.030,z)
        f=cloth*.28*(1-sm(.0,.13,y-hem))+(1-cloth)
        W[me,sh]=(low*(1-f))[me];W[me,to]=(low*(1-cloth)*toe)[me];W[me,ft]=(low*f)[me]-W[me,to]
    W=np.maximum(W,0);q=np.argsort(-W,1)[:,:4];w=np.take_along_axis(W,q,1);w/=w.sum(1,keepdims=True)
    np.copyto(np.ndarray(jt.shape,jt.dtype,d,O+J['bufferViews'][J['accessors'][A['JOINTS_0']]['bufferView']].get('byteOffset',0)+J['accessors'][A['JOINTS_0']].get('byteOffset',0)),q.astype(jt.dtype))
    np.copyto(np.ndarray(wt.shape,wt.dtype,d,O+J['bufferViews'][J['accessors'][A['WEIGHTS_0']]['bufferView']].get('byteOffset',0)+J['accessors'][A['WEIGHTS_0']].get('byteOffset',0)),w.astype(wt.dtype))
open(dst,'wb').write(d);print('改好',dst,len(d))
