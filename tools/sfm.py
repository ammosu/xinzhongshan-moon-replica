# 粗解鏡頭：每 5 格取一格（加最後一格），循序配對。輸出 ref/sfm/out/<n>，影像檔名就是影格編號
import pycolmap,pathlib,time
t0=time.time();P=lambda *a:print(f'{time.time()-t0:.0f}s',*a,flush=True);T=10
img=pathlib.Path('ref/f1080');w=pathlib.Path('ref/sfm');(w/'out').mkdir(parents=True,exist_ok=True);db=w/'db.db'
N=[f'{i:04d}.jpg' for i in [*range(0,1200,5),1199]]
if not db.exists():
    eo=pycolmap.FeatureExtractionOptions();eo.num_threads=T;eo.max_image_size=1920;eo.sift.max_num_features=6000
    ro=pycolmap.ImageReaderOptions();ro.camera_model='OPENCV';ro.camera_params='1152,1152,540,960,0,0,0,0'
    pycolmap.extract_features(db,img,image_names=N,camera_mode=pycolmap.CameraMode.SINGLE,reader_options=ro,extraction_options=eo);P('特徵')
    pr=[(N[i],N[i+k]) for i in range(len(N)) for k in (1,2,3,4,6,8,11,15,20,28) if i+k<len(N)]
    (w/'pairs.txt').write_text('\n'.join(' '.join(p) for p in pr));mo=pycolmap.FeatureMatchingOptions();mo.num_threads=T
    po=pycolmap.ImportedPairingOptions();po.match_list_path=str(w/'pairs.txt');pycolmap.match_image_pairs(db,matching_options=mo,pairing_options=po);P('配對',len(pr))
o=pycolmap.IncrementalPipelineOptions();o.num_threads=T;o.min_model_size=15
for k,m in pycolmap.incremental_mapping(db,img,w/'out',o).items():
    n=sorted(int(i.name[:4]) for i in m.images.values() if i.has_pose)
    P('模型',k,'張',len(n),'/',len(N),'點',len(m.points3D),'誤差 %.2f'%m.compute_mean_reprojection_error(),'範圍',n[0],n[-1],[c.params.round(4).tolist() for c in m.cameras.values()])
