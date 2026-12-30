#pragma once
// 由 R9 開口往東看的街道。1070、1090、1110、1130、1145 五格交會與落地點量得（路面物件誤差約 0.3 m，遠樓只保證方位與仰角）；
// 路面在 x=17 為 −1.55 m，往東以 0.8 ％ 緩降；街道軸向為方位 80.6 度
float sgy(float x){return -1.414f-.008f*x;}
const V SE{.9866f,0,-.163f},SSo{.163f,0,.9866f};   // 沿街往東、垂直街道往南
float kerbN(float x){return -57.01f-.1776f*(x-17.95f);}float kerbS(float x){return -49.33f-.1788f*(x-20);}
void pgon(const vector<V>&p,M m){V n=norm(cross(p[1]-p[0],p[2]-p[0]));for(size_t i=1;i+1<p.size();i++)triangle(vertex(p[0],n,p[0].x,p[0].y),vertex(p[i],n,p[i].x,p[i].y),vertex(p[i+1],n,p[i+1].x,p[i+1].y),m);}
void sline(P2 a,P2 b,float w,M m,float y=.012f){V p{a[0],sgy(a[0])+y,a[1]},q{b[0],sgy(b[0])+y,b[1]},n=norm(cross(q-p,Y))*(w*.5f);face(p-n,q-n,q+n,p+n,m);}
void streetGround(){
 M road(0x6b6e74,.9f,0,0,0,13),slabs=mt(0x86807f,.85f,3,.12f,.5f,.62f,.62f),tile=mt(0xa28d82,.8f,3,.08f,.35f,.62f,.62f),walk=mt(0x76787c,.85f,3,.12f,.45f,.9f,.45f),kerb=mt(0x8f8f8f,.85f,3,.3f),red=mt(0x9c4a48,.8f,16,.60f),yel=mt(0xb99f60,.8f,16,.74f),wht=mt(0xc0c2c2,.8f,16,.76f);
 auto strip=[&](auto fa,auto fb,float ya,float yb,M m){const int N=60;for(int i=0;i<N;i++){float x0=2+258*powf(i/float(N),1.8f),x1=2+258*powf((i+1)/float(N),1.8f);V p{x0,sgy(x0)+ya,fa(x0)},q{x1,sgy(x1)+ya,fa(x1)},r{x1,sgy(x1)+yb,fb(x1)},t{x0,sgy(x0)+yb,fb(x0)};if(cross(q-p,t-p).y<0){swap(p,q);swap(r,t);}quadM(p,q,r,t,m,p.x,-p.z,r.x,-r.z);}};
 auto N_=[](float d){return [d](float x){return kerbN(x)-d;};};auto S_=[](float d){return [d](float x){return kerbS(x)+d;};};
 strip(N_(-.12f),S_(-.12f),0,0,road);strip(N_(1.0f),N_(0),.09f,.09f,slabs);strip(N_(26),N_(1.0f),.095f,.095f,tile);strip(N_(0),N_(-.13f),.09f,.0f,kerb);strip(S_(0),S_(.78f),.09f,.09f,walk);strip(S_(.78f),S_(15),.09f,.09f,mt(0x74777d,.85f,3,.1f,.4f,1.2f,.45f));strip(S_(-.13f),S_(0),0,.09f,kerb);
 for(float x=17.6f;x<60;x+=3){sline({x,kerbN(x)+.30f},{x+3,kerbN(x+3)+.30f},.10f,red);}for(float x=18.5f;x<43;x+=3)sline({x,kerbS(x)-.22f},{x+3,kerbS(x+3)-.22f},.15f,red);
 // 黃框（兩條對角線與框）、停止線、機車格黃線、白色轉彎弧線、30
 const P2 A{29.6f,-58.8f},B{33.65f,-59.5f},C{34.9f,-56.5f},D{30.95f,-55.8f};sline(A,B,.13f,yel);sline(B,C,.16f,yel);sline(C,D,.13f,yel);sline(D,A,.16f,yel);sline(A,C,.10f,yel);sline(B,D,.10f,yel);auto md=[](P2 a,P2 b){return P2{(a[0]+b[0])/2,(a[1]+b[1])/2};};sline(md(A,B),md(B,C),.10f,yel);sline(md(B,C),md(C,D),.10f,yel);sline(md(C,D),md(D,A),.10f,yel);sline(md(D,A),md(A,B),.10f,yel);
 sline({41.4f,-56.86f},{41.8f,-53.3f},.34f,wht);sline({35.5f,-55.95f},{38.6f,-56.5f},.14f,yel);sline({38.6f,-56.5f},{39.1f,-53.3f},.14f,yel);
 {const P2 w[]={{16.6f,-55.6f},{17.4f,-56.1f},{18.6f,-56.30f},{20.0f,-56.18f},{21.3f,-55.80f}};for(int i=0;i<4;i++)sline(w[i],w[i+1],.19f,wht,.014f);}
 {Canvas c(128,96,0xff000000);c.text(14,84,84,"30",0xc8a860,1,1.2f);M m=c.material(.8f,0,0,0,15);Into g(GLASS);auto at=[](float x,float z){return V{x,sgy(x)+.016f,z};};quadUV(at(18.0f,-51.93f),at(17.8f,-50.75f),at(19.95f,-51.1f),at(20.2f,-52.28f),m);}
 // 南側廣場的條紋鋪面
 M st=mt(0x5d6067,.85f,3,.1f);for(int i=0;i<16;i++){float x=20.6f+i*1.02f;bounds({x,sgy(x)+.05f,-47.0f-.17f*(x-20)},{x+.42f,sgy(x)+.097f,-41.0f},st);}
}
// 樹：葉團（橢球面上密布葉枝、內部暗核擋光）
void leafLobe(V c,V r,int n,const vector<int>&p,float s,M core){ball(c,r*.72f,core,14,8);for(int i=0;i<n;i++){V d=rndDir();float q=.62f+.42f*sqrtf(rnd());float lump=vnoise(c+V{d.x*3.1f,d.y*3.1f,d.z*3.1f});if(lump<.40f&&rnd()<.75f)continue;q*=.86f+.30f*lump;put(p[rng()%p.size()],c+V{d.x*r.x*q,d.y*r.y*q,d.z*r.z*q},norm(d+Y*.45f+rndDir()*.5f),s*rnd(.75f,1.3f),rnd(0,TAU),rng());}}
void streetTrees(){
 vector<int> dk,md_,lt;for(int i=0;i<3;i++){dk.push_back(sprigBroad(0x1c2f18,0x2c4524,.13f,.065f,24,.55f,680+i));md_.push_back(sprigBroad(0x3f6430,0x5a8240,.13f,.065f,24,.55f,684+i));lt.push_back(sprigBroad(0x4c6c34,0x648444,.13f,.065f,22,.55f,688+i));}
 M bd=mt(0x453a32,.95f,9,.3f,.25f),br=mt(0x64503f,.95f,9,.35f,.35f),core=mt(0x0d120b,1);Seed sd(6100);
 // 大榕樹：落地 (69,-57.5)，多股樹幹外張，冠頂 10.5 m、寬 9 m，上層受光偏亮、下層暗
 {const float g=sgy(69);const V o{69,g,-57.5f};struct Tk{float dz,dy,r,z1;};for(auto q:{Tk{-3.0f,5.2f,.24f,-.5f},Tk{-2.0f,6.4f,.28f,-.35f},Tk{-.7f,7.4f,.32f,-.1f},Tk{.6f,7.4f,.36f,.15f},Tk{1.6f,6.6f,.32f,.35f},Tk{2.5f,6.0f,.22f,.45f}}){float a=rnd(-.8f,.8f);wire({o+V{a*.5f,0,q.z1},o+V{a*.6f,1.9f,q.z1*1.25f},o+V{a,3.6f,ler(q.z1,q.dz,.45f)},o+V{a*2,q.dy,q.dz}},q.r,q.dz>0?br:bd,6,9,q.r*.4f);}
  for(int k=0;k<9;k++){float z=rnd(-2.6f,2.4f);wire({o+V{rnd(-1,1),3.4f+fabsf(z),z},o+V{rnd(-1.6f,1.6f),5.0f+fabsf(z)*.6f,z*1.3f+rnd(-.4f,.4f)},o+V{rnd(-2,2),7,z*1.6f}},.08f,bd,4,6,.03f);}
  for(auto q:{array<float,6>{0,9.5f,-.3f,3.6f,2.5f,2.7f},{.5f,9.3f,-2.9f,3.2f,2.3f,2.0f},{.4f,9.1f,2.4f,3.0f,2.3f,1.9f}})leafLobe(o+V{q[0],q[1],q[2]},{q[3],q[4],q[5]},900,md_,1.45f,core);
  for(auto q:{array<float,6>{-.6f,7.3f,-3.0f,2.8f,2.0f,1.8f},{-.6f,7.6f,-.2f,3.2f,2.0f,2.6f},{-.4f,7.2f,2.7f,2.8f,2.0f,1.7f},{.8f,6.6f,-1.8f,2.6f,1.6f,2.2f},{.6f,6.4f,2.0f,2.6f,1.6f,1.8f}})leafLobe(o+V{q[0],q[1],q[2]},{q[3],q[4],q[5]},520,dk,1.4f,core);}
 // 北側行道樹：水泥樓東緣之後一整排，暗而連續，枝葉垂到 3 m
 for(auto q:{array<float,6>{80,8.8f,-69.4f,3.6f,3.9f,2.1f},{82,4.9f,-69.0f,3.2f,2.9f,1.7f},{90,9.6f,-71.0f,4.2f,4.3f,2.5f},{92,5.4f,-70.4f,3.6f,3.1f,2.1f},{101,9.8f,-73.0f,4.6f,4.6f,2.9f},{104,5.6f,-72.4f,4.4f,3.2f,2.4f},{114,9.6f,-75.6f,5,5,3.1f},{126,9.2f,-77.9f,5.4f,5.0f,3.2f}})leafLobe({q[0],sgy(q[0])+q[1],q[2]},{q[3],q[4],q[5]},620,dk,1.5f,core);
 for(auto q:{array<float,6>{126,5.6f,-77.2f,5,3.6f,2.6f},{140,6.0f,-80.0f,6,4.2f,3.0f},{168,7.5f,-85.5f,8,5.2f,3.8f},{205,8.5f,-93,9,6,5}})leafLobe({q[0],sgy(q[0])+q[1],q[2]},{q[3],q[4],q[5]},420,lt,1.9f,core);
 for(float x:{80.f,91.f,100.f,113.f,127.f,141.f,168.f}){V o{x,sgy(x),kerbN(x)-1.3f};wire({o,o+V{.1f,2,.1f},o+V{.3f,5,.5f}},.20f,bd,3,8,.13f);}
 // 南側行道樹（榕樹之後）
 for(auto q:{array<float,6>{88,9.2f,-59.4f,4.4f,4.0f,3.2f},{104,8.4f,-62.0f,5,4.4f,3.4f},{128,9.0f,-66.2f,6,5,3.8f},{165,9,-73.0f,8,5.4f,4.4f}})leafLobe({q[0],sgy(q[0])+q[1],q[2]},{q[3],q[4],q[5]},380,dk,1.8f,core);
 for(float x:{88.f,104.f,128.f,165.f}){V o{x,sgy(x),kerbS(x)+1.2f};wire({o,o+V{.1f,3,0},o+V{.2f,6,0}},.24f,bd,3,8,.15f);}
 // 圍籬後的矮樹
 for(auto q:{array<float,6>{56,2.6f,-52.0f,1.8f,1.9f,1.3f},{56,2.9f,-49.6f,1.8f,2.1f,1.6f},{56,2.8f,-47.2f,1.8f,2.0f,1.5f}})leafLobe({q[0],q[1]-1.2f,q[2]},{q[3],q[4],q[5]},260,dk,1.1f,core);
 // 步道邊新栽的細瘦行道樹：淺色樹幹、稀疏細葉、木樁支撐
 vector<int> fine,fin2;for(int i=0;i<3;i++){fine.push_back(droopSprig({0x66753c,0x7d8a50,0x4f6638},.085f,.034f,24,.42f,670+i));fin2.push_back(droopSprig({0x3f5a30,0x587040,0x334a28},.085f,.036f,26,.42f,674+i));}
 M bk=mt(0xa08c78,.9f,9,.1f,.4f),wd=mt(0xb09a80,.8f,3,.4f);
 {const V o{22.3f,sgy(22.3f),-47.85f};auto stem=[&](vector<V> p,float r,int kids){wire(p,r,bk,5,9,r*.55f);V e=p.back(),d=norm(e-p[p.size()-2]);vector<Tip> t;for(int i=0;i<kids;i++)branch(ler(p[p.size()-2],e,rnd(.1f,1.f)),norm(d+rndDir()*.6f),rnd(.8f,1.35f),r*.42f,2,3,.6f,.07f,.12f,bk,t,.66f);for(auto&q:t)for(int j=0;j<4;j++)if(rnd()<.85f)put(fine[rng()%3],q.p+rndDir()*.14f*float(j),norm(q.d+rndDir()*.5f+Y*.2f),rnd(.75f,1.3f),rnd(0,TAU),rng());};
  stem({o+V{0,0,.0f},o+V{.0f,1.5f,.10f},o+V{.05f,2.9f,.13f},o+V{0,4.1f,-.25f},o+V{.1f,5.3f,-.82f}},.060f,6);stem({o+V{.12f,0,.12f},o+V{.1f,1.6f,.22f},o+V{0,3.0f,.25f},o+V{.1f,4.2f,.55f},o+V{0,5.3f,.72f}},.055f,6);stem({o+V{-.12f,0,-.10f},o+V{-.1f,1.7f,-.12f},o+V{0,3.3f,-.45f},o+V{-.1f,4.6f,-1.2f}},.045f,4);stem({o+V{.3f,0,-.05f},o+V{.3f,1.9f,.05f},o+V{.25f,3.8f,.05f},o+V{.2f,5.4f,.1f}},.045f,5);
  rod(o+V{-.35f,0,.75f},o+V{-.02f,2.5f,.1f},.030f,wd,6);rod(o+V{.3f,0,-.75f},o+V{.05f,2.4f,.0f},.030f,wd,6);rod(o+V{-.2f,0,-.85f},o+V{0,2.3f,.0f},.028f,wd,6);}
 for(auto q:{array<float,5>{34.2f,-50.2f,1.45f,3.4f,1},{31.7f,-48.9f,1.35f,3.1f,2},{44.5f,-52.0f,1.7f,3.9f,3}}){const V o{q[0],sgy(q[0]),q[1]};vector<Tip> t;V f=o+V{.05f,2.2f,.0f};wire({o,o+V{.05f,1.2f,.03f},f},.055f,bk,3,8,.045f);for(int i=0;i<6;i++)branch(f+Y*rnd(-.3f,.6f),norm(rndDir()*.75f+Y),q[3]*.62f,.03f,2,3,.6f,.05f,.12f,bk,t,.7f);for(auto&k:t)for(int j=0;j<2;j++)put((q[4]==1?fin2:rnd()<.5f?fin2:fine)[rng()%3],k.p+rndDir()*.18f*float(j),norm(k.d+rndDir()*.5f+Y*.2f),rnd(.9f,1.5f),rnd(0,TAU),rng());cushion(o+Y*.12f,{.75f,.09f,.55f},.7f,mt(0x23261f,1),16);}
 // 樹穴的草叢與路緣
 {vector<int> gt;for(int i=0;i<3;i++)gt.push_back(grassTuft({0x4f7436,0x66863e,0x3a5a2a},.55f,.018f,54,660+i,.22f));for(int i=0;i<230;i++){float x=20.6f+6.2f*rnd(),z=kerbS(x)+1.05f+rnd(-.05f,1.1f);put(gt[i%3],{x,sgy(x)+.1f,z},Y,rnd(.55f,1.15f),rnd(0,TAU),rng());}M kb=mt(0x5b5d60,.85f,3,.3f);for(float x=20.0f;x<27;x+=1)for(float d:{.86f,2.35f}){V a{x,sgy(x)+.1f,kerbS(x)+d},b{x+1,sgy(x+1)+.1f,kerbS(x+1)+d};beam(a+Y*.05f,b+Y*.05f,.12f,.14f,kb,.01f);}}
}
void northShops(){
 // 灰藍山牆屋：西面山牆在 x=43，屋簷 4.8 m、往北升高；下段是淡紫底的彩繪與藍色告示
 const float gx=43;M g=mt(0xa3a9bf,.9f,4,.30f),ed=mt(0x3b2f2a,.85f),dk=mt(0x2a2623,.9f);
 pgon({{gx,-1.9f,-63.7f},{gx,-1.9f,-72},{gx,8.35f,-72},{gx,4.78f,-63.8f}},g);pgon({{gx-.18f,4.72f,-63.4f},{gx-.18f,8.42f,-72},{gx-.18f,8.62f,-72},{gx-.18f,4.92f,-63.4f}},ed);pgon({{gx-.18f,4.92f,-63.4f},{gx-.18f,8.62f,-72},{gx+9,8.62f,-73.5f},{gx+9,4.92f,-64.9f}},mt(0x4a3d36,.85f,5,.25f,.3f,.4f,.2f));
 {Canvas c(420,230,0x9a94a6);auto E=[&](float x,float y,float rx,float ry,int k,float a){c.ellipse(x,y,rx,ry,k,a);};Seed sd(7001);c.fill(0,0,150,230,0xb29aac,.7f);c.fill(150,120,270,110,0xa9b2c0,.8f);for(int i=0;i<60;i++)E(rnd(0,420),rnd(0,230),rnd(10,60),rnd(6,30),pick({0xa79fb0,0xb3adb8,0x9c98aa,0xb7a3b2}),.25f);
  for(float s:{0.f,1.f}){vector<pair<float,float>> p{{40+s*30,220},{62+s*22,130},{110,70},{190,60}};for(size_t i=1;i<p.size();i++)c.line(p[i-1].first,p[i-1].second,p[i].first,p[i].second,4-s*1.5f,0x3a3034);}for(int i=0;i<9;i++)c.line(80+i*14,96-i*4,100+i*17+rnd(-20,20),rnd(10,60),1.6f,0x4a4044);for(int i=0;i<90;i++)E(rnd(150,300),rnd(35,120),rnd(5,14),rnd(4,9),pick({0x4a5a34,0x5f6e3e,0x3a4a2c,0x75804a}),.8f);E(40,150,24,30,0xc56a86,.6f);E(34,190,18,22,0x8a4a66,.6f);
  c.fill(300,150,96,62,0x2a78b8);E(326,178,13,16,0x27406e,1);E(368,178,13,16,0x27406e,1);E(368,180,6,8,0xa04850,1);c.fill(300,150,96,5,0x3f92d0);
  quadUV({gx-.02f,-1.75f,-67.6f},{gx-.02f,-1.75f,-63.72f},{gx-.02f,.98f,-63.72f},{gx-.02f,.98f,-67.6f},c.material(.8f));}
 // 沿街店面：x 往東、z 朝外（南）
 {Local l(F{V{gx,0,-63.75f}+SE*.45f,SE,Y,SSo});M rf=mt(0x94484a,.7f,11,.25f),cr=mt(0xa9a596,.8f,4,.4f),ww=mt(0xb8b4aa,.6f),wd=mt(0x4b4038,.8f),gy_=mt(0x5c5752,.85f,3,.6f),pl=mt(0x9fa4a6,.6f);Seed sd(7003);
  for(int i=0;i<13;i++){float x=.0f+i*.9f;pgon({{x,4.78f,-.5f},{x+.88f,4.78f,-.5f},{x+.88f,4.05f+(i%3)*.02f,.75f},{x,4.05f+(i%3)*.02f,.75f}},mt(pick({0x94484a,0x8d4547,0x9c5250,0xa26560}),.7f,11,.3f));}bounds({0,4.35f,-.6f},{11.8f,4.8f,-.2f},ed);
  bounds({0,.9f,-1.6f},{11.8f,4.4f,-1.2f},mt(0x7f7a6e,.85f,4,.5f));for(float x:{.05f,2.2f,4.5f,6.8f,9.0f,11.6f})bounds({x,.95f,-1.2f},{x+.14f,4.3f,-.05f},ww);for(int i=0;i<4;i++){float x=.5f+i*2.3f;pane(x,2.3f,x+1.6f,3.9f,-1.15f,glassM(.4f,.10f),ww,2,1);bounds({x+.25f,1.5f,-1.1f},{x+.55f,3.8f,-.5f},pick({0x4a4f52,0x6d6a60,0x8c8678}));}
  for(int i=0;i<5;i++){float x=.2f+i*2.1f;pgon({{x,3.95f,-.1f},{x+1.8f,3.95f,-.1f},{x+1.8f,3.45f,.85f},{x,3.55f,.8f}},mt(pick({0x9a978c,0x8a7f70,0xa9a69c}),.8f,4,.6f));}
  bounds({1.6f,1.3f,-.6f},{6.6f,2.25f,.35f},mt(0x4d4844,.85f,4,.6f));for(int i=0;i<24;i++)bounds({1.6f+i*.21f,2.25f,.32f},{1.62f+i*.21f,2.55f,.35f},wd);bounds({0,.75f,-1.4f},{13.5f,1.0f,.9f},gy_);
  for(int i=0;i<9;i++){float x=.6f+i*1.45f;V a{x,1.05f,.9f},b{x+1.5f,1.1f+rnd(-.1f,.1f),.95f},c{x+1.5f,.75f+rnd(-.12f,.1f),1.9f},d{x,.72f+rnd(-.12f,.1f),1.9f};pgon({a,b,c,d},mt(pick({0x8d8a84,0xa39c92,0x7a4a44,0x6b6660,0xb2aea6}),.8f,4,.6f));}
  {Canvas c(80,230,0x2b2a2c);const char*t[]={"台","北","老","舖"};c.fill(0,0,80,6,0xb8b6b0);c.fill(0,0,5,230,0xb8b6b0);c.fill(75,0,5,230,0xb8b6b0);for(int i=0;i<4;i++)c.text(22,72+i*46,36,t[i],0xcfcac0,4);bounds({9.0f,1.15f,.15f},{9.25f,3.15f,1.45f},wd);quadUV({8.98f,1.15f,.15f},{8.98f,1.15f,1.45f},{8.98f,3.15f,1.45f},{8.98f,3.15f,.15f},c.material(.6f));quadUV({9.0f,1.15f,1.47f},{9.6f,1.15f,1.47f},{9.6f,3.15f,1.47f},{9.0f,3.15f,1.47f},c.material(.6f));}
  bounds({0,-2.1f,-1.7f},{13.5f,.8f,-1.2f},mt(0x3f3b38,.9f,3,.7f));for(float x:{.1f,3.6f,7.0f,10.4f,13.2f})bounds({x,-2.1f,-1.2f},{x+.3f,.8f,.1f},gy_);for(int i=0;i<6;i++){float x=.6f+i*1.9f;bounds({x,-2.0f,-.5f},{x+rnd(.8f,1.5f),rnd(-1.2f,.1f),-.1f},mt(pick({0x6e6a66,0x5a4f48,0x7c7f80,0x4a4644}),.85f,3,.7f));}
  for(int i=0;i<5;i++){float x=1.2f+i*.33f;wire({{x,.75f,.2f},{x+.35f,.0f,.35f},{x+1.1f,-.9f,.4f}},.018f,pl,6,5);}pgon({{1.0f,.8f,.15f},{1.9f,.75f,.15f},{2.9f,-1.4f,.35f},{1.7f,-.9f,.3f}},mt(0x8f9294,.6f,4,.5f));
  revolve({4.35f,-1.72f,1.35f},{{.24f,0},{.30f,.75f},{.24f,.8f},{.10f,.82f}},mt(0xc8482c,.6f),20);
  {vector<int> h;for(int i=0;i<2;i++)h.push_back(hedgeSprig({0x35502a,0x4f6c38},.06f,26,.16f,7010+i));for(int i=0;i<90;i++)putL(h[i%2],{rnd(8.5f,16.5f),-1.75f+rnd(0,.9f),rnd(.2f,.9f)},norm(rndDir()+Y),rnd(.9f,1.6f),rnd(0,TAU),rng());}}
 // 老舊灰樓：西面是大片水痕汙斑的水泥、南面米黃框架與深凹的陽台
 {M c1=mt(0x867a6e,.92f,3,.35f),c2=mt(0xaaa692,.85f,4,.45f),c4=mt(0x928e80,.9f,4,.6f),wl_=mt(0xa39a8f,.9f,3,.4f);const float H=14.35f;tb({58,-2,-84},{76,H,-71.4f},c1);tb({58,-2,-72},{58.6f,H,-66.65f},c1);
  {Canvas c(256,176,0xff000000);Seed sd(7100);auto blot=[&](float x,float y,float rx,float ry,int k,float a,int n){for(int i=0;i<n;i++){float t=rnd(0,TAU),q=sqrtf(rnd());float X=x+cosf(t)*q*rx,Y_=y+sinf(t)*q*ry,r=rnd(.06f,.24f)*rx,r2=r*rnd(.5f,1.6f);for(int j=max(0,int(Y_-r2));j<min(176.f,Y_+r2);j++)for(int u=max(0,int(X-r));u<min(256.f,X+r);u++){float e=1-sq((u-X)/r)-sq((j-Y_)/r2);if(e<=0)continue;auto&p=c.pix[j*256+u];float A0=(255-(p>>24))/255.f,A=a*e,A1=A0+(1-A0)*A;V k0=rgb(int(p&0xffffff)),k1=ler(k0,rgb(k),A1>0?A/A1:1);p=u32(color(k1))|(u32((1-A1)*255)<<24);}}};
   blot(110,60,120,46,0x5e544c,.16f,130);blot(120,118,120,22,0x3f3530,.20f,130);blot(60,30,40,30,0x4a4038,.14f,40);blot(165,40,30,60,0x5a5048,.14f,60);for(int i=0;i<60;i++){float x=rnd(0,250);blot(x,rnd(20,120),3,rnd(20,60),pick({0x4a4038,0x9a8d80,0x3c342e}),.10f,18);}c.fill(0,146,216,30,0xa99a8c,1);for(int j=146;j<176;j++)for(int u=0;u<216;u++)c.pix[j*256+u]=(c.pix[j*256+u]&0xffffff)|0x60000000u;blot(110,146,120,3,0x3a302a,.25f,60);blot(228,90,4,90,0xb0a396,.2f,60);
   Into q(DECAL);quadUV({57.94f,4.4f,-84},{57.94f,4.4f,-66.7f},{57.94f,H-.1f,-66.7f},{57.94f,H-.1f,-84},c.material(.92f,0,0,0,15,0xffffff));}
  bounds({57.9f,H-.05f,-84},{58.5f,H+.12f,-66.5f},mt(0x9a9084,.9f));bounds({57.7f,12.1f,-69.5f},{57.95f,12.25f,-66.4f},mt(0x6f6a62,.8f));
  tb({58.3f,14.4f,-82},{64,16.1f,-71.6f},mt(0x9b9189,.9f,3,.4f));bounds({58.1f,16.1f,-82.2f},{64.2f,16.25f,-71.4f},mt(0x7f9a8c,.8f));tb({59,14,-72.3f},{63.5f,16.9f,-68.7f},mt(0xa3978a,.9f,3,.5f));pgon({{58.6f,15.7f,-71.4f},{58.6f,14.6f,-68.6f},{62,14.6f,-68.0f},{62,15.7f,-71}},mt(0x2f6a50,.7f));for(int i=0;i<4;i++)bounds({58.7f,14.5f,-68.3f+i*.45f},{59.4f,14.8f+.1f*(i%2),-68.0f+i*.45f},mt(0x8a8c84,.8f));
  {V a{58,0,-66.6f},b{77.5f,0,-71.3f};Local l(wallF(a,b-a));const float L=len(b-a)*1.25f;bounds({0,-1.9f,-1.4f},{L,H,-1.0f},wl_);for(float x:{0.f,10.0f,L-.35f})bounds({x,-1.9f,-1.05f},{x+.38f,H,.06f},c2);
   for(float y:{H-.45f,10.35f,7.2f,3.95f}){bounds({0,y,-1.05f},{L,y+.32f,.04f},c2);bounds({0,y-.30f,-1.05f},{L,y-.12f,-.08f},c4);}for(int f=0;f<4;f++)for(int k=0;k<2;k++){float x=.6f+k*10.0f,y=(f==3?11.0f:f==2?7.7f:f==1?4.4f:.6f);bounds({x,y,-1.0f},{x+9.2f,y+1.0f,-.10f},mt(f%2?0xa9a68c:0xb5b299,.85f,4,.5f));pane(x+1.0f,y+1.0f,x+7.8f,y+2.55f,-.92f,glassM(.3f,.08f),c4,4,1);wire({{x+rnd(1,4),y+1.0f,-.05f},{x+rnd(4,6),y+1.6f,.05f},{x+rnd(6,8),y+rnd(1.2f,2.3f),0}},.03f,mt(0x6b6a60,.7f),4,5);}}
  M cc=mt(0x8f8784,.9f,3,.55f);tb({84,-3,-84},{88,17.2f,-70.6f},cc);tb({83.9f,-3,-84},{88.1f,1.6f,-70.5f},mt(0x6a6561,.9f,3,.7f));}
 // 藍玻璃塔：西面、內凹槽中的圓柱面、切角面、往東退的白格牆；屋頂高 68.4
 {const float H=68.4f;M bg=mt(0x3fa9d8,.06f,0),bg3=mt(0x5cc0e2,.06f,0),bg2=mt(0x35595c,.08f,0),bk=mt(0x1a4a66,.5f),ln=mt(0x215a78,.4f),wg=mt(0x9aa0a6,.7f,4,.2f);
  auto pn=[&](V a,V b,float y0,float y1,int nx,float fh,const function<M(float,float)>&m){V e=(b-a)*(1.f/nx),n=norm(cross(b-a,Y));for(int i=0;i<nx;i++)for(float y=y0;y<y1-.1f;y+=fh){V p=a+e*(i+.008f)+n*.05f,q=a+e*(i+.992f)+n*.05f;p.y=q.y=y+.16f;float t=min(y+fh,y1)-y-.16f;quadUV(p,q,q+Y*t,p+Y*t,m((i+.5f)/nx,y));}face(a+Y*y0,b+Y*y0,b+Y*y1,a+Y*y1,ln);};
  Seed sd(72);auto sky_=[&](float t,float y){float k=sat((y-34)/34+rnd(-.06f,.06f));return mt(k>.62f?0x66b2e6:k>.35f?0x78c4ea:0x92d4ea,.05f,0);};
  V A{150,0,-140},B{150,0,-109.2f},C{150,0,-99.2f},D{150,0,-93.5f},E{157.4f,0,-90.7f},G{211,0,-100};pn(A,B,18,H,10,2.35f,sky_);pn(C,D,18,H,3,2.35f,sky_);pn(B,C,62.1f,H,4,2.35f,sky_);
  face(B+Y*18,B+V{3,18,0},B+V{3,62.1f,0},B+Y*62.1f,bk);face(C+V{3,18,0},C+Y*18,C+Y*62.1f,C+V{3,62.1f,0},bk);face(B+V{3,18,0},C+V{3,18,0},C+V{3,62.1f,0},B+V{3,62.1f,0},bk);face(B+Y*62.1f,C+Y*62.1f,C+V{3,62.1f,0},B+V{3,62.1f,0},bk);
  const int N=9;for(int i=0;i<N;i++){float a=PI*(i+.6f)/(N+1.2f),b=PI*(i+1.6f)/(N+1.2f);V p{152.4f-sinf(a)*3.6f,0,-104.2f-cosf(a)*4.75f},q{152.4f-sinf(b)*3.6f,0,-104.2f-cosf(b)*4.75f};pn(p,q,18,61.4f,1,2.35f,[&](float,float y){float t=(i+.5f)/N,k=sat((y-30)/40+rnd(-.08f,.08f));return mt(t>.12f&&t<.30f&&y<46?0x5a9aa8:t>.25f&&t<.55f?(k>.5f?0x5aa8e4:0x78c2e8):k>.5f?0x80c6ec:0x9edaea,.05f,0);});}
  pn(D,E,18,H,3,2.35f,[&](float,float y){return y>55?sky_(0,y):(y>50&&y<54&&rnd()<.8f)?mt(0x86aab4,.3f):mt(rnd()<.3f?0x35565a:0x26444a,.45f,0);});{Local l(wallF(E,G-E));tb({0,0,-20},{len(G-E),H-.6f,0},wg);M w1=mt(0x4d5762,.3f),w2=mt(0x67727e,.3f);for(float y=16;y<H-2;y+=2.35f)for(int i=0;i<27;i++)quadUV({i*2+.35f,y,.05f},{i*2+1.65f,y,.05f},{i*2+1.65f,y+1.75f,.05f},{i*2+.35f,y+1.75f,.05f},(i*7+int(y))%5<2?w2:w1);}tb({153.5f,0,-139},{190,H,-101},ln);
  cushion({149.9f,H-3.4f,-104.2f},{.05f,.55f,1.5f},.6f,mt(0xb8a0b0,.6f),16);
  {M rd=mt(0xa2584a,.8f,4,.25f),rb=mt(0x6a4640,.7f);tb({220,0,-105},{240,35.6f,-99.2f},rd);bounds({219.9f,15,-104.8f},{220,31,-100.6f},rb);for(int i=0;i<7;i++)bounds({219.8f,15,-104.6f+i*.58f},{219.9f,31,-104.45f+i*.58f},rd);}}
}
// 街尾：車流、招牌、遠處淺色樓的雜亂色塊
void streetEnd(){
 Seed sd(7300);for(auto q:{array<float,5>{300,-98,20,14,0xc9d2d8},{330,-120,26,22,0xb9c3ca},{310,-84,16,18,0xc6cbd0}})tb({q[0],-6,q[1]-q[3]/2},{q[0]+20,q[2],q[1]+q[3]/2},mt(int(q[4]),.8f,20,.4f));
 for(int i=0;i<90;i++){float x=rnd(150,260),z=-46.6f-(x+8.3f)*tanf(rnd(8.6f,12.6f)*deg),y=sgy(x)+rnd(0,1)*rnd(0,1)*7;box({x,y+.7f,z},{1.2f,rnd(.5f,1.6f),rnd(.6f,2.4f)},mt(pick({0xc4cdd6,0xd4d0c8,0xa8483f,0x4a7aa8,0xc8d8e4,0xd0a03c,0x8a96a0,0xe0dcd8,0x5a6470,0xb8605a}),.6f),.08f);}
 box({140,sgy(140)+1.5f,-76.3f},{5,2.3f,2.1f},mt(0xd9a626,.5f),.2f,2);box({137.4f,sgy(140)+1.9f,-76.3f},{.2f,.9f,1.7f},mt(0x2c3238,.3f),.05f);
}
void southSide(){
 M lav=mt(0xb6bdc8,.65f,4,.22f),jn=mt(0x7c7d88,.8f),wh2=mt(0xc6c3c2,.7f,4,.3f),dk=mt(0x14181a,.25f,11,.1f),bkk=mt(0x17181b,.8f),sp=mt(0x858c8e,.35f,11,.2f),cy=mt(0x5a8c94,.2f,11,.2f),fr=mt(0x55595c,.5f);
 {const float s=1.105f;const V c{-8.28f,2.38f,-46.57f};Local big(F{c*(1-s),X*s,Y*s,Z*s});   // 地面實際較低，整組以 1130 格的鏡位為中心外推
  // 列柱大樓：沿街北面，起點為西側柱東緣（1130、1145、1150、1165 格對到立面座標），x 往西
  {Local l(wallF({24.5f,0,-44.0f},{-.9866f,0,.163f}));auto pier=[&](float x0,float x1,float H){bounds({x0,-1.2f,-1.4f},{x1,H,0},lav);for(float y=.3f;y<H;y+=1.46f)bounds({x0-.01f,y,-.5f},{x1+.01f,y+.03f,.006f},jn);bounds({(x0+x1)*.5f-.02f,2.4f,-.1f},{(x0+x1)*.5f+.02f,H,.006f},jn);};
   pier(-.35f,3.75f,30);pier(-10.9f,-7.0f,30);bounds({-17,-1.2f,-14},{8,-.9f,-1.4f},bkk);bounds({-7.0f,-1.2f,-12},{-.35f,30,-2.2f},wh2);
   // 兩柱之間：入口暗處、褐色弧形招牌、玻璃與灰色窗間牆、斜挑簷、上方細長窗
   bounds({-7.0f,-1.2f,-2.3f},{-.35f,2.6f,-.55f},bkk);{Local q(F{{0,0,.1f},X,Y,Z});bounds({-7.0f,.95f,-.9f},{-.35f,2.15f,-.35f},mt(0x3a3532,.6f,11,.3f));}bounds({-7.f,2.55f,-2.2f},{-.35f,4.1f,-.20f},dk);bounds({-7.f,4.1f,-2.2f},{-.35f,5.6f,-.12f},sp);bounds({-7.f,5.6f,-2.2f},{-.35f,7.1f,-.20f},dk);bounds({-7.f,7.1f,-2.2f},{-.35f,7.9f,-.20f},cy);for(float x:{-5.3f,-3.6f,-1.9f})bounds({x,2.55f,-.3f},{x+.05f,7.9f,-.10f},fr);
   for(float y=7.9f;y<27;y+=2.95f){bounds({-7.0f,y,-2.2f},{-.35f,y+.30f,1.15f},wh2);bounds({-7.0f,y+.3f,-2.3f},{-.35f,y+2.95f,-.12f},wh2);for(float x:{-5.6f,-2.7f})bounds({x,y+.45f,-.2f},{x+.85f,y+2.8f,-.10f},mt(0x5a4c44,.5f));}
   // 東側內凹與小陽台、平板塔
   bounds({-17,4.2f,-12},{-10.9f,19,-.9f},wh2);for(int f=0;f<5;f++){float y=5.0f+f*2.9f;bounds({-16.6f,y+1.15f,-.95f},{-12.2f,y+2.6f,-.80f},bkk);bounds({-16.6f,y,-.9f},{-11.6f,y+1.15f,-.15f},wh2);bounds({-15.8f,y+1.2f,-1.6f},{-15.3f,y+1.8f,-1.2f},mt(0x4a8a78,.6f));}bounds({-17,-1.2f,-12},{-10.9f,4.2f,-2.6f},bkk);
   bounds({-32.5f,-1.2f,-12},{-16.9f,14.6f,.0f},mt(0x959dac,.65f,4,.25f));for(float y=1.0f;y<14.6f;y+=1.45f)bounds({-32.5f,y,-.5f},{-16.88f,y+.04f,.008f},jn);bounds({-31.5f,14.6f,-10},{-17.8f,16.0f,-.7f},mt(0xa8a49c,.8f,4,.3f));
   // 西側柱以西：褐色招牌箱、粉紅燈的店面、白色條紋陽台與轉角（接服飾店）
   bounds({3.75f,-1.2f,-9},{9.5f,24,-2.6f},wh2);bounds({3.75f,-1.2f,-2.7f},{9.3f,1.5f,-2.5f},bkk);bounds({3.5f,1.55f,-.7f},{7.15f,3.15f,.35f},mt(0x3f3431,.6f,11,.2f));bounds({3.75f,1.0f,-2.6f},{9.2f,1.55f,-.1f},mt(0x8d8177,.7f,4,.3f));
   {M pk(0xd870d8,.5f,0,.45f,0,19);bounds({4.6f,-.95f,-2.4f},{5.5f,1.0f,-2.3f},pk);bounds({5.9f,-.3f,-2.4f},{6.2f,.9f,-2.35f},pk);bounds({5.55f,-1.1f,-1.6f},{5.8f,1.2f,-1.4f},wh2);bounds({6.6f,-1.1f,-1.3f},{7.6f,1.5f,-.9f},mt(0x3a2f2c,.7f));bounds({7.7f,-1.1f,-1.2f},{8.9f,1.5f,-.6f},mt(0x2c2c36,.7f));}
   for(int f=0;f<6;f++){float y=4.75f+f*3.0f;for(int k=0;k<9;k++)bounds({4.0f,y+k*.18f,-1.5f},{9.0f,y+k*.18f+.13f,.1f},mt(0xe4e0de,.7f,4,.2f));bounds({4.0f,y-.65f,-2.6f},{9.0f,y,-1.5f},bkk);}
   {vector<int> dkk;for(int i=0;i<3;i++)dkk.push_back(sprigBroad(0x26401c,0x3a5a28,.12f,.06f,24,.5f,720+i));for(int i=0;i<420;i++)putL(dkk[i%3],{rnd(-16.5f,-11.0f),rnd(-1.0f,3.6f),rnd(-1.6f,.1f)},norm(rndDir()+Z),rnd(.8f,1.4f),rnd(0,TAU),rng());}}
 }
 // 藍橘樓：西北角 (94,-54)，北面是沿街的水平樓層（窗帶藍、窗間牆橘白相間），西側轉角是藍框玻璃陽台，屋簷灰板往街尾消失
 {const V B{94,0,-54.0f};Local l(F{B,SE,Y,SSo});M gr=mt(0x7c8088,.8f,4,.25f),org=mt(0xb06a58,.75f,4,.35f),brn=mt(0x7f5b54,.8f,4,.35f),wht=mt(0xb9bcc6,.75f,4,.3f),bl=mt(0x3b5880,.8f,4,.2f),bl2=mt(0x22364f,.8f,4,.3f),bf=mt(0x20465e,.4f,11,.2f),bg=mt(0x1d3a4c,.25f,11,.2f);
  bounds({0,-3,.5f},{66,23.3f,14},mt(0x7f828a,.8f));struct Sp{float y0,y1,a,b;};int f=0;for(auto q:{Sp{19.98f,21.8f,19,49},Sp{15.46f,17.5f,20,31},Sp{11.05f,12.94f,13,33},Sp{6.6f,8.45f,10,30},Sp{2.1f,4.0f,12,30}}){bounds({0,q.y0,-.15f},{q.a,q.y1,.6f},f==0?wht:brn);bounds({q.a,q.y0,-.15f},{q.b,q.y1,.6f},org);bounds({q.b,q.y0,-.15f},{66,q.y1,.6f},wht);bounds({0,q.y0-.12f,-.35f},{66,q.y0,.5f},gr);
   bounds({0,q.y0-2.45f,.2f},{66,q.y0-.1f,.55f},bl2);for(float x=.3f;x<66;x+=1.35f)bounds({x,q.y0-2.45f,-.12f},{x+.22f,q.y0-.1f,.25f},bl);f++;}
  bounds({0,21.8f,-.3f},{68,23.4f,.6f},gr);pgon({{-18,23.2f,-1.0f},{72,23.2f,-1.0f},{72,26.1f,-1.6f},{-18,26.1f,-1.6f}},gr);pgon({{-18,26.1f,-1.6f},{72,26.1f,-1.6f},{72,28.9f,5},{-18,28.9f,5}},mt(0x757a82,.8f));pgon({{-18,25.5f,-1.55f},{-18,26.1f,-1.6f},{-18,28.9f,5},{-18,28.3f,5}},gr);pgon({{-17.9f,23.2f,-1.0f},{-17.9f,25.6f,-1.5f},{-17.9f,28.3f,5},{-17.9f,23.2f,5}},mt(0x4a4e55,.9f));
  // 西面陽台（t 往南）
  bounds({-.1f,-3,3.3f},{0,23.4f,12},lav);bounds({-.15f,21.8f,-.3f},{.5f,23.4f,3.3f},gr);bounds({1.6f,-3,.1f},{1.8f,21.8f,3.3f},wht);bounds({1.5f,-3,1.4f},{1.6f,21.8f,2.6f},mt(0xd0ccc8,.7f));for(auto q:{Sp{20.0f,21.8f,0,0},Sp{15.5f,17.5f,0,0},Sp{11.0f,12.95f,0,0},Sp{6.5f,8.45f,0,0}}){bounds({-.2f,q.y0,-.2f},{.05f,q.y1,3.25f},bg);bounds({-.25f,q.y0-.18f,-.25f},{1.7f,q.y0+.05f,3.3f},bf);bounds({-.25f,q.y1-.08f,-.25f},{.1f,q.y1+.06f,3.3f},bf);bounds({.6f,q.y0+.0f,1.3f},{1.4f,q.y0+3.0f,1.6f},mt(0x3a4048,.8f));}for(float t:{-.2f,1.55f,2.7f,3.1f})bounds({-.22f,-3,t},{-.02f,21.8f,t+.16f},bf);
 }
 // 米色高樓：西北角約 (170,-66)，頂部有方孔冠帶，層高 4.97 m、窗距 4.5 m
 {Local l(F{V{170,0,-66.97f}+SSo*1.1f,SE,Y,SSo});const float H=64.5f;M cr=mt(0xa99e93,.85f,4,.35f),cn=mt(0x9b8f84,.85f,4,.3f),ns=mt(0x8f8c86,.85f,4,.45f),gn=mt(0x55666e,.25f,11,.1f),sk=mt(0xe2e6ee,.9f,0),dkk=mt(0x55534e,.8f);
  tb({0,-6,0},{40,H-1.1f,24},cr);bounds({.0f,-6,-.06f},{40,52,0},ns);for(int k=0;k<22;k++)bounds({39.8f,8.f+k*2.485f,-.45f},{40.6f,9.0f+k*2.485f,.1f},ns);for(int k=0;k<9;k++)for(int i=0;i<5;i++)bounds({3.f+i*7.6f,9.f+k*4.97f,-.10f},{5.2f+i*7.6f,10.8f+k*4.97f,-.05f},dkk);
  for(float y:{H-1.1f,58.6f,51.4f}){float h=y>60?1.1f:y>55?1.0f:2.2f;bounds({-1.2f,y,-1.1f},{40.5f,y+h*.45f,24.5f},cn);bounds({-.7f,y+h*.45f,-.7f},{40.3f,y+h,24.3f},cr);}for(float y:{33.f,20.f})bounds({-.3f,y,-.3f},{40,y+.5f,24},cn);
  for(int i=0;i<5;i++)bounds({-.72f,60.2f,1.7f+i*4.6f},{-.6f,62.4f,4.9f+i*4.6f},sk);
  for(int k=0;k<12;k++)for(int i=0;i<5;i++){float t=1.8f+i*4.5f,y=54.9f-k*4.97f;bounds({-.03f,y-.12f,t-.12f},{.02f,y+1.95f,t+3.15f},cn);bounds({-.05f,y,t},{-.02f,y+1.8f,t+3.0f},gn);bounds({-.08f,y,t+1.45f},{-.04f,y+1.8f,t+1.55f},cn);bounds({-.25f,y-.3f,t-.2f},{.0f,y-.1f,t+3.2f},cn);}}
 // 工地圍籬：左高右低、白色接縫，右下有海浪圖樣
 {M hb=mt(0x8fbccf,.6f,4,.25f),hj=mt(0xc4ccd0,.5f);const float x=51.5f,g=sgy(x);auto pan=[&](float z0,float z1,float y1){for(float z=z0;z<z1-.01f;z+=.86f){float e=min(z+.84f,z1);bounds({x-.02f,g,z},{x+.03f,y1,e},hb);bounds({x-.05f,g,e},{x+.02f,y1+.04f,e+.05f},hj);}};pan(-54.4f,-51.95f,.40f);pan(-51.95f,-46.1f,-.38f);
  Canvas c(256,52,0x3f8fc4);Seed sd(7400);for(int k=0;k<5;k++){int col=pick({0x8fd0ea,0xd8eef6,0x2a6aa8,0x5ab4dc});for(int i=0;i<256;i++){float y=10+k*9+5*sinf(i*.05f+k*1.7f)+3*sinf(i*.13f+k);c.fill(i,int(y),1,4,col,.8f);}}c.fill(0,46,256,6,0x4a8a48);quadUV({x-.06f,g+.02f,-49.4f},{x-.06f,g+.02f,-46.1f},{x-.06f,-1.25f,-46.1f},{x-.06f,-1.25f,-49.4f},c.material(.6f));for(auto q:{array<float,2>{-53.9f,1.7f},{-47.7f,1.55f}})bounds({x+.5f,g,q[0]-.09f},{x+.7f,q[1],q[0]+.09f},mt(0xb4bac0,.6f));}
 tb({40,-2,-36},{70,20,-20},mt(0xa9a7a3,.85f,5,1.2f,1.0f,.2f,.05f));
}
void streetProps(){
 // 路燈：桿在北側人行道，燈臂垂直街道伸向路面
 {M g=mt(0x8b9196,.5f,11,.1f);for(auto q:{array<float,4>{33.9f,-60.85f,5.95f,7.04f},{72.4f,-67.3f,5.1f,6.17f}}){V o{q[0],sgy(q[0]),q[1]},t{q[0],q[2],q[1]};rod(o,t,.085f,g,10,.055f);wire({t,t+V{0,.45f,.18f}+SSo*.05f,t+Y*.85f+SSo*.75f,V{q[0],q[3],q[1]}+SSo*2.0f},.048f,g,6,8);Local l(F{V{q[0],q[3],q[1]}+SSo*2.55f,SE,Y,SSo});cushion(O,{.13f,.055f,.55f},.6f,g,16);box(V{0,-q[3]+sgy(q[0])+.35f,-2.55f},{.26f,.6f,.26f},g,.02f);}}
 // 盆栽：白盆、兩座深灰大盆、遠處小盆；石球
 vector<int> bs,yl;for(int i=0;i<3;i++){bs.push_back(hedgeSprig({0x304a26,0x466636},.05f,34,.13f,690+i));yl.push_back(hedgeSprig({0x6d8a34,0x86a044},.055f,26,.16f,696+i));}Seed sd(695);
 auto pot=[&](float x,float z,float r,float h,int col,float fr,float fh,const vector<int>&lv,int n){V o{x,sgy(x)+.09f,z};revolve(o,{{0,0},{r*.72f,0},{r*.9f,h*.5f},{r,h},{r*.90f,h},{r*.86f,h*.92f},{0,h*.90f}},mt(col,.75f,3,.1f),26);V c=o+Y*(h+fh*.42f);ball(c,{fr*.86f,fh*.5f,fr*.86f},mt(0x141b0d,1),16,10);for(int i=0;i<n;i++){V d=rndDir();if(d.y<-.55f)continue;put(lv[rng()%3],c+V{d.x*fr*.92f,d.y*fh*.55f,d.z*fr*.92f},norm(d+Y*.35f+rndDir()*.3f),rnd(.8f,1.3f),rnd(0,TAU),rng());}};
 pot(18.9f,-58.85f,.29f,.66f,0xa3a19a,.25f,.46f,yl,150);pot(23.1f,-59.25f,.44f,.66f,0x4b4e4f,.60f,.92f,bs,520);pot(26.1f,-59.6f,.42f,.66f,0x4b4e4f,.58f,.92f,bs,480);pot(39.2f,-63.7f,.26f,.35f,0x55534f,.34f,.62f,bs,160);pot(36.3f,-62.7f,.22f,.3f,0x3a3a3c,.2f,.3f,bs,60);
 ball({16.95f,sgy(17)+.36f,-58.45f},{.33f,.33f,.33f},mt(0xb6b4ae,.85f,3,.2f),22,16);for(int i=0;i<2;i++)ball({14.2f+i*2.2f,sgy(15)+.13f,-58.9f-i*.2f},{.30f,.10f,.22f},mt(0x8a8a4a,.9f),12,6);
 // 路口監視器桿：褐色高樓西南角前，桿腳 (9.3,-60.0)
 {M gm=mt(0xa9adb0,.5f,11,.15f),wb=mt(0xc9cbcb,.6f),dk=mt(0x2c2e30,.5f);const V o{9.3f,sgy(9.3f)+.1f,-60.0f};Local l(F{o,{.76f,0,.65f},Y,{-.65f,0,.76f}});const float b=-o.y;auto y=[&](float v){return v+b;};rod(O,{-.02f,y(2.2f),0},.055f,gm,10,.045f);wire({{-.02f,y(2.2f),0},{-.06f,y(2.62f),0},{-.15f,y(2.95f),0},{-.40f,y(3.24f),0},{-.72f,y(3.34f),0}},.035f,gm,6,8);cushion({-.82f,y(3.33f),0},{.17f,.04f,.08f},.6f,wb,14);
  box({-.27f,y(1.66f),.12f},{.25f,.42f,.20f},wb,.02f);box({.09f,y(1.70f),.12f},{.11f,.46f,.16f},wb,.02f);box({.02f,y(1.26f),.14f},{.36f,.20f,.14f},wb,.02f);box({-.20f,y(2.10f),.16f},{.30f,.11f,.13f},wb,.03f);box({-.10f,y(2.0f),.12f},{.18f,.05f,.2f},dk,.01f);{Local q(tilt(90,{.06f,y(2.21f),-.03f}));revolve(O,{{0,-.012f},{.15f,-.012f},{.15f,.012f},{0,.012f}},mt(0x8f9498,.5f),20);}
  for(int i=0;i<3;i++)rod({-.05f,y(1.2f-i*.35f),.05f},{.06f,y(1.17f-i*.35f),.05f},.012f,dk,5);}
 // 黃黑警示桿、黑色ㄇ形欄、紅燈
 {V o{20.6f,sgy(20.6f)+.09f,-44.75f};for(int i=0;i<8;i++)rod(o+Y*(i*.17f),o+Y*(i*.17f+.17f),.055f,mt(i%2?0x24221f:0xc9a02c,.6f),10);rod(o+Y*1.36f,o+Y*2.55f,.05f,mt(0xb9bcc0,.6f),10);wire({{20.2f,sgy(20)+.09f,-46.7f},{20.2f,sgy(20)+.45f,-46.66f},{20.25f,sgy(20)+.52f,-46.5f},{20.4f,sgy(20)+.52f,-45.6f},{20.45f,sgy(20)+.45f,-45.45f},{20.45f,sgy(20)+.09f,-45.42f}},.032f,mt(0x1c1d20,.5f),5,8);}
 {V o{70,sgy(70),kerbN(70)-.35f};rod(o,o+Y*3.6f,.06f,mt(0x55595c,.6f),8);bounds(o+V{-.12f,3.2f,.05f},o+V{.12f,3.6f,1.1f},mt(0x202326,.7f));sphere(o+V{-.16f,3.4f,.25f},.13f,M(0xff3038,.5f,0,2.2f,0,19),12);}
 // 停放的汽車與機車
 for(auto q:{array<float,3>{78,.9f,0},{85,.9f,1},{93,.9f,0},{102,.9f,2},{112,1.f,1}}){Local l(F{{q[0],sgy(q[0]),kerbN(q[0])+q[1]+.35f},SE,Y,SSo});M b=mt(q[2]==0?0x16181b:q[2]==1?0x9a9ea2:0x4b5258,.3f,11,.05f);box({0,.62f,0},{4.2f,.62f,1.7f},b,.18f,3);box({.1f,1.12f,0},{2.4f,.55f,1.45f},mt(0x0f1214,.15f),.18f,3);for(float x:{-1.3f,1.3f})for(float z:{-.75f,.75f})ball({x,.32f,z},{.32f,.32f,.12f},mt(0x101112,.8f),14,8);box({-2.05f,.72f,.55f},{.1f,.14f,.3f},mt(0xc8c8c4,.3f),.02f);box({-2.05f,.72f,-.55f},{.1f,.14f,.3f},mt(0xc8c8c4,.3f),.02f);}
 {Seed s2(7500);for(int i=0;i<9;i++){float x=57.2f+i*.72f;Local l(yaw(80+rnd(-9,9),{x,sgy(x)+.05f,kerbS(x)-1.1f+rnd(-.2f,.2f)}));M b=mt(pick({0x1b1d20,0x2a2c30,0x5a5f64,0x3a3436,0x74797c}),.35f,11,.1f),t=mt(0x111213,.8f),c=mt(0x8f9498,.3f);for(float z:{-.58f,.58f})ball({z,.24f,0},{.25f,.25f,.06f},t,14,8);cushion({-.25f,.60f,0},{.48f,.17f,.15f},.6f,b,14);cushion({-.2f,.78f,0},{.38f,.06f,.13f},.6f,t,14);cushion({.48f,.66f,0},{.10f,.34f,.19f},.7f,b,14);rod({.42f,1.02f,-.32f},{.42f,1.02f,.32f},.02f,t,6);for(float z:{-.36f,.36f}){rod({.42f,1.02f,z*.8f},{.38f,1.22f,z},.008f,c,4);cushion({.38f,1.25f,z},{.02f,.06f,.08f},.8f,c,10);}}}
 sphere({60.5f,-.95f,-57.9f},.10f,M(0xff2a34,.5f,0,1.2f,0,19),10);
}
void eastStreet(){streetGround();northShops();streetEnd();southSide();streetTrees();streetProps();}
