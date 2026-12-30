# 把影像模型產生的招牌大圖依版面切成一張張貼圖，放進 assets/signs/。
# 在專案根目錄執行：.venv/bin/python tools/cut_signs.py（大圖在 ref/signs/gen/，不進 git）
import cv2,numpy as np,json,os
G='ref/signs/gen/xzs_sign_%s.jpeg';O='assets/signs/';os.makedirs(O,exist_ok=True)
# 名稱：最長邊像素（約 200 px／公尺，近看的再高一些）
N={'A':{2:('law_h_liu',1000),5:('law_v_liu',560),6:('yibox',560),7:('planb',900)},
 'B':{1:('nightbus',500),2:('elev_tower',500),4:('r9_hang',1500),5:('elev_box',900),6:('giveway',640),7:('rules',400),8:('notice',400),9:('nolean',300)},
 'C':{3:('hydrant',320),4:('box_R',240),5:('box_G',240),6:('box_BR',240),7:('box_BL',240),8:('box_O',240),9:('box_EXIT',240),10:('box_metro',240)},
 'D':{i+1:(f'shop{i:02d}',900) for i in range(16)},
 'F':{1:('law_h_liang',1000),2:('coffee',1100),3:('notary',300),4:('law_s',360),5:('r9cafe',360),6:('guobin_box',360),7:('iris',900),8:('smile',900),9:('fabu',600),11:('ft_disc',300)},
 'G':{i+1:(f'win{i+1}',520) for i in range(8)}}
def cut(k):
    im=cv2.imread(G%k)
    if im is None:print('缺',k);return
    f=im.shape[1]/2752;hsv=cv2.cvtColor(im,40);bg=(abs(hsv[...,0].astype(int)-150)<9)&(hsv[...,1]>190)&(hsv[...,2]>190)
    for n,x,y,w,h in json.load(open(f'ref/signs/{k}.json')):
        if n not in N[k]:continue
        name,size=N[k][n];m=int(28*f);X0,Y0,X1,Y1=[int(round(v*f)) for v in (x,y,x+w,y+h)]
        if k!='D': # 以洋紅底找出實際邊界
            a=max(0,X0-m);b=max(0,Y0-m);fg=~bg[b:Y1+m,a:X1+m];c=np.where(fg.mean(0)>.5)[0];r=np.where(fg.mean(1)>.5)[0];X0,X1,Y0,Y1=a+c[0],a+c[-1]+1,b+r[0],b+r[-1]+1
        i=3 if k!='D' else 6;s=im[Y0+i:Y1-i,X0+i:X1-i]
        # 圓角外殘留的洋紅改成鄰近底色
        q=cv2.dilate(bg[Y0+i:Y1-i,X0+i:X1-i].astype(np.uint8),np.ones((5,5)))
        if q.any():s=cv2.inpaint(s,q,5,cv2.INPAINT_TELEA)
        if name=='ft_disc':h_,w_=s.shape[:2];s=s[int(.135*h_):int(.94*h_),int(.047*w_):int(.944*w_)]
        if name=='coffee': # 橘字實際偏褐
            f_=s.astype(np.float32);o_=np.clip((f_[...,2]-f_[...,0]-60)/60,0,1)[...,None];s=(f_*(1-o_)+(f_*np.float32([1.0,.80,.70]))*o_).astype(np.uint8)
        z=size/max(s.shape[:2]);s=cv2.resize(s,None,fx=z,fy=z,interpolation=cv2.INTER_AREA);cv2.imwrite(O+name+'.png',s);print(name,s.shape[1],s.shape[0],end='；')
        if k=='D':vertical(s,name)
CH=[4,4,4,4,4,4,4,4,4,6,4,4,4,4,4,4]
def vertical(s,name): # 橫招的店名逐字疊成直招
    H,W=s.shape[:2];n=CH[int(name[4:])];b=np.median(s[int(H*.2):int(H*.8)].reshape(-1,3),0);d=np.abs(s.astype(int)-b).max(2)>70;d[:int(H*.1)]=0;d[int(H*.9):]=0;c=d[:,:int(W*.56)].any(0);c[:int(W*.05)]=0;xs=np.where(c)[0];g=np.where(np.diff(xs)>W*.045)[0]
    e=xs[-1]
    for j in g:
        if xs[j]>W*.38:e=xs[j];break
    a=xs[0];
    if name=='shop15':a,e=int(W*.068),int(W*.482)
    p=(e-a)/(n-.12);t=int(p*1.02);o=[]
    for i in range(n):
        x=int(a-.06*p+i*p);o.append(cv2.resize(s[int(H*.12):int(H*.88),max(0,x):x+t],(t,int(H*.76))))
    v=np.vstack(o);v=cv2.copyMakeBorder(v,int(t*.15),int(t*.15),int(t*.12),int(t*.12),cv2.BORDER_REPLICATE);cv2.imwrite(O+name+'v.png',cv2.resize(v,(90,int(90*v.shape[0]/v.shape[1])),interpolation=cv2.INTER_AREA))
for k in 'ABCDFG':cut(k)
# 亮遠法律事務所的直招：橫招的標誌與字重排成直式（街景上就是這個排法）
s=cv2.imread(O+'law_h_liang.png')
if s is not None:
    H,W=s.shape[:2];b=np.median(s.reshape(-1,3),0);v=np.zeros((560,229,3),np.uint8);v[:]=b;m=(np.abs(s.astype(int)-b).max(2)>45)[:int(H*.58)];xs=np.where(m[:,:int(W*.66)].any(0))[0];g=np.where(np.diff(xs)>W*.012)[0];x0=xs[g[0]+1];e=xs[-1];p=(e-x0)/6.9
    def put(a,y,x,z):
        a=cv2.resize(a,None,fx=z,fy=z,interpolation=cv2.INTER_AREA);v[y:y+a.shape[0],x:x+a.shape[1]]=a
    put(s[int(H*.2):int(H*.82),xs[0]-4:xs[g[0]]+5],38,70,.62)
    for i in range(7):put(s[int(H*.22):int(H*.6),int(x0+i*p-p*.04):int(x0+i*p+p*.98)],140+i*52,66,.72)
    r=cv2.rotate(s[int(H*.6):int(H*.8),x0:e],cv2.ROTATE_90_CLOCKWISE);put(r,145,140,.55)
    cv2.imwrite(O+'law_v_liang.png',v)
