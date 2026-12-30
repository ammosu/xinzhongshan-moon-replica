# 全程鏡頭：兩支影片每秒 2 格（ref/route/a_*、b_*，a 的編號同 ref/context）一起解 → out/sfm/route/model/*
# 用法：sfm_route.py feat | match | map。a 的結尾和 b 的開頭是同一處，另外互相配對
import pycolmap,pathlib,time,sys
t0=time.time();P=lambda *a:print(f'{time.time()-t0:.0f}s',*a,flush=True);T=10
img=pathlib.Path('ref/route');w=pathlib.Path('out/sfm/route');w.mkdir(parents=True,exist_ok=True);db=w/'db.db'
seq=sorted(p.name for p in img.glob('*.jpg'));step=sys.argv[1]
if step=='feat':
    if 'fresh' in sys.argv and db.exists():db.unlink()
    eo=pycolmap.FeatureExtractionOptions();eo.num_threads=T;eo.max_image_size=1920;eo.sift.max_num_features=6000
    ro=pycolmap.ImageReaderOptions();ro.camera_model='OPENCV';ro.camera_params='1160,1160,540,960,0.0054,0.0031,0,0'
    pycolmap.extract_features(db,img,image_names=seq,camera_mode=pycolmap.CameraMode.SINGLE,reader_options=ro,extraction_options=eo);P('特徵')
if step=='match':   # 斷點附近另有 a_0050x05 之類的加密影格（快速轉頭時用）
    pr=set();D=[i for i,s in enumerate(seq) if 'x' in s]
    for i in D:
        for k in list(range(1,13))+[15,18,22]:
            for j in (i-k,i+k):
                if 0<=j<len(seq):pr.add((seq[min(i,j)],seq[max(i,j)]))
    for i,a in enumerate(seq):
        for k in (1,2,3,4,5,6,7,8,10,12,15,18):
            if i+k<len(seq):pr.add((a,seq[i+k]))
    A=[s for s in seq if s[0]=='a'][-60:];B=[s for s in seq if s[0]=='b'][:60]
    for x in A[::2]:
        for y in B[::2]:pr.add((x,y))
    (w/'pairs.txt').write_text('\n'.join(' '.join(p) for p in sorted(pr)));mo=pycolmap.FeatureMatchingOptions();mo.num_threads=T
    po=pycolmap.ImportedPairingOptions();po.match_list_path=str(w/'pairs.txt');pycolmap.match_image_pairs(db,matching_options=mo,pairing_options=po);P('配對',len(pr))
if step=='map':
    o=pycolmap.IncrementalPipelineOptions();o.num_threads=T;o.min_model_size=15;o.mapper.init_min_tri_angle=8;o.mapper.abs_pose_min_num_inliers=15;o.mapper.abs_pose_min_inlier_ratio=.1;o.mapper.max_reg_trials=6;o.ba_refine_focal_length=False;o.ba_refine_extra_params=False
    o.ba_global_frames_ratio=1.25;o.ba_global_points_ratio=1.25
    if len(sys.argv)>4:o.image_names=[x for x in seq if sys.argv[3]<=x[:6]<=sys.argv[4]];o.num_threads=5   # 只解一小段：map 輸出名 起 迄
    m0=w/(sys.argv[2] if len(sys.argv)>2 else 'model');m0.mkdir(exist_ok=True);ms=pycolmap.incremental_mapping(db,img,m0,o)
    for k,m in ms.items():
        n=sorted(i.name for i in m.images.values() if i.has_pose);P('模型',k,'張',len(n),'點',len(m.points3D),'誤差 %.2f'%m.compute_mean_reprojection_error(),n[0],n[-1])
