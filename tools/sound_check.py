"""聲音離線檢查：walk --sounds 輸出的各段音量、最突出單音比周圍高幾分貝，並畫頻譜圖。用法：sound_check.py 檔.f32 圖.png"""
import sys,numpy as np
from scipy import signal
from PIL import Image
a=np.fromfile(sys.argv[1],'<f4').reshape(-1,2);m=a.mean(1);SR=48000
N="roll4 roll7 ledge5050 rail5050 bslide_ledge bslide_rail ollie_flip bail brush grass push".split();ims=[]
for i,n in enumerate(N):
    x=m[i*2*SR:(i+1)*2*SR];f,p=signal.welch(x[SR//4:SR*7//4],SR,nperseg=4096);d=10*np.log10(p+1e-14);k=(f>150)&(f<9000);sm=signal.medfilt(d,61);e=(d-sm)[k];j=e.argmax()
    c=(f*p).sum()/p.sum();r=20*np.log10(np.sqrt((x**2).mean())+1e-9);pk=np.abs(a[i*2*SR:(i+1)*2*SR]).max();print(f"{n:14s} 音量 {r:6.1f} dB 峰值 {pk:.2f} 重心 {c:5.0f} Hz 最突出 {f[k][j]:5.0f} Hz +{e[j]:.1f} dB")
f,t,S=signal.spectrogram(m,SR,nperseg=1024,noverlap=512);k=f<12000;S=10*np.log10(S[k]+1e-12);S=np.clip((S+110)/60,0,1)[::-1];im=Image.fromarray((S*255).astype('u1')).resize((1760,400));im.save(sys.argv[2])
