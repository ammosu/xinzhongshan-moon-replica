# 把全程路線招牌的大圖（ref/signs2/gen/，不進 git）切成 assets/signs/*.png：.venv/bin/python tools/cut_signs2.py [對照圖.jpg]
# 模型亂編的小字用鄰近底色塗掉；座標是大圖縮成 0.62 倍時的像素
import cv2,numpy as np,json,csv,sys;sys.path.insert(0,'tools');import sign_sheets2 as ss
R={x['名稱']:x for x in csv.DictReader(open('data/signs_todo.csv'))};Z=.62
SUB={'xmas_arrow1':(560,290,828,386),'xmas_arrow2':(995,272,1310,390),'xmas_arrow3':(84,270,372,390),'board_red':(189,70,404,295),'hearing_boshi':(149,29,238,291),'mbs_red':(46,458,638,547),'shop_nana':(598,606,1279,714),'zheli_cafe':(414,438,772,566),'lane_noodle':(1198,440,1566,562)}
WIPE={'green_tea':[(1074,36,1180,58)],'corner_c':[(1384,148,1504,176)],'genmai':[(1226,519,1362,537)],
 'hearing_boshi':[(149,29,238,44),(151,112,160,206),(198,45,224,152),(198,152,224,204),(152,256,234,292)],'phone_jiesheng':[(29,90,43,235)],'luosifu':[(536,102,632,112)]}
SKIP={'xmas_happy'};O='assets/signs/';T=[]
for k,L in ss.S.items():
    im=cv2.imread(f'ref/signs2/gen/xzs2_sign_{k}.jpeg');f=im.shape[1]/2752;hsv=cv2.cvtColor(im,40);bg=(abs(hsv[...,0].astype(int)-150)<9)&(hsv[...,1]>190)&(hsv[...,2]>190)
    for i,x,y,w,h in json.load(open(f'ref/signs2/{k}.json')):
        n=L[i-1][0]
        if n in SKIP:continue
        for r in WIPE.get(n,[]):   # 逐列用左右兩側的底色補（橫向內插）
            a,b,c,d=[int(v/Z) for v in r];e=6
            if n=='phone_jiesheng':im[b:d,a:c]=np.median(im[int(238/Z):int(248/Z),a+4:c-4].reshape(-1,3),0);continue
            l=np.median(im[b:d,a-e:a],1).astype(np.float32) if n!='hearing_boshi' else None
            if l is None:im[b:d,a:c]=np.median(im[b:d,a:c].reshape(-1,3),0) if r[0]!=151 else np.median(im[b:d,a-3:a+3].reshape(-1,3),0);continue
            q=np.median(im[b:d,c:c+e],1).astype(np.float32);t=np.linspace(0,1,c-a)[None,:,None];im[b:d,a:c]=l[:,None]*(1-t)+q[:,None]*t
        if n in SUB:X0,Y0,X1,Y1=[int(v/Z) for v in SUB[n]]
        else:
            m=28;X0,Y0,X1,Y1=[int(round(v*f)) for v in(x,y,x+w,y+h)];a=max(0,X0-m);b=max(0,Y0-m);fg=~bg[b:Y1+m,a:X1+m];c=np.where(fg.mean(0)>.5)[0];r=np.where(fg.mean(1)>.5)[0];X0,X1,Y0,Y1=a+c[0]+4,a+c[-1]-3,b+r[0]+4,b+r[-1]-3
        s=im[Y0:Y1,X0:X1];q=cv2.dilate(bg[Y0:Y1,X0:X1].astype(np.uint8),np.ones((9,9)))
        if q.any():s=cv2.inpaint(s,q,5,cv2.INPAINT_TELEA)
        W,H=float(R[n]['寬(m)']),float(R[n]['高(m)']);p=min(max(W,H)*(700 if max(W,H)<1.3 else 300 if max(W,H)<3 else 200),max(s.shape[:2])*1.,1100);z=(int(p),max(8,int(p*H/W))) if W>H else (max(8,int(p*W/H)),int(p))
        s=cv2.resize(s,z,interpolation=cv2.INTER_AREA);cv2.imwrite(O+n+'.png',s)
        if n=='r10':cv2.imwrite(O+'r10_n.png',s)
        if n=='levis_red':cv2.imwrite(O+'levis_red2.png',s)
        T.append((n,s))
if len(sys.argv)>1:
    g=[]
    for n,s in T:
        t=np.full((230,460,3),60,np.uint8);k=min(450/s.shape[1],200/s.shape[0]);u=cv2.resize(s,None,fx=k,fy=k);t[26:26+u.shape[0],4:4+u.shape[1]]=u[:204,:456];cv2.putText(t,f'{n} {s.shape[1]}x{s.shape[0]}',(4,18),0,.5,(255,255,255),1);g.append(t)
    while len(g)%5:g.append(g[0]*0)
    cv2.imwrite(sys.argv[1],np.vstack([np.hstack(g[i:i+5]) for i in range(0,len(g),5)]))
