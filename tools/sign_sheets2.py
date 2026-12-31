# 全程路線招牌的參考圖與洋紅底版面（給影像模型）：.venv/bin/python tools/sign_sheets2.py；輸出 ref/signs2/（不進 git）
# 每面：名稱、取樣來源（清單裡的名稱）、在裁切框內的範圍（0–1，避開路人與電話）
import csv,cv2,json,os,numpy as np
S={'H':[('smoking_area','smoking_area',.2,.35,.95,.7),('dir_r8','dir_r8',.2,.05,1,.45),('dir_r7','dir_r7',.2,0,.97,.5),('mooi_hair','mooi_hair',0,.1,1,.7),('mooi_food','mooi_food',.2,.1,.95,.55),('kanpai','kanpai',.1,.40,.95,.74),('green_tea','green_tea',.2,.33,.88,.75),('xmas_happy','xmas_happy',.1,.3,1,.8),('xmas_arrow1','xmas_arrow1',.05,.25,1,.65),('xmas_arrow2','xmas_arrow2',.1,.33,.85,.6),('xmas_arrow3','xmas_arrow3',.15,.33,.85,.65),('levis_red','levis_red',0,.3,.8,.75)],
 'I':[('corner_c','corner_c',.15,.2,.65,.65),('infini','infini',0,.3,1,1),('willmusic_w','willmusic_w',.3,0,.85,.45),('klassic','klassic',.1,.38,.95,.72),('zheli_cafe','zheli_cafe',.35,.3,1,.75),('shop_nana','shop_nana',.1,.7,.9,1),('aopia','aopia',.1,.3,.85,.68),('in_circle','in_circle',.2,0,1,.5),('r10','r10',.1,.1,.85,.75),('cafe_pylon','cafe_pylon',0,0,1,1),('lane_noodle','lane_noodle',.1,.5,1,1),('board_red','board_red',.05,.2,.95,.72),('cookie886','cookie886',0,.35,1,.85)],
 'J':[('luosifu','luosifu_neon',.28,.05,.88,.55),('luosifu_neon','luosifu_neon',.4,.7,1,1),('mbs_red','fruit_market',.15,.1,.85,.45),('chen_noodle','chen_noodle',.2,.62,.95,1),('fruit_market','fruit_market',.1,.6,.9,.92),('genmai','genmai',.15,.35,.7,.72),('flower_shop','flower_shop',.2,.35,.95,.72),('hearing_hongyun','hearing_hongyun',.27,.18,.96,.42),('clinic_tongren','clinic_tongren',.4,.18,.9,.45),('hearing_boshi','hearing_boshi',.6,0,1,.62),('phone_jiesheng','clinic_tongren',.84,.2,.95,.85),('shoe_repair','clinic_tongren',.7,.8,.82,1),('greedy','greedy',0,.8,1,1),('top3c','top3c',.1,.72,.95,1)]}
R={x['名稱']:x for x in csv.DictReader(open('data/signs_todo.csv'))}
def crop(n,a,b,c,d):
    x=R[n];im=cv2.imread('ref/route/'+x['影格(ref/route)']+'.jpg');u0,v0,u1,v1=[float(x[k]) for k in('u0','v0','u1','v1')];w,h=u1-u0,v1-v0
    q=im[int(v0+b*h):int(v0+d*h),int(u0+a*w):int(u0+c*w)];k=min(560/q.shape[1],340/q.shape[0]);return cv2.resize(q,None,fx=k,fy=k,interpolation=cv2.INTER_CUBIC)
def pack(A,W=2752,H=1536,g=44):   # 依長寬比排成一列列，找出放得下的最大比例
    best=None
    for s in np.linspace(1,.2,120):
        B=[]
        for n,a in A:
            h=430*s*min(1.6,max(.62,a**-.42)) if a>1 else 640*s*min(1.25,max(.8,a**-.2));B.append((n,a*h,h))
        B.sort(key=lambda t:-t[2]);x=y=g;rh=0;o=[];ok=True
        for n,w,h in B:
            if x+w+g>W:x=g;y+=rh+g;rh=0
            if w+2*g>W:ok=False
            o.append((n,int(x),int(y),int(w),int(h)));x+=w+g;rh=max(rh,h)
        if ok and y+rh+g<=H:return o
if __name__=='__main__':
    os.makedirs('ref/signs2/gen',exist_ok=True)
    for k,L in S.items():
        T=[]
        for i,(n,s,*r) in enumerate(L):
            q=crop(s,*r);t=np.full((390,570,3),255,np.uint8);t[44:44+q.shape[0],4:4+q.shape[1]]=q[:340,:560];cv2.putText(t,str(i+1),(8,36),0,1.2,(0,0,0),3);T.append(t)
        while len(T)%4:T.append(np.full_like(T[0],255))
        if k=='J':p=np.array([[350,70],[456,46],[456,74],[350,93]]);cv2.fillPoly(T[7],[p],T[7][95:100,335:340].reshape(-1,3).mean(0).tolist())   # 遮掉電話
        cv2.imwrite(f'ref/signs2/{k}_ref.jpg',np.vstack([np.hstack(T[i:i+4]) for i in range(0,len(T),4)]),[1,93])
        P=pack([(i+1,float(R[n]['寬(m)'])/float(R[n]['高(m)'])) for i,(n,*_) in enumerate(L)]);o=np.zeros((1536,2752,3),np.uint8);o[:]=(255,0,255)
        for n,x,y,w,h in P:cv2.rectangle(o,(x,y),(x+w,y+h),(215,215,215),-1);cv2.putText(o,str(n),(x+w//2-22,y+h//2+20),0,min(2,h/70),(90,90,90),4)
        cv2.imwrite(f'ref/signs2/{k}_layout.png',o);json.dump(P,open(f'ref/signs2/{k}.json','w'));print(k,len(L))
