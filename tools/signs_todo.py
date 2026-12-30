# 招牌清單：walk --signs 輸出每面招牌的文字、底色、尺寸與四角世界座標，這裡投影回全程影格，挑最清楚的一格與畫面方框，寫成 data/signs_todo.csv
# 用法：./build/walk --signs out/scratch/signs.tsv && .venv/bin/python tools/signs_todo.py [對照圖.jpg]
import sys,csv,numpy as np,cv2;sys.path.insert(0,'tools')
import geo
from concurrent.futures import ThreadPoolExecutor
cv2.setNumThreads(2)
FR=[k for k in geo.C if isinstance(k,str) and k[:2]=='r:'];CC=np.array([geo.C[k] for k in FR]);W,H=1080,1920
# 自動挑的影格被樹或人擋住時，用肉眼看過的影格
FORCE={'hearing_hongyun':'b_0384x10','phone_jiesheng':'b_0378','green_vert':'b_0384x10','green_small':'b_0384x10','hearing_ad':'b_0384x10','clinic_tongren':'b_0384x10','mori':'a_0162','willmusic':'a_0062','playbunny':'a_0162','korean_red':'a_0162','airspace':'a_0166x05','info_pillar':'b_0363','ms_banner':'b_0363','ms_stone':'b_0363','ms_red_shop':'b_0363','ms_green':'b_0363','ms_red_vert':'b_0399','ms_brown_vert':'b_0399','ms_pink':'b_0363','fruit_market':'b_0322','mbs_red':'b_0322','chen_noodle':'b_0322','dark_red_shop':'b_0322','flower_shop':'b_0341','genmai':'b_0344','light_box':'b_0344','top3c':'b_0332'}
# 看過對照圖、裁切框裡確實看得到這面招牌的
OK=set('''xmas_board xmas_board2 xmas_happy doll_time0 doll_time1 doll_time2 doll_time3 doll_time4 doll_time5 doll_time6 smoking_area dir_r8 dir_r7 dir_mrt bill_xerf bill_rejuran mooi_hair mooi_food kanpai green_tea levis_red levis_red2 la_pasta_side corner_c infini willmusic_w airspace klassic zheli_cafe originals shop_nana bill_daf aopia in_circle xmas_arrow1 xmas_arrow2 xmas_arrow3 xmas_frame r10_poster r10 mall_info_n exit_rule_n exit_notice cafe_pylon cart_side lane_board r10_door r10_n graffiti1 graffiti2 lane_noodle board_red welcome_board shop_cookie_w cookie886 percent east_lease east_black luosifu_neon luosifu luosifu_board star_en star_bridge smoking exit_left exit_mall shuanglian_exit shuanglian_name info_taipei guide_wenchang guide_mid guide_w0 guide_w1 guide_w2 guide_w3 dcsuper white_shop hearing_hongyun clinic_tongren hearing_ad hearing_boshi chen_noodle fruit_market dark_red_shop mbs_red pink_banner beagle_banner beagle_menu_l beagle_menu_r greedy ad_big_a ad_big_b genmai flower_shop light_box exit2_name ms_red_shop ms_red_vert tea_beitou_low food_brown_low top3c'''.split())
def cand(P,n,top=14):
    c=P.mean(0);d=c-CC;L=np.linalg.norm(d,axis=1);cs=-(d@n)/L;ok=np.where((cs>.15)&(L<70))[0];out=[]
    for i in ok:
        uv,z=geo.proj(FR[i],P)
        if np.isnan(uv).any() or (z<.3).any():continue
        x0,y0=uv.min(0);x1,y1=uv.max(0);ar=(x1-x0)*(y1-y0)
        if ar<60:continue
        X0,Y0,X1,Y1=max(x0,0),max(y0,0),min(x1,W),min(y1,H)
        if X1<=X0 or Y1<=Y0:continue
        vis=(X1-X0)*(Y1-Y0)/ar
        if vis<.55:continue
        q=abs(cv2.contourArea(uv.astype(np.float32)));out.append((q*vis**2,i,(X0,Y0,X1,Y1)))
    return sorted(out,reverse=True)[:top]
def loose(b):   # 全程鏡位的俯仰有 1–2 度誤差，方框左右各放寬三成、上下各放寬一個框高（至少 40 px），保證招牌在裡面
    w,h=b[2]-b[0],b[3]-b[1];mx,my=max(20,.3*w),max(40,min(h,.6*w+30));return max(0,b[0]-mx),max(0,b[1]-my),min(W,b[2]+mx),min(H,b[3]+my)
IM={}
def im(i):
    if i not in IM:IM[i]=cv2.imread(geo.img(FR[i]))
    return IM[i]
rows=[l.rstrip('\n').split('\t') for l in open('out/scratch/signs.tsv')];seen={}
def work(r):
    P=np.array([float(x) for x in r[7].split()]).reshape(4,3);n=np.cross(P[1]-P[0],P[3]-P[0]);n/=np.linalg.norm(n)+1e-9;c=cand(P,n);best=None
    if r[0] in FORCE and 'r:'+FORCE[r[0]] in FR:c=[(1e9 if FR[q[1]][2:]==FORCE[r[0]] else q[0],q[1],q[2]) for q in cand(P,n,400)];c=[q for q in c if q[0]==1e9] or c[:14]
    bg=np.array([int(r[3][k:k+2],16) for k in (4,2,0)],float)
    for q,i,b in c:   # 底色相近的優先：排除被樹或人擋住的影格
        a=im(i)[int(b[1]):int(b[3])+1,int(b[0]):int(b[2])+1].reshape(-1,3).astype(float);m=np.median(a,axis=0);nb=bg/np.linalg.norm(bg+1);na=m/np.linalg.norm(m+1);e=np.linalg.norm(nb-na)+abs(np.log((m.mean()+20)/(bg.mean()+20)))*.35;s=np.sqrt(q)*np.exp(-3.5*e)
        if best is None or s>best[0]:best=(s,i,b)
    return best
with ThreadPoolExecutor(3) as ex:B=list(ex.map(work,rows))
out=[];sheet=[]
for r,b in zip(rows,B):
    nm,tx,un,bg,fg,w,h=r[:7];pat='assets/signs/'+nm+'.png'
    if nm in seen and (b is None or (seen[nm][0] or 0)>=b[0]):continue
    row=[nm,tx or '不明',un or ('' if tx else '字看不清'),'#'+bg,'#'+fg,w,h]+([FR[b[1]][2:]]+['%.0f'%v for v in loose(b[2])] +['是' if nm in OK else '否，被擋住或位置是推估'] if b else ['','','','','','影片沒拍到或投影不到，樣子是推估'])
    if nm in seen:out[seen[nm][1]]=row;sheet[seen[nm][1]]=(nm,b)
    else:out.append(row);sheet.append((nm,b))
    seen[nm]=(b[0] if b else 0,len(out)-1 if nm not in seen else seen[nm][1])
with open('data/signs_todo.csv','w',newline='') as f:
    c=csv.writer(f);c.writerow(['名稱','讀到的文字','看不清的部分','底色','字色','寬(m)','高(m)','影格(ref/route)','u0','v0','u1','v1','裁切框看過']);c.writerows(out)
print(len(out),'面，有影格的',sum(1 for x in out if x[7]))
if len(sys.argv)>1:
    T=[]
    for nm,b in sheet:
        t=np.zeros((120,200,3),np.uint8)
        if b:
            x0,y0,x1,y1=loose(b[2]);px=py=0;a=im(b[1]);X0,Y0=int(max(0,x0-px)),int(max(0,y0-py));c=a[Y0:int(y1+py),X0:int(x1+px)].copy();cv2.rectangle(c,(int(x0-X0),int(y0-Y0)),(int(x1-X0),int(y1-Y0)),(0,255,0),max(1,c.shape[1]//150));k=min(200/c.shape[1],104/c.shape[0]);c=cv2.resize(c,None,fx=k,fy=k,interpolation=3);t[16:16+c.shape[0],:c.shape[1]]=c[:104,:200]
        cv2.putText(t,nm+(' '+FR[b[1]][2:] if b else ' -'),(2,11),0,.36,(0,255,255),1);T.append(t)
    while len(T)%12:T.append(T[0]*0)
    cv2.imwrite(sys.argv[1],np.vstack([np.hstack(T[i:i+12]) for i in range(0,len(T),12)]))
