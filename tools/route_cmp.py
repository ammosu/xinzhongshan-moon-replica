# 全程同鏡位對照：原片（左）與走路版場景（右）並排。
# route_cmp.py 輸出.jpg 格[,格…] [寬=360] [spp=24] [每列組數=4]；格如 a_0100、b_0200、a_0050x05，可寫 a:1:66:10（起:迄:間隔）
# 第一次執行會把 route.npz 的鏡頭寫成 out/sfm/route_cams.txt（--cams 格式，順序同 route.npz）
import sys,os,subprocess,numpy as np,cv2,shutil
sys.path.insert(0,'tools')
from concurrent.futures import ThreadPoolExecutor as T
CF='out/sfm/route_cams.txt';r=np.load('out/sfm/route.npz');NM=[str(a) for a in r['name']];ID={n:i for i,n in enumerate(NM)}
def quat(M):
    q=np.array([1+M[0,0]+M[1,1]+M[2,2],1+M[0,0]-M[1,1]-M[2,2],1-M[0,0]+M[1,1]-M[2,2],1-M[0,0]-M[1,1]+M[2,2]]).clip(0)**.5/2
    s=np.array([M[2,1]-M[1,2],M[0,2]-M[2,0],M[1,0]-M[0,1]]);k=int(np.argmax(q))
    if k==0:return np.r_[q[0],s/(4*q[0])]
    i=k-1;j,l=(i+1)%3,(i+2)%3;o=np.zeros(4);o[k]=q[k];o[0]=s[i]/(4*q[k]);o[1+j]=(M[i,j]+M[j,i])/(4*q[k]);o[1+l]=(M[i,l]+M[l,i])/(4*q[k]);return o
if not os.path.exists(CF):
    with open(CF,'w') as f:
        f.write('# focal 1158.18  全程鏡頭\n')
        for i,(R,C) in enumerate(zip(r['R'],r['C'])):
            M=(np.diag([1,-1,-1])@R).T;q=quat(M);f.write(f'{i} {C[0]:.5f} {C[1]:.5f} {C[2]:.5f} '+' '.join(f'{v:.7f}' for v in q)+' 0 0\n')
if __name__=='__main__':
    o=sys.argv[1];L=[]
    for a in sys.argv[2].split(','):
        if ':' in a:s,i,j,k=a.split(':');L+=[f'{s}_{q:04d}' for q in range(int(i),int(j)+1,int(k))]
        else:L.append(a)
    L=[n if n in ID else min((m for m in ID if m[0]==n[0] and m[2:].isdigit()),key=lambda m:abs(int(m[2:])-int(n[2:]))) for n in L];L=list(dict.fromkeys(L))   # 沒有鏡位的格換成最近的
    w=int(sys.argv[3]) if len(sys.argv)>3 else 360;spp=sys.argv[4] if len(sys.argv)>4 else '24';nc=int(sys.argv[5]) if len(sys.argv)>5 else 4;h=w*16//9
    d='out/scratch/cmp_'+os.path.basename(o).split('.')[0];shutil.rmtree(d,ignore_errors=True);e=dict(os.environ,VK_DRIVER_FILES='/usr/share/vulkan/icd.d/nvidia_icd.json')
    p=subprocess.run(['./build/render','--walkscene','--cams',CF,'--seq',d,'--list',','.join(str(ID[n]) for n in L),'--spp',spp,'--width',str(w)],env=e,capture_output=True,text=True)
    if p.returncode:print(p.stderr[-800:]);sys.exit(1)
    def one(n):
        a=cv2.resize(cv2.imread(f'ref/route/{n}.jpg'),(w,h),interpolation=cv2.INTER_AREA);b=cv2.imread(f'{d}/{ID[n]:04d}.png')
        A,B=a.mean(2),b.mean(2);g=(A>12)&(A<235)&(B>6);k=np.clip(np.median(A[g]/B[g]),.5,2.);b=(b*k).clip(0,255).astype(np.uint8)   # 只調整體亮度，看位置與大小
        q=np.hstack([a,b,np.full((h,6,3),40,np.uint8)]);cv2.putText(q,n,(5,18),0,.55,(0,0,0),4);cv2.putText(q,n,(5,18),0,.55,(0,255,255),1);return q
    with T(6) as t:I=list(t.map(one,L))
    while len(I)%nc:I.append(np.zeros_like(I[0]))
    cv2.imwrite(o,np.vstack([np.hstack(I[k:k+nc]) for k in range(0,len(I),nc)]),[1,88]);print(o,len(L))
