# 招牌：把原片裁圖拼成參考圖，並產生洋紅底空白版面給影像模型填。輸出在 ref/signs/（不進 git）
import cv2,numpy as np,json,sys
sys.path.insert(0,'tools');import geo
B=json.load(open('/tmp/zv/m/sg/best.json'));HI='/tmp/zv/m/sg/hi/'
def quad(id,k,m=.12):  # 依場景裡量好的四角拉正
    q=np.array(B[str(id)]['q']['q']);uv,_=geo.proj(int(k) if str(k)[0]!='a' else k,q);a=np.linalg.norm(q[1]-q[0])/np.linalg.norm(q[3]-q[0]);H=300;W=int(H*a)
    if W>1300:W=1300;H=int(W/a)
    if W<150:W=150;H=int(W/a)
    d=np.float32([[m*W,m*H],[W-m*W,m*H],[W-m*W,H-m*H],[m*W,H-m*H]]);return cv2.warpPerspective(cv2.imread(f'{HI}{k}.png'),cv2.getPerspectiveTransform(np.float32(uv),d),(W,H),flags=cv2.INTER_CUBIC)
def pts(k,p,W,H): # 手點四角拉正
    return cv2.warpPerspective(cv2.imread(f'{HI}{k}.png'),cv2.getPerspectiveTransform(np.float32(p),np.float32([[0,0],[W,0],[W,H],[0,H]])),(W,H),flags=cv2.INTER_CUBIC)
def raw(k,x0,y0,x1,y1,f=5):return cv2.resize(cv2.imread(f'{HI}{k}.png')[y0:y1,x0:x1],None,fx=f,fy=f,interpolation=cv2.INTER_CUBIC)
def refsheet(name,L,W=1800):
    rows=[];cur=[];x=0
    for n,a in L:
        a=cv2.copyMakeBorder(a,44,10,6,6,cv2.BORDER_CONSTANT,value=(255,255,255));cv2.putText(a,str(n),(10,36),0,1.2,(0,0,0),3)
        if x+a.shape[1]>W and cur:rows.append(cur);cur=[];x=0
        cur.append(a);x+=a.shape[1]
    rows.append(cur);o=[]
    for r in rows:
        H=max(a.shape[0] for a in r);p=np.full((H,W,3),255,np.uint8);x=0
        for a in r:
            a=a[:,:W-x];p[:a.shape[0],x:x+a.shape[1]]=a;x+=a.shape[1]
        o.append(p)
    cv2.imwrite(f'ref/signs/{name}_ref.jpg',np.vstack(o),[1,93])
def layout(name,R,W=2752,H=1536): # R: 編號,x,y,w,h
    o=np.zeros((H,W,3),np.uint8);o[:]=(255,0,255)
    for n,x,y,w,h in R:cv2.rectangle(o,(x,y),(x+w,y+h),(215,215,215),-1);cv2.putText(o,str(n),(x+w//2-22,y+h//2+20),0,2,(90,90,90),5)
    cv2.imwrite(f'ref/signs/{name}_layout.png',o);json.dump(R,open(f'ref/signs/{name}.json','w'))
if __name__=='__main__':
    refsheet('A',[(1,quad(323,786)),(2,quad(321,792)),(3,raw(768,255,725,330,825,5)),(4,quad(535,819)),(5,quad(537,768)),(6,raw('a_0376',0,640,50,680,9)),(7,raw('a_0354',555,795,705,850,5))])
    layout('A',[(1,60,60,1500,242),(2,60,370,1500,340),(3,60,780,700,350),(4,1640,60,420,1010),(5,2140,60,420,1010),(6,840,780,720,300),(7,60,1200,1500,270),(8,1640,1160,920,160)])
    refsheet('B',[(1,quad(4105,'a_0334',.02)),(2,quad(4071,'a_0354')),(3,quad(95,1029)),(4,quad(115,1185)),(5,quad(185,1101)),(6,quad(187,1101,.2)),(7,quad(202,1116)),(8,quad(120,1185)),(9,quad(188,1101))])
    layout('B',[(1,60,60,480,800),(2,620,60,535,800),(3,1240,60,1240,800),(4,60,930,1700,328),(5,60,1300,640,212),(6,760,1300,600,212),(7,1840,930,300,313),(8,2200,930,190,297),(9,2450,930,240,272)])
    refsheet('C',[(1,raw('a_0397',0,655,95,740,8)),(2,raw(357,0,445,48,500,8)),(3,quad(3278,348)),(4,raw(357,60,275,125,460,3)),(5,raw(411,0,690,55,840,3)),(6,raw('a_0369',835,280,915,355,5)),(7,raw('a_0369',595,385,665,460,5)),(8,raw('a_0369',345,615,390,665,6)),(9,quad(3162,126)),(10,quad(3169,132))])
    layout('C',[(1,60,60,620,600),(2,740,60,760,620),(3,1560,60,600,600)]+[(4+i,60+(i%4)*560,740+(i//4)*0,500,500) for i in range(4)]+[(8+i,2300,60+i*480,400,400) for i in range(3)])
    # 店面招牌：影片裡看不清楚店名的，16 面虛構店名
    layout('D',[(i+1,60+(i%2)*1340,30+(i//2)*188,1280,160) for i in range(16)])
    # 黑底白色玻璃字、白屋窗上的圖案
    layout('E',[(i+1,60+i*530,60,460,1400) for i in range(4)])
    # 街景對照出來的招牌（ref/signs/sv/，第二輪）
    def sv(n,x0,y0,x1,y1,f=2):
        import glob;a=cv2.imread(glob.glob(f'ref/signs/sv/{n}.*')[0]);return cv2.resize(a[y0:y1,x0:x1],None,fx=f,fy=f,interpolation=cv2.INTER_CUBIC)
    refsheet('F',[(1,sv(7,440,275,525,505,3)),(2,sv(8,395,85,630,400,2)),(3,sv(3,1095,355,1242,460,4)),(4,sv(8,20,430,110,585,3)),(5,sv(5,635,262,955,502,2)),(6,sv(0,965,355,1200,570,3)),(7,sv(10,90,170,730,350,1.3)),(8,sv(10,1280,300,1445,455,3)),(9,sv(15,915,410,1430,560,1.5)),(11,sv(15,1045,190,1260,415,2))])
    layout('F',[(1,60,60,1500,283),(2,60,400,1500,242),(3,60,700,700,343),(4,820,700,330,798),(5,1220,700,620,500),(6,1900,700,640,640),(7,1640,60,1000,160),(8,1640,270,1000,160),(9,1640,480,1000,160),(10,60,1110,700,133),(11,1220,1225,290,290)])
    refsheet('G',[(1,sv(12,180,170,255,345,4)),(2,sv(14,550,0,690,275,2.5)),(3,sv(12,870,90,985,290,3)),(4,sv(12,1155,60,1290,265,3)),(5,sv(14,350,565,525,737,3)),(6,raw(411,0,690,55,840,3)),(7,sv(12,885,430,1015,680,2.5)),(8,sv(13,700,460,850,737,2))])
    layout('G',[(i+1,60+i*335,60,300,780) for i in range(4)]+[(i+5,1400+i*335,60,300,882) for i in range(4)])
