# 情境影格 a_0240–a_0480（含片段 0–300 格）另解一次鏡頭，再以共同影格相似變換到世界座標 → out/sfm/ctx.npz（name,R,C；點雲 X 只供量測）
import pycolmap,pathlib,time,sys,numpy as np
sys.path.insert(0,'tools');t0=time.time();P=lambda *a:print(f'{time.time()-t0:.0f}s',*a,flush=True);T=10
img=pathlib.Path('ref');w=pathlib.Path('out/sfm/ctx');w.mkdir(parents=True,exist_ok=True);db=w/'db.db'
f=lambda i:f'f1080/{i:04d}.jpg'
c=lambda i:f'context/a_{i:04d}.jpg'
seq=[c(i) for i in range(240,400)]+[f(i) for i in range(0,331,10)]
if not (w/'matched').exists():
    if db.exists():db.unlink()
    eo=pycolmap.FeatureExtractionOptions();eo.num_threads=T;eo.max_image_size=1920;eo.sift.max_num_features=6000
    ro=pycolmap.ImageReaderOptions();ro.camera_model='OPENCV';ro.camera_params='1160,1160,540,960,0.0054,0.0031,0,0'
    pycolmap.extract_features(db,img,image_names=seq,camera_mode=pycolmap.CameraMode.SINGLE,reader_options=ro,extraction_options=eo);P('特徵')
    pr=set()
    for i,a in enumerate(seq):
        for k in (1,2,3,4,5,6,7,8,10,12,15,18):
            if i+k<len(seq):pr.add((a,seq[i+k]))
    (w/'pairs.txt').write_text('\n'.join(' '.join(p) for p in sorted(pr)));mo=pycolmap.FeatureMatchingOptions();mo.num_threads=T
    po=pycolmap.ImportedPairingOptions();po.match_list_path=str(w/'pairs.txt');pycolmap.match_image_pairs(db,matching_options=mo,pairing_options=po);P('配對',len(pr));(w/'matched').write_text('1')
o=pycolmap.IncrementalPipelineOptions();o.num_threads=T;o.min_model_size=15;o.mapper.init_min_tri_angle=8;o.mapper.abs_pose_min_num_inliers=18;o.mapper.abs_pose_min_inlier_ratio=.15;o.ba_refine_focal_length=False;o.ba_refine_extra_params=False
m0=w/'model';m0.mkdir(exist_ok=True);ms=pycolmap.incremental_mapping(db,img,m0,o)
for k,m in ms.items():
    n=sorted(i.name for i in m.images.values() if i.has_pose);P('模型',k,'張',len(n),'點',len(m.points3D),'誤差 %.2f'%m.compute_mean_reprojection_error(),n[0],n[-1])
