# 讀解好的鏡頭：回傳 {影格: (R 世界到鏡頭, C 鏡頭中心)} 與內參；情境影格用負號前綴鍵 'a_0340'
import numpy as np,pycolmap,pathlib
def load(path):
    m=pycolmap.Reconstruction(path);c=list(m.cameras.values())[0];K=dict(zip(c.params_info.replace(' ','').split(','),c.params));P={}
    for i in m.images.values():
        if not i.has_pose:continue
        T=i.cam_from_world();T=T() if callable(T) else T;R=T.rotation.matrix();k=pathlib.Path(i.name).stem
        P[int(k) if k.isdigit() else k]=(R,-R.T@T.translation)
    return m,K,P
def img(k):return f'ref/f1080/{k:04d}.jpg' if isinstance(k,int) else f'ref/context/{k}.jpg'
