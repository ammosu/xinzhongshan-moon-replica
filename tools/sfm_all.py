# 全部影格＋片段前後情境影格一起解鏡頭。先解關鍵格，再把其餘影格補進同一個模型。輸出 out/sfm/{key,all}
import pycolmap,pathlib,time,sys
t0=time.time();P=lambda *a:print(f'{time.time()-t0:.0f}s',*a,flush=True);T=10
img=pathlib.Path('ref');w=pathlib.Path('out/sfm');w.mkdir(parents=True,exist_ok=True);db=w/'db.db'
f=lambda i:f'f1080/{i:04d}.jpg'
c=lambda i:f'context/a_{i:04d}.jpg'
allf=[f(i) for i in range(1200)];K=[*range(0,1200,5),1199];cb=[c(i) for i in range(340,400)];ca=[c(i) for i in range(480,521)]
if not (w/'matched').exists():
    if db.exists():db.unlink()
    eo=pycolmap.FeatureExtractionOptions();eo.num_threads=T;eo.max_image_size=1920;eo.sift.max_num_features=5000
    ro=pycolmap.ImageReaderOptions();ro.camera_model='OPENCV';ro.camera_params='1160,1160,540,960,0.0054,0.0031,0,0'
    pycolmap.extract_features(db,img,image_names=allf+cb+ca,camera_mode=pycolmap.CameraMode.SINGLE,reader_options=ro,extraction_options=eo);P('特徵')
    pr=set()
    for i in range(len(K)):
        for k in (1,2,3,4,6,8,11,15,20,28):
            if i+k<len(K):pr.add((f(K[i]),f(K[i+k])))
    for n in range(1200):
        if n in K:continue
        b=n//5*5
        for m in (b-5,b,b+5,b+10):
            m=min(m,1199) if m>1195 else m
            if m>=0:pr.add((f(n),f(m)))
    seq=cb+[f(i) for i in range(0,1200,15)]+ca
    for i,a in enumerate(seq):
        for k in (1,2,3,4,5,6,8,10,13):
            if i+k<len(seq):
                p=(a,seq[i+k])
                if p not in pr:pr.add(p)
    # 情境影格與片段前後端更密的配對
    for a in cb[-25:]:
        for n in range(0,80,10):pr.add((a,f(n)))
    for a in ca[:25]:
        for n in range(1100,1200,10):pr.add((a,f(n)))
    (w/'pairs.txt').write_text('\n'.join(' '.join(p) for p in sorted(pr)));mo=pycolmap.FeatureMatchingOptions();mo.num_threads=T
    po=pycolmap.ImportedPairingOptions();po.match_list_path=str(w/'pairs.txt');pycolmap.match_image_pairs(db,matching_options=mo,pairing_options=po);P('配對',len(pr));(w/'matched').write_text('1')
def rep(ms,tag):
    for k,m in ms.items():
        n=sorted(i.name for i in m.images.values() if i.has_pose)
        P(tag,'模型',k,'張',len(n),'點',len(m.points3D),'誤差 %.2f'%m.compute_mean_reprojection_error(),n[0],n[-1],[x.params.round(4).tolist() for x in m.cameras.values()])
o=pycolmap.IncrementalPipelineOptions();o.num_threads=T;o.min_model_size=30
if not (w/'key').exists():
    (w/'key').mkdir();o.image_names=[f(i) for i in K]+cb+ca
    ms=pycolmap.incremental_mapping(db,img,w/'key',o);rep(ms,'關鍵')
