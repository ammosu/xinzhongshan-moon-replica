#pragma once
// 樓房：左側老屋與公寓、右側褐色高樓、灰白樓、東側街景。立面位置與開窗由校正立面圖量得
V LA{-18.16f,0,-18.2f},LB{-19.6f,0,-36.66f};   // 老屋東面（270、340、400 三格的窗角一致到數公分）
const V SA{-20.45f,0,-41.0f},SB{-23.94f,0,-60.96f}; // 公寓臨街面
const V GA{-26.9f,0,-71.5f},GB_{-29.5f,0,-86.5f};   // 綠窗樓臨街面
void sill(float x0,float x1,float y,float d,float h,M m){bounds({x0,y-h/2,0},{x1,y+h/2,d},m);}
void oldHouse(){
 Local l(wallF(LA,LB-LA));M w=mt(0xc5cfd9,.9f,4,.13f,1.31f),tr=mt(0xfbf9f7,.85f,4,.45f),gr=mt(0x9d9a93,.9f,4,.8f),cp=mt(0xffffff,.9f,4,.7f),dk=mt(0x26282a,.8f),fr=mt(0xe4dcdc,.6f),roof=mt(0x4d4a46,.9f,14),cu=mt(0xe6e4dc,.6f),rev=mt(0xd9c4c6,.85f);mats[w.id].col=V{1.47f,1.46f,1.40f};/* 白漆牆全在陰影裡，實測亮度需要的反照率（乘總倍率後約 .97） */
 const float x0=4.38f,x1=17.30f,yb=-1.6f;vector<Op> op;struct Wn{float x,y0,w,y1;int k;};const Wn wn[]={{5.42f,2.69f,.62f,4.30f,1},{8.07f,2.62f,.62f,4.30f,1},{12.44f,2.53f,.56f,4.17f,1},{14.46f,2.46f,.56f,4.15f,1},{9.52f,5.42f,.52f,6.90f,0},{7.30f,-.30f,.58f,1.38f,2},{9.58f,-.34f,.60f,1.34f,2},{12.43f,-.38f,.60f,1.30f,2},{14.52f,-.36f,.55f,1.25f,2}};
 for(auto&q:wn)op.push_back({q.x,q.y0,q.x+q.w,q.y1});op.push_back({4.40f,-1.6f,5.95f,1.38f});
 holed(x0,yb,x1,5.15f,.26f,op,w);vector<P2> gb={{4.38f,6.22f},{9.40f,8.38f},{9.46f,8.66f},{10.24f,8.86f},{11.08f,8.40f},{17.36f,5.19f}};
 auto gy_=[&](float x){return lut(gb,x);};for(float x=x0;x<x1-.01f;x+=.13f){float e=min(x1,x+.13f);auto strip=[&](float a,float b,float c){face({x,a,0},{e,a,0},{e,b,0},{x,c,0},w);};if(e>9.53f&&x<10.03f){strip(5.15f,5.42f,5.42f);strip(6.9f,gy_(e),gy_(x));}else strip(5.15f,gy_(e),gy_(x));}
 // 山牆壓頂：寬板、底下深色陰影槽與細線腳
 for(size_t i=0;i+1<gb.size();i++){if(i==1)continue;V a{gb[i][0],gb[i][1],-.05f},b{gb[i+1][0],gb[i+1][1],-.05f};beam(a+V{0,.02f,0},b+V{0,.02f,0},.30f,.44f,cp,.004f,Z);beam(a+V{0,-.27f,.03f},b+V{0,-.27f,.03f},.12f,.30f,dk,.002f,Z);beam(a+V{0,-.37f,.0f},b+V{0,-.37f,.0f},.07f,.18f,tr,.002f,Z);}
 bounds({9.40f,8.2f,-.25f},{9.52f,8.85f,.17f},cp);rod({9.46f,8.9f,0},{10.1f,9.75f,0},.018f,dk,5);rod({10.1f,9.75f,0},{11.4f,8.35f,0},.018f,dk,5);
 bounds({4.30f,-1.6f,-.2f},{4.92f,6.1f,.06f},tr);
 face({4.38f,6.1f,-.3f},{10.24f,8.7f,-.3f},{10.24f,8.7f,-24},{4.38f,6.1f,-24},roof);face({10.24f,8.7f,-.3f},{17.36f,5.05f,-.3f},{17.36f,5.05f,-24},{10.24f,8.7f,-24},roof);tb({4.38f,yb,-24},{4.7f,6.1f,-.3f},w);tb({17.0f,yb,-24},{17.30f,5.0f,-.26f},w);bounds({4.6f,yb,-24},{17.1f,yb+6.4f,-1.2f},dk);
 int k=0;for(auto&q:wn){float a=q.x,b=q.x+q.w,c=q.y0,d=q.y1;M gl=glassM(.25f,.08f);pane(a,c,b,d,-.20f,gl,q.k==0?fr:dk,q.k==0?1:2,q.k==2?3:q.k==1?2:1,.045f);for(float x:{a,b-.012f})bounds({x,c,-.2f},{x+.012f,d,-.002f},rev);sill(a-.12f,b+.14f,c-.07f,.11f,.09f,tr);
  sill(a-.22f,b+.24f,d+(q.k==2?.10f:.42f),.17f,.08f,tr);sill(a-.17f,b+.19f,d+(q.k==2?.03f:.35f),.10f,.07f,tr);
  Seed sd(100+k);if(q.k&&loadArt("win"+to_string(k<4?k+1:k)).w){Canvas t(1,1);t.art("win"+to_string(k<4?k+1:k),1,2);M tm=t.material(.7f,0,0,0,15);Into g(GLASS);float x0=a+.05f,x1=b-.05f,y0=c+.05f,y1=d-.05f;quadUV({x0,y0,-.10f},{x1,y0,-.10f},{x1,y1,-.10f},{x0,y1,-.10f},tm);}else if(q.k==1){vector<V> p;float cx=(a+b)/2,cy=ler(c,d,.60f);for(int j=0;j<=26;j++){float t=j/26.f;p.push_back({cx+sinf(t*9+k)*.14f*(1-.3f*t),ler(c+.05f,d-.15f,t),-.13f});}tube(p,.010f,cu,5);for(int i=0;i<4;i++){float ox=rnd(-.12f,.12f),oy=rnd(-.55f,.55f),r=rnd(.06f,.13f);vector<V> z;for(int j=0;j<16;j++){float t=j*.5f;z.push_back({cx+ox+cosf(t)*r*(1-j/20.f),cy+oy+sinf(t)*r*(1-j/20.f),-.13f});}tube(z,.010f,cu,5);}}
  else if(q.k==2){Canvas t(64,190,0xff000000);t.fx.bold=.05f;const char*sg[]={"大人","小日子","咖啡","甜點"};string u=sg[k%4];int n=u.size()/3;for(int i=0;i<n;i++)t.text(4,58+i*62,54,u.substr(i*3,3),0xe4e4de,3);M tm=t.material(.7f,0,0,0,15);Into g(GLASS);quadUV({a+.08f,c+.10f,-.10f},{b-.08f,c+.10f,-.10f},{b-.08f,d-.06f,-.10f},{a+.08f,d-.06f,-.10f},tm);}k++;}
 // 牆上電線、洩水管、投光燈
 M wr=mt(0x5b5a5c,.8f),wk=mt(0x3b3a3a,.8f),pp=mt(0xc9ccd0,.6f,11,.3f);wire({{4.9f,6.0f,.03f},{8,5.55f,.03f},{12,5.35f,.03f},{15.4f,5.3f,.03f}},.009f,wr,8,5);wire({{4.9f,4.95f,.03f},{8.6f,4.75f,.03f},{13,4.72f,.03f},{17,4.6f,.03f}},.009f,wr,8,5);wire({{4.9f,3.55f,.03f},{7.9f,3.5f,.03f},{8.8f,3.45f,.03f},{12.3f,3.35f,.03f}},.008f,wr,8,5);wire({{6.4f,1.62f,.05f},{10,1.58f,.05f},{14,1.55f,.05f},{17.2f,1.50f,.05f}},.012f,wr,8,5);
 rod({17.28f,-1.4f,.16f},{17.28f,4.6f,.16f},.065f,pp,12);wire({{17.28f,4.5f,.16f},{17.28f,4.72f,.16f},{17.0f,5.0f,.16f},{16.3f,5.42f,.12f}},.062f,pp,5,10);
 for(P2 q:{P2{5.0f,5.05f},{6.0f,1.75f},{11.1f,3.95f},{11.2f,1.95f}}){bounds({q[0]-.05f,q[1]-.03f,0},{q[0]+.05f,q[1]+.05f,.12f},wk);wire({{q[0],q[1],.06f},{q[0]+.4f,q[1]+.03f,.30f},{q[0]+.8f,q[1]+.05f,.42f}},.012f,wk,4,5);}for(float x:{5.6f,9.3f,11.4f,13.9f,16.1f})box({x,-.62f,.10f},{.14f,.18f,.18f},wk,.02f);
 // 門口：黑洞洞的入口、灰牆、招牌
 bounds({4.38f,-1.6f,-5},{5.95f,1.38f,-4.9f},dk);bounds({5.95f,-1.6f,-.02f},{6.35f,1.75f,.03f},gr);bounds({2.2f,-1.6f,-6},{4.40f,1.9f,.05f},gr);bounds({2.2f,1.9f,-6},{4.36f,6.1f,-.2f},mt(0x3b3834,.9f,4,.8f));bounds({2.2f,1.42f,.0f},{5.0f,1.78f,.45f},mt(0xa9a7a2,.9f,4,.9f));
 {Canvas c(420,300,0xeef0ee);int g=0x39434a;c.fx.bold=.03f;c.text(150,262,62,"R9 CAFE",g,LATO);auto Ln=[&](float a,float b,float x,float y){c.line(a,b,x,y,9,g);};Ln(70,110,130,50);Ln(130,50,185,105);Ln(85,105,85,185);Ln(172,105,172,130);Ln(85,185,150,185);c.ellipse(215,140,58,44,g);c.ellipse(215,140,45,32,0xeef0ee);c.ellipse(290,132,26,24,g);c.ellipse(290,132,15,13,0xeef0ee);c.ellipse(200,140,10,10,g);c.ellipse(235,140,10,10,g);
  c.art("r9cafe",.92f);bounds({4.55f,1.90f,.30f},{5.35f,2.55f,.42f},mt(0xe8e9e6,.5f));quadUV({4.56f,1.91f,.425f},{5.34f,1.91f,.425f},{5.34f,2.54f,.425f},{4.56f,2.54f,.425f},c.material(.5f));Canvas v(300,110,0xe4e6e4);v.fx.bold=.03f;v.text(20,80,68,"R9 CAFE",g,LATO);quadUV({5.355f,1.93f,.42f},{5.355f,2.53f,.42f},{5.355f,2.53f,.31f},{5.355f,1.93f,.31f},v.material(.5f));}
 {Seed sd(9);for(int i=0;i<7;i++){Canvas c(80,110,color({rnd(.45f,.80f),rnd(.42f,.65f),rnd(.32f,.55f)}));for(int j=0;j<14;j++)c.ellipse(rnd(8,72),rnd(8,100),rnd(4,18),rnd(4,14),color({rnd(.2f,.75f),rnd(.15f,.55f),rnd(.1f,.4f)}));float x=2.6f+(i%3)*.52f,y=-.9f+(i/3)*.75f;quadUV({x,y,.06f},{x+.48f,y,.06f},{x+.48f,y+.68f,.06f},{x,y+.68f,.06f},c.material(.6f));}}
}
void apartment(){ // 白磚公寓：臨街面、南面三道腰線、屋頂樓梯間與水塔（270、340、400、740、780 五格）
 M w=mt(0xeadcc9,.85f,5,.24f,.075f,.10f,.05f),ws=mt(0xfaf2ed,.9f,5,.24f,.075f,.22f,.05f),bd=mt(0xc9c7bd,.85f,4,.5f),dk=mt(0x2a2c30,.6f,11,.3f),fr=mt(0x2b2d31,.5f),ac=mt(0xdcdcd6,.6f,11,.4f),dark=mt(0x1b1d1f,.9f),sgm=mt(0x5c666c,.6f,11,.4f),wh=mt(0xdedad6,.7f);
 {Local l(wallF(SA,SB-SA));const float a=.28f,b=20.2f,H=13.7f;struct W4{float x0,y0,x1,y1;int n;};
 const W4 wn[]={{.78f,10.76f,1.42f,11.72f,1},{3.0f,10.9f,3.98f,11.88f,2},{5.35f,10.55f,10.35f,11.75f,5},{11.35f,10.72f,15.55f,12.03f,4},{16.5f,10.72f,19.3f,12.08f,3},{.85f,7.95f,1.45f,8.95f,1},{3.0f,8.0f,4.0f,9.0f,2},{5.35f,7.95f,10.25f,9.05f,5},{11.0f,8.0f,15.5f,9.12f,4},{16.4f,8.02f,19.2f,9.13f,3},{.85f,5.3f,1.45f,6.3f,1},{3.0f,5.4f,4.0f,6.3f,2},{5.3f,5.1f,10.25f,6.28f,4},{11.5f,4.92f,12.7f,6.28f,2},{13.8f,4.9f,15.0f,6.28f,2},{17.12f,4.9f,18.34f,6.3f,2},{.85f,2.6f,1.5f,3.6f,1},{2.95f,2.6f,4.1f,3.6f,2},{5.45f,1.9f,10.5f,3.62f,4}};
 vector<Op> op;for(auto&q:wn)op.push_back({q.x0,q.y0,q.x1,q.y1});op.push_back({1.0f,-1.6f,2.1f,.85f});op.push_back({2.6f,-1.6f,4.7f,.95f});op.push_back({5.5f,-1.6f,8.4f,1.1f});op.push_back({9.4f,-1.6f,12.6f,1.1f});op.push_back({14,-1.6f,18.6f,1.1f});
 holed(a,-1.6f,b,H,.22f,op,w);bounds({a+1.2f,-1.6f,-4.0f},{b-.1f,H-.3f,-1.2f},dark);
 for(auto&q:wn){pane(q.x0,q.y0,q.x1,q.y1,-.11f,glassM(q.n>3?.25f:.45f,.12f),fr,q.n,1,.055f,.06f);sill(q.x0-.06f,q.x1+.06f,q.y0-.04f,.07f,.07f,wh);if(q.n==5)bounds({q.x0-.05f,q.y1-.02f,-.1f},{q.x1+.15f,q.y1+.07f,.30f},dk);}
 // 事務所招牌兩道、「number eleven」、咖啡招牌、公證、雨棚
 {Canvas c(1060,240,0x66696d);c.fx.bold=.03f;c.text(250,205,120,"劉欣宜事務所",0xe7e7e4,4);for(int i=0;i<3;i++)c.text(260,46+i*28,24,i==0?"台灣台北地方法院所屬民間公證人":i==1?"台北市律師公會會員　專利代理人":"公證　認證　遺囑　不動產契約",0xcfd1d1,3);c.line(70,150,120,60,20,0xe7e7e4);c.line(120,60,170,150,20,0xe7e7e4);c.line(90,150,150,150,16,0xe7e7e4);c.art("law_h_liu");M m=c.material(.55f);c.art("law_h_liang");M m2=c.material(.55f);for(float y:{9.15f,11.85f}){quadUV({5.35f,y,.32f},{10.75f,y,.32f},{10.75f,y+1.02f,.36f},{5.35f,y+1.02f,.36f},y>10?m2:m);bounds({5.32f,y-.02f,.0f},{10.78f,y+1.03f,.315f},sgm);}}
 {Canvas c(1100,150,0xff000000);c.fx.bold=.012f;c.text(6,112,132,"number eleven",0xffffff,NARROW,1.02f);int xe=0;for(int y=0;y<c.h;y++)for(int x=0;x<c.w;x++)if((c.pix[y*c.w+x]&255)>120&&!(c.pix[y*c.w+x]>>24))xe=max(xe,x);const float k=2.62f/max(1,xe),X0=6.50f,Y0=6.36f;M m=mt(0xfff4da,.5f); // 立體字：逐列把筆畫擠出成薄片
  auto on=[&](int x,int y){return x>=0&&x<c.w&&y<c.h&&!(c.pix[y*c.w+x]>>24)&&(c.pix[y*c.w+x]&255)>120;};for(int y=0;y+2<c.h;y+=3)for(int x=0;x<=xe;x++)if(on(x,y+1)&&!on(x-1,y+1)){int e=x;while(on(e+1,y+1))e++;bounds({X0+x*k,Y0+(118-y-3)*k,.03f},{X0+(e+1)*k,Y0+(118-y)*k,.085f},m);}}
 {Canvas c(1020,170,0xe9e7e2);c.fill(540,0,480,170,0x3f5a4c);c.fx.bold=.05f;c.text(60,125,112,"娘子家咖啡",0x23272a,4);c.fx.bold=.02f;c.text(585,70,56,"Coffee & Bakery",0xc8a869,LATO);c.text(585,135,46,"莊園咖啡　自家烘焙專門店",0xe3e0d4,3);c.art("coffee",.95f);quadUV({5.55f,3.70f,.27f},{10.62f,3.70f,.27f},{10.62f,4.52f,.27f},{5.55f,4.52f,.27f},c.material(.5f));bounds({5.52f,3.68f,0},{10.65f,4.54f,.262f},dk);for(float x:{6.4f,7.8f,8.9f,9.9f}){wire({{x,4.5f,.05f},{x,4.85f,.2f},{x+.1f,4.86f,.75f}},.014f,wh,4,5);box({x+.1f,4.80f,.8f},{.10f,.08f,.16f},wh,.02f);}}
 {Canvas c(220,110,0x202326);c.fx.bold=.05f;c.text(12,74,66,"公證",0xf0f0ec,4);c.fill(20,86,180,8,0xb9bbb8);c.art("notary");bounds({.95f,1.18f,.0f},{1.95f,1.68f,.12f},dk);quadUV({.96f,1.19f,.125f},{1.94f,1.19f,.125f},{1.94f,1.67f,.125f},{.96f,1.67f,.125f},c.material(.5f));Canvas v(80,190,0x2f4a42);v.fx.bold=.04f;for(int i=0;i<3;i++)v.text(14,56+i*60,50,i==0?"事":i==1?"務":"所",0xd9ddd4,3);v.art("law_s");Local r(yaw(90,V{1.0f,1.95f,.45f}));const float vh=1.42f;quadUV({-.3f,0,.03f},{.3f,0,.03f},{.3f,vh,.03f},{-.3f,vh,.03f},v.material(.5f));quadUV({.3f,0,-.03f},{-.3f,0,-.03f},{-.3f,vh,-.03f},{.3f,vh,-.03f},v.material(.5f));}
 {M aw=mt(0x4d4640,.8f,11,.6f);for(int i=0;i<22;i++)rod({.55f+i*.21f,1.12f,.02f},{.55f+i*.21f,1.0f,.85f},.045f,aw,6);bounds({.5f,1.0f,.80f},{5.1f,1.05f,.88f},aw);}
 for(auto q:{array<float,3>{1.0f,2.1f,0x26},{2.6f,4.7f,0x30},{5.5f,8.4f,0x24},{9.4f,12.6f,0x26},{14.f,18.6f,0x24}}){pane(q[0],-1.4f,q[1],.85f,-.35f,glassM(.05f,.10f),fr,int((q[1]-q[0])/1.0f+.5f),1,.07f);}bounds({2.62f,-1.4f,-.18f},{3.6f,.9f,-.12f},mt(0x50545a,.5f));bounds({2.15f,-.5f,.0f},{2.55f,.45f,.12f},mt(0x2f6b52,.6f));box({2.1f,2.0f,.35f},{.9f,.65f,.5f},ac,.03f);box({.35f,1.6f,.3f},{.6f,.8f,.5f},ac,.03f);box({.2f,.3f,.4f},{.5f,.7f,.5f},ac,.03f);
 // 屋頂出簷與底下的深色陰影帶
 bounds({4.75f,H-.02f,-5},{b+.2f,H+.07f,.38f},mt(0xb7bca6,.85f,4,.6f));bounds({4.75f,H-.06f,.0f},{b+.1f,H-.02f,.36f},dk);bounds({4.75f,H-.62f,.0f},{11.2f,H-.02f,.03f},dk);bounds({a,H-.04f,-4.9f},{2.2f,H+.02f,.0f},bd);rod({b-.05f,-1.4f,.06f},{b-.05f,H,.06f},.05f,wh,8);
 // 樓梯間與水塔
 vector<Op> t1{{2.87f,H-.25f,3.98f,14.42f}};holed(2.13f,H-.3f,4.72f,16.68f,.2f,t1,w);pane(2.87f,H-.25f,3.98f,14.42f,-.10f,glassM(.4f,.1f),fr,2,1,.055f);bounds({2.85f,H,-3.6f},{4.4f,16.5f,-1.0f},dark);bounds({4.6f,H,-4.8f},{4.75f,16.68f,0},ws);bounds({2.10f,16.62f,-4.85f},{4.78f,16.76f,.04f},bd);bounds({4.72f,14.64f,-1.6f},{5.35f,14.74f,.25f},bd);
 rod({3.6f,16.7f,-1.75f},{3.6f,18.35f,-1.75f},.54f,mt(0xb9bcbd,.30f,11,.1f,0,0,0,.6f),28);ball({3.6f,18.35f,-1.75f},{.54f,.22f,.54f},mt(0xb9bcbd,.30f,11,.1f,0,0,0,.6f),24,8);rod({2.3f,16.7f,-4.4f},{2.3f,18.6f,-4.4f},.012f,dk,5);}
 {Local s(wallF({-25.22f,0,-40.11f},{4.75f,0,-1.21f}));const float L=4.90f; // 南面
  tb({0,-1.6f,-.3f},{L,13.72f,0},ws);tb({0,-1.6f,-5},{3.4f,13.72f,-.3f},ws);for(float y:{11.82f,9.10f,6.47f}){bounds({0,y,0},{L+.02f,y+.50f,.045f},ws);bounds({0,y+.50f,0},{L+.02f,y+.53f,.05f},bd);bounds({0,y-.02f,0},{L+.02f,y,.03f},dk);}bounds({-.03f,13.70f,-6},{L+.04f,13.80f,.05f},bd);wire({{.35f,13.3f,.04f},{.12f,12.8f,.04f},{.08f,12.2f,.04f}},.035f,ac,4,6);for(float x:{1.6f,3.2f})bounds({x,3.6f,0},{x+.012f,13.7f,.004f},bd);
  {Local q(shiftF({0,0,-2.0f}));tb({.05f,13.7f,-3},{4.72f,16.66f,0},ws);bounds({.0f,14.45f,-3},{4.76f,14.50f,.05f},dk);bounds({.0f,16.62f,-3},{4.78f,16.76f,.05f},bd);rod({.55f,13.8f,.05f},{.55f,16.7f,.05f},.035f,bd,6);rod({4.1f,13.8f,.05f},{4.1f,16.7f,.045f},.03f,wh,6);rod({4.25f,13.8f,.05f},{4.25f,16.7f,.045f},.03f,wh,6);}
  // 冷氣外機、雨棚與低處雜物
  box({2.5f,4.45f,.55f},{.95f,1.05f,.75f},ac,.02f);for(int i=0;i<9;i++)bounds({2.05f,4.0f+i*.11f,.925f},{2.95f,4.05f+i*.11f,.94f},wh);for(float x:{1.9f,2.5f,3.1f})rod({x,3.85f,.0f},{x,3.85f,1.1f},.018f,wh,5);for(float z:{.1f,1.1f})for(float y:{3.75f,3.87f})rod({1.9f,y,z},{3.1f,y,z},.016f,wh,5);
  bounds({-.3f,3.42f,0},{L+.05f,3.56f,1.05f},mt(0xb9bdb6,.6f,11,.3f));rod({-.3f,3.38f,1.02f},{L+.05f,3.38f,1.02f},.07f,ac,8);bounds({.0f,-1.6f,0},{3.9f,3.0f,.5f},bd);}
}
#ifdef ROUTE
// 走路版：這棟的北端實測在 z≈-83.6（由北側路線交會），只留臨街面前 12.3 公尺
struct TrimGreen{size_t i0=parts[0].pos.size();~TrimGreen(){V r=norm(GB_-GA);auto&P=parts[0];size_t o=i0;for(size_t i=i0;i<P.pos.size();i++){auto q=P.pos[i];float lo=1e9;for(auto&v:q)lo=min(lo,dot(v-GA,r));if(lo>12.35f)continue;for(auto&v:q){float s=dot(v-GA,r);if(s>12.3f)v=v-r*(s-12.3f);}P.pos[o]=q;P.at[o++]=P.at[i];}P.pos.resize(o);P.at.resize(o);}};
#endif
void greenBuilding(){
#ifdef ROUTE
 TrimGreen trim_;
#endif
 // 公寓以北：頂樓綠色玻璃加蓋的米褐色老樓（340、740 兩格）
 M be=mt(0xb5a690,.85f,5,.12f,.12f,.12f,.08f),br=mt(0x574540,.8f,5,.12f,.12f,.12f,.1f),gn=mt(0x7d9088,.6f,4,.3f),gl=mt(0x86d2e4,.12f),dg=mt(0x46524e,.25f),bl=mt(0x9c8f82,.85f,5,.12f,.12f,.12f,.08f),fw=mt(0xdfe9e0,.5f),sl=mt(0x77796c,.7f,4,.6f),fr=mt(0x43464a,.5f),bd=mt(0xe0cba8,.85f,4,.4f);
 {Local l(wallF(GA,GB_-GA));tb({-.2f,-1.6f,-13},{27,16.05f,-.55f},bl);bounds({-.25f,-1.6f,-.9f},{4.3f,16.05f,-.45f},br);
  tb({0,16.0f,-12},{26,19.95f,-.12f},mt(0x5c655b,.7f,4,.5f));tb({-.02f,16.0f,-3},{3.3f,19.95f,-.11f},gn);pane(.1f,16.25f,25.9f,18.1f,-.06f,dg,mt(0x7f8d84,.6f),22,1,.06f,.06f);pane(.1f,16.25f,3.4f,18.1f,-.05f,gl,fw,3,1,.07f,.07f);bounds({0,16.0f,-.3f},{26,16.25f,.03f},fw);bounds({0,18.1f,-.2f},{26,18.2f,.03f},fw);for(int i=0;i<110;i++)bounds({.05f+i*.236f,18.2f,-.12f},{.11f+i*.236f,19.9f,-.09f},mt(i<14?0x6c8577:0x4a5248,.6f));
  bounds({-.6f,20.30f,-12.6f},{27,20.46f,.55f},sl);for(int i=0;i<14;i++)rod({.2f+i*2.f,19.9f,-.1f},{.2f+i*2.f,20.3f,-.1f},.03f,fw,5);bounds({0,19.9f,-6},{26,20.3f,-1.2f},mt(0x4a5348,.9f));
  for(int f=0;f<5;f++)for(int i=0;i<6;i++){float x=5.5f+i*3.6f,y=14.15f-f*3.2f;pane(x,y,x+2.0f,y+1.35f,-.53f,glassM(.4f,.1f),fr,2,1);bounds({x-.1f,y-.12f,-.55f},{x+2.1f,y-.02f,-.38f},bd);}
  {Canvas c(110,560,0x4a3a34);c.fx.bold=.0f;const char*t[]={"活","力","麥","沙","龍"};for(int i=0;i<5;i++)c.text(28,78+i*108,52,t[i],0x8a7546,MING_BOLD);quadUV({.4f,5.2f,-.44f},{3.9f,5.2f,-.44f},{3.9f,15.8f,-.44f},{.4f,15.8f,-.44f},c.material(.6f));}}
 {Local l(wallF({-34.6f,0,-70.16f},{7.7f,0,-1.34f})); // 南面：陽台、窗與轉角玻璃
  const float L=7.8f;tb({0,-1.6f,-.5f},{L-.4f,16.05f,-.3f},be);tb({0,16.0f,-.5f},{L,19.95f,-.12f},gn);pane(3.6f,16.25f,L-.05f,18.1f,-.06f,gl,fw,5,1,.07f,.07f);bounds({0,16.0f,-.3f},{L,16.25f,.05f},fw);bounds({-1,20.30f,-3},{L+.6f,20.46f,.6f},sl);for(int i=0;i<30;i++)bounds({.05f+i*.26f,18.2f,-.12f},{.11f+i*.26f,19.9f,-.09f},mt(0x6c8577,.6f));
  for(int f=0;f<5;f++){float y=12.6f-f*3.05f;bounds({3.0f,y-.25f,-.4f},{6.6f,y,.75f},bd);for(int i=0;i<12;i++)rod({3.05f+i*.32f,y,.7f},{3.05f+i*.32f,y+.75f,.7f},.03f,bd,5);bounds({3.0f,y+.75f,.62f},{6.6f,y+.85f,.78f},bd);bounds({3.2f,y,-.32f},{6.4f,y+2.3f,-.28f},mt(0x4a4038,.8f));pane(4.6f,y+.4f,6.2f,y+1.9f,-.26f,glassM(.4f,.1f),fr,2,1);}}
 {Local l(wallF({-32.85f,0,-72.2f},{2.2f,0,-.3f}));M wt=mt(0xf5e5cd,.85f,4,.95f);tb({0,19.9f,-4.2f},{2.25f,24.1f,0},wt);bounds({2.2f,22.2f,-3.4f},{2.8f,22.4f,-1.0f},wt);bounds({2.26f,22.9f,-2.9f},{2.30f,23.6f,-1.6f},fr);bounds({-8,16,-14},{4.5f,20.0f,-.6f},be);}
 // 公寓北端兩面直立招牌
 {Local l(wallF(SA,SB-SA));for(int k=0;k<2;k++){float y=k?7.7f:10.6f;Canvas c(100,240,0x34434e);c.fx.bold=.04f;c.line(32,46,50,18,8,0xe6e8e6);c.line(50,18,68,46,8,0xe6e8e6);for(int i=0;i<5;i++)c.text(34,82+i*32,28,i==0?"公":i==1?"證":i==2?"事":i==3?"務":"所",0xdfe3e2,4);c.art(k?"law_v_liu":"law_v_liang");M m=c.material(.5f);Local r(yaw(90,V{20.25f,y,.62f}));quadUV({-.47f,0,.06f},{.47f,0,.06f},{.47f,2.2f,.06f},{-.47f,2.2f,.06f},m);quadUV({.47f,0,-.06f},{-.47f,0,-.06f},{-.47f,2.2f,-.06f},{.47f,2.2f,-.06f},m);bounds({-.48f,-.01f,-.055f},{.48f,2.21f,.055f},mt(0x34434e,.6f));}}
 // 更北一段臨街樓房
#ifndef ROUTE
 {Local l(wallF({-29.8f,0,-88},{-3.2f,0,-20}));tb({0,-1.6f,-12},{26,13.0f,-1},mt(0xb9b4a6,.85f,5,.24f,.08f,.15f,.08f));for(int f=0;f<4;f++)for(int i=0;i<6;i++)pane(1+i*4.f,1.5f+f*3,3.6f+i*4.f,3.0f+f*3,-.98f,glassM(.4f,.1f),fr,2,1);}
#endif
}
void PRSHOP();   // 走路版的粉紅簷篷店面（south.hpp）
// 褐色高樓的一個立面：窗柱與陽台柱
void greyTower(){ // 右側灰白樓與東側白磚樓：牆角由 50、70、100、130 與 590、605 前後兩段交會（視線相距 40° 以上，殘差 <0.1°），立面尺寸由各格校正圖量得
 const V D{.16347f,0,.98655f},E{.98655f,0,-.16347f};const V NW{15.77f,0,-40.59f},SF{17.33f,0,-31.44f},PR{20.43f,0,-27.77f};const float W=8.2f;
 M t=mt(0xe4deda,.75f,5,.90f,.45f,.10f,.05f),wh=mt(0xf0efec,.7f,4,.25f),lin=mt(0xb9b5b2,.8f,4,.3f),fr=mt(0x2c2f33,.5f),bg=mt(0x8f8781,.85f,4,.45f),dkb=mt(0x4c4a4a,.85f,4,.3f),bl=mt(0x1a1a1c,.6f),bk=mt(0x44494e,.6f,4,.3f),sp=mt(0x6f6a70,.6f);
 {Local l(wallF(NW,D));vector<Op> op;for(int f=0;f<13;f++){float y=3.12f+f*3.02f;op.push_back({1.12f,y,3.28f,y+2.36f});}holed(0,2.05f,W,42,.7f,op,t);bounds({.2f,-1.2f,-13},{W-.1f,41.8f,-1.5f},bk);
  for(auto&o:op){pane(o.x0,o.y0+.62f,o.x1,o.y1,-.42f,glassM(.55f,.06f),fr,3,1,.07f);bounds({o.x0,o.y0+1.55f,-.41f},{o.x1,o.y0+1.62f,-.36f},fr);bounds({o.x0,o.y0,-.6f},{o.x1,o.y0+.62f,-.40f},sp);bounds({o.x0-.12f,o.y0-.16f,-.6f},{o.x1,o.y0+.04f,.05f},wh);bounds({o.x0,o.y1-.02f,-.6f},{o.x1,o.y1+.01f,-.01f},lin);bounds({o.x0+.01f,o.y0+.04f,-.6f},{o.x0+.02f,o.y1,-.02f},lin);}
  for(float y:{11.95f,23.9f,33.0f})bounds({0,y,.0f},{W,y+.025f,.002f},lin); // 分割縫
  tb({-1.1f,2.0f,-13},{0,42,-1.3f},mt(0x6c7076,.8f,4,.4f));for(int f=0;f<13;f++)bounds({-1.5f,4.0f+f*3.02f,-1.9f},{0,5.0f+f*3.02f,-1.25f},mt(0x7fa3ad,.3f));
  // 店面：招牌帶、櫥窗、門、紅色海報、黑色格柵花箱、台階
  {Canvas c(1230,84,0xd6c3ba);for(int k=0;k<2;k++)c.text(118-k*3,66-k*3,56,"OHIHER",k?0xf8f5f0:0xa8948a,LATO,2.0f);c.fill(0,78,1230,6,0xa08c84);quadUV({-.02f,1.50f,.06f},{W,1.50f,.06f},{W,2.06f,.06f},{-.02f,2.06f,.06f},c.material(.5f));bounds({-.02f,1.5f,-.6f},{W,2.06f,.055f},mt(0xd6c3ba,.6f));}
  M dk=mt(0x4d5359,.55f,4,.35f),in=WALK?M(0xcfd2c6,.8f,0,.30f):mt(0xcfd2c6,.8f),cr=mt(0xe6e2d4,.6f);bounds({-.05f,-1.2f,-.8f},{.62f,1.5f,.05f},dk);bounds({7.95f,-1.2f,-.8f},{W+.02f,1.5f,.03f},dk);bounds({.6f,-.9f,-3.4f},{5.6f,1.6f,-3.3f},in);bounds({.6f,-.95f,-3.4f},{W,-.78f,.04f},mt(0xb7b1a6,.5f));bounds({.6f,1.46f,-3.4f},{5.6f,1.5f,0},in);
  for(float x:{1.2f,2.6f,4.4f})bounds({x,1.40f,-1.8f},{x+.9f,1.45f,-1.0f},M(0xfff2dd,.5f,0,WALK?1.5f:4.0f,0,19));{Into g(GLASS);face({.62f,-.75f,-.05f},{5.5f,-.75f,-.05f},{5.5f,1.5f,-.05f},{.62f,1.5f,-.05f},mt(0xd4e2de,.05f,15,.08f));}
  for(float x:{.62f,1.55f,3.55f})bounds({x,-.8f,-.10f},{x+.06f,1.5f,.02f},cr);bounds({.62f,-.8f,-.1f},{5.5f,-.68f,.03f},cr);for(float x:{3.72f,4.66f,4.95f,5.42f})bounds({x,-.72f,-.02f},{x+.07f,1.48f,.05f},cr);bounds({3.72f,-.75f,-.02f},{4.73f,-.66f,.05f},cr);bounds({4.74f,-.7f,-.9f},{4.95f,1.48f,-.8f},mt(0x3a2f2c,.8f));bounds({3.98f,.72f,.0f},{4.26f,1.14f,.012f},mt(0xf0efe8,.7f));
  Seed sd(77);bounds({1.7f,1.02f,-1.3f},{3.5f,1.05f,-1.27f},fr);for(int i=0;i<30;i++){float x=1.72f+i*.058f,h=rnd(.65f,1.0f);bounds({x,1.02f-h,-1.55f+rnd(-.03f,.03f)},{x+.05f,1.02f,-1.05f},mt(color(rnd()<.35f?V{.72f,.74f,.70f}:rnd()<.5f?V{.12f,.22f,.22f}:V{.24f,.27f,.28f}),.85f));}for(int i=0;i<9;i++){float x=rnd(.75f,3.4f);box({x,-.55f,rnd(-1.2f,-.3f)},{rnd(.2f,.4f),rnd(.15f,.35f),.25f},mt(pick({0xd8dccc,0x2c6a58,0x33383a,0x9a8a70}),.8f),.02f);}box({1.05f,.25f,-.8f},{.28f,1.4f,.2f},mt(0xdfe8d6,.8f),.05f);
  {Canvas p(400,150,0x9a4a56);p.fill(0,0,400,30,0x7c3842);Seed s2(78);for(int i=0;i<60;i++)p.line(rnd(0,400),rnd(20,150),rnd(0,400),rnd(20,150),rnd(1,3),pick({0xb86470,0x844050,0x5f6a78,0x6f3a46}),.35f);quadUV({5.55f,.42f,-.02f},{7.95f,.42f,-.02f},{7.95f,1.48f,-.02f},{5.55f,1.48f,-.02f},p.material(.25f));bounds({5.5f,-.75f,-.5f},{7.95f,.42f,-.05f},mt(0x3c2f30,.7f));bounds({5.5f,.40f,-.04f},{7.95f,.45f,.03f},bl);}
  M ra=mt(0x2a2524,.55f),rt=mt(0x5b5654,.6f);bounds({5.35f,.40f,.55f},{7.20f,.50f,1.15f},rt);bounds({5.40f,-.75f,.6f},{7.15f,.42f,1.05f},mt(0x141213,.8f));for(int i=0;i<11;i++)bounds({5.38f,-.70f+i*.10f,1.05f},{7.17f,-.635f+i*.10f,1.10f},ra);for(int i=0;i<10;i++){bounds({7.25f,-.70f+i*.12f,.70f},{8.6f,-.63f+i*.12f,.75f},ra);bounds({4.95f,-.70f+i*.12f,.70f},{5.35f,-.63f+i*.12f,.75f},ra);}
  for(int i=0;i<3;i++)bounds({-3.0f,-1.25f,0},{W+1.2f,-.80f-i*.13f,1.4f+i*.45f},mt(0xc9c8c4,.7f,4,.3f));}
 {const V P{13.74f,0,-28.05f};M g=mt(0xc9ced2,.5f,11,.15f);rod(P-Y*1.4f,P+Y*3.35f,.055f,g,12,.04f);wire({P+Y*3.35f,P+Y*3.62f-D*.04f,P+Y*3.80f-D*.28f,P+Y*3.9f-D*.75f},.03f,g,6,8);cushion(P+Y*3.92f-D*1.0f,{.09f,.045f,.26f},.6f,g,20);bounds(P+V{-.1f,1.1f,-.1f},P+V{.1f,1.5f,.1f},mt(0xb9bdc0,.6f,11,.3f));box(P+Y*.15f,{.13f,.3f,.13f},g,.01f);} // 店前路燈（50、90、130）
 {Local l(wallF(SF,E)); // 南面：陽台塊突出白石牆 1.1 公尺，樓板頂 8.95＋3.04n
  M cp=mt(0xf0ede6,.7f,4,.3f),sl=mt(0x4e4843,.7f,4,.4f),rc=mt(0x857c76,.85f,4,.3f);bounds({0,6.4f,-1.7f},{1.12f,42,-.0f},bg);bounds({1.12f,6.4f,-2.0f},{5.62f,42,-1.75f},rc);bounds({5.45f,6.4f,-1.8f},{5.66f,42,-.02f},bg);
  for(int f=0;f<11;f++){float y=8.95f+f*3.04f;bounds({-.09f,y-.25f,-1.15f},{5.72f,y,.07f},cp);bounds({1.12f,y-.92f,-.42f},{5.5f,y-.25f,-.03f},bg);bounds({1.12f,y-.36f,-1.75f},{5.5f,y-.25f,-.42f},dkb);pane(1.75f,y-3.0f,4.6f,y-.95f,-1.70f,glassM(.45f,.08f),fr,3,1,.07f);
   for(int k=0;k<11;k++)bounds({5.76f,y-3.04f+k*.277f,-.55f},{6.75f,y-2.93f+k*.277f,-.05f},sl);}
  bounds({5.70f,2,-3.4f},{6.7f,42,-.85f},mt(0x34302e,.8f,4,.4f));
  // 低樓層：米色簷板、深色玻璃與黑色石材
  bounds({0,5.3f,-1.0f},{6.6f,6.95f,.75f},mt(0x7f786d,.8f,4,.5f));pane(.1f,2.6f,6.5f,5.3f,-.35f,glassM(.1f,.12f),fr,5,1,.07f);bounds({-.1f,-1.0f,-1.2f},{6.6f,2.6f,-.3f},bk);for(int i=0;i<3;i++)pane(1.0f+i*1.8f,-.95f,2.6f+i*1.8f,2.2f,-.28f,glassM(0,.14f),bl,2,1,.05f);}
 // 兩樓之間的採光井：朝西深色牆，每兩層一道淺色梁；左段橫百葉，中段直紋板，右段內凹陽台（590、605 兩格）
 {Local l(wallF(V{23.6f,0,-32.5f}+D*.25f,D));M dk=mt(0x3d4146,.7f,4,.25f),rb=mt(0x35393e,.7f),bn=mt(0xdcd5cf,.85f,4,.35f),lv=mt(0xd6d0c8,.6f),dp=mt(0x17181a,.8f);
  bounds({-2.5f,-1,-1.6f},{7.5f,40,-1.2f},mt(0x4a4f55,.7f));bounds({-2.5f,-1,-1.25f},{.50f,40,-.35f},dp);rod({.55f,-1,-.02f},{.55f,40,-.02f},.05f,mt(0x9a9a9c,.4f,11,.1f),10);
  for(int n=0;n<5;n++){float y=6.3f+n*6.7f;bounds({-2.5f,y-.92f,-1.2f},{7.5f,y,.10f},bn);
   bounds({.62f,y,-1.2f},{1.80f,y+5.78f,-.02f},dk);for(int k=0;k<9;k++)bounds({.66f+k*.127f,y,-.02f},{.70f+k*.127f,y+5.78f,.02f},rb);for(float u:{.75f,2.45f,4.1f,5.6f})for(int k=0;k<9;k++)bounds({.72f+k*.127f,y+u,.0f},{.79f+k*.127f,y+u+.09f,.025f},dp);
   bounds({1.8f,y+1.6f,-1.2f},{7.5f,y+2.7f,-.02f},dk);bounds({1.8f,y+4.8f,-1.2f},{7.5f,y+5.78f,-.02f},dk);bounds({4.05f,y,-1.2f},{4.4f,y+5.78f,-.02f},dk);for(float u:{0.f,2.7f}){pane(2.15f,y+u,3.2f,y+u+1.5f,-1.15f,glassM(.95f,.12f),rb,2,1,.06f);}
   Seed sd(600+n);for(int c=0;c<2;c++)for(int f=0;f<2;f++){float a=y+f*3.35f+(c?.0f:1.45f),x0=c?-.42f:-1.05f;int m=c?13:8;for(int k=0;k<m;k++)if(rnd()<.93f)bounds({x0+rnd(0,.06f),a+k*.155f,-.30f},{x0+(c?.82f:.62f)-rnd(0,.10f),a+.075f+k*.155f,-.26f},lv);}}}
 // 東側白磚樓：白柱、白磚橫帶與藍玻璃欄板（層高 3.2 m）、二樓整排窗、粉紅簷篷
 {Local l(wallF(PR,D));const float L=WALK?10.3f:34;M w=mt(0xe6e9ec,.5f,5,.30f,.10f,.18f,.05f),pier=mt(0xeef1f4,.5f),bl2=mt(0x7f8387,.8f,4,.3f),gb=mt(0x5f93ad,.25f);tb({.55f,2.7f,-11},{L,30,-1.3f},mt(0x9c9893,.8f,4,.3f));bounds({0,-1.2f,-.55f},{.50f,31,.04f},pier);bounds({.3f,2.7f,-1.3f},{1.12f,30,-.55f},mt(0x8d8793,.8f,4,.35f));bounds({.3f,-1.2f,-11},{L,2.7f,-4.2f},bk);
  for(int f=0;f<8;f++){float y=6.85f+f*3.2f;tb({1.12f,y-1.22f,-1.3f},{L,y,0},w);bounds({1.10f,y-.03f,-1.3f},{L,y+.05f,.05f},wh);bounds({1.10f,y-1.27f,-1.3f},{L,y-1.20f,.04f},wh);bounds({1.15f,y+.05f,-.10f},{L,y+.52f,-.07f},gb);for(int i=0;i<(WALK?2:7);i++){float x=1.4f+i*4.6f;pane(x,y+.05f,x+3.6f,y+1.95f,-1.1f,glassM(.6f,.10f),fr,4,1);bounds({x+3.65f,y,-1.3f},{x+4.5f,y+2.0f,-.4f},w);}}
  bounds({1.12f,2.90f,-1.3f},{L,3.05f,.35f},wh);for(int i=0;i<(WALK?2:7);i++){float a=1.25f+i*4.6f;pane(a,3.1f,a+4.4f,5.6f,-.5f,glassM(.25f,.12f),fr,5,1,.07f);for(int k=0;k<34;k++)if((k*7+i*3)%13<11)bounds({a+k*.129f,3.12f,-.49f+.012f*(k&1)},{a+k*.129f+.123f,5.45f,-.485f+.012f*(k&1)},mt(k%3==0?0x74888a:k%3==1?0x869a9a:0x7c9090,.8f));bounds({a,2.12f,-1.0f},{a+4.6f,2.92f,.04f},mt(0x45474b,.7f,4,.3f));}
  {Canvas c(900,82,0xd98a98);c.fx.slant=.22f;c.text(150,64,52,"一泰好吃 雞肉飯",0xc02a44,MING_BLACK,1.2f);bounds({1.2f,1.52f,-.2f},{L,2.12f,.62f},mt(0xd98a98,.7f));quadUV({3.4f,1.53f,.64f},{9.6f,1.53f,.64f},{9.6f,2.11f,.64f},{3.4f,2.11f,.64f},c.material(.6f));}
  if(WALK){PRSHOP();}else for(int i=0;i<(WALK?2:7);i++){float x=1.1f+i*4.6f;bounds({x,-1.0f,-.5f},{x+.35f,2.7f,0},bk);bounds({x+.4f,-1.0f,-2.4f},{x+4.5f,1.5f,-2.3f},M(i%3==1?0x8a4430:i%3==2?0x7a5a42:0x6a4a3a,.7f,0,.22f));for(int k=0;k<3;k++){float u=x+.7f+k*1.15f;bounds({u,-1.0f,-1.5f},{u+.75f,-.35f,-.8f},M(0xb03a40,.6f,0,.25f));bounds({u,-.35f,-1.5f},{u+.75f,.45f,-1.35f},M(0xb8484c,.6f,0,.25f));}bounds({x+3.0f,-1.0f,-.3f},{x+3.16f,-.1f,-.14f},mt(0x3f9ad0,.5f));bounds({x+1.0f,1.3f,-2.2f},{x+3.2f,1.36f,-1.8f},M(0xffe2b8,.5f,0,3.0f,0,19));}}
}
void eastSide(){}
// 鏡頭後方（南側）的樓：影片看不到，但它的影子落在坡道上。東北角與屋簷線由坡道影線反推（見 NOTES）
void archTower(){ // 老屋後方遠處的灰色高樓：頂層一圈拱窗與柱列，位置由 270、300、340、400 四格的方位交會
 M w=mt(0xa39d92,.85f,20,.3f),dk=mt(0x3a3b40,.6f),lt=mt(0xb5afa4,.85f,20,.2f);const vector<V> P={{-164.5f,0,-101.2f},{-145.3f,0,-101.6f},{-141.4f,0,-104.4f},{-131.8f,0,-141.7f},{-135.f,0,-164.f}};
 for(size_t i=0;i+1<P.size();i++){V a=P[i],b=P[i+1];float L=len(b-a);Local l(wallF(a,b-a));tb({0,0,-8},{L,46.f,0},w);tb({0,45.5f,-8},{L,59.0f,-1.6f},dk);bounds({-.6f,58.0f,-8},{L+.6f,59.5f,.6f},lt);bounds({-.5f,45.2f,-8},{L+.5f,46.4f,.5f},lt);int n=max(1,int(L/6.5f+.5f));float d=L/n;for(int k=0;k<=n;k++)bounds({k*d-.7f,46,-1.6f},{k*d+.7f,58.1f,.2f},w);
  for(int k=0;k<n;k++){float c=(k+.5f)*d,R=d*.5f-1.3f;for(int j=0;j<10;j++){float t0=PI*j/10,t1=PI*(j+1)/10;V u{c+cosf(t0)*R,52+sinf(t0)*R,-.6f},v{c+cosf(t1)*R,52+sinf(t1)*R,-.6f};beam(u,v,.7f,1.2f,w,0,Z);}for(float s:{-1.f,1.f})bounds({c+s*R-.35f,46,-1.2f},{c+s*R+.35f,52,0},w);bounds({c-.2f,46.f,-1.4f},{c+.2f,51.f,-1.2f},w);}}
 for(int f=0;f<11;f++)for(size_t i=0;i+1<P.size();i++){V a=P[i],b=P[i+1];float L=len(b-a);Local l(wallF(a,b-a));int n=L/4.f;for(int k=0;k<n;k++)quadUV({(k+.25f)*L/n,3.f+f*4,.05f},{(k+.8f)*L/n,3.f+f*4,.05f},{(k+.8f)*L/n,5.2f+f*4,.05f},{(k+.25f)*L/n,5.2f+f*4,.05f},dk);}
}
void southCity(){M w=mt(0xb9b2a6,.85f,5,.24f,.075f,.14f,.07f),fr=mt(0x55595c,.5f),bd=mt(0x8d877c,.85f,4,.5f);V N{-21.48f,0,8.10f},e=norm(V{-1.33f,0,4.13f});{Local l(wallF(N+e*26.f,-e));tb({0,-1.5f,-22},{26,25.5f,0},w);for(int f=0;f<7;f++){bounds({0,2.6f+f*3.3f,0},{26,2.8f+f*3.3f,.12f},bd);for(int i=0;i<6;i++)pane(1.2f+i*4.2f,3.4f+f*3.3f,3.8f+i*4.2f,5.2f+f*3.3f,.02f,glassM(.4f,.1f),fr,3,1);}for(int i=0;i<6;i++)pane(.8f+i*4.2f,-1.2f,4.4f+i*4.2f,2.0f,.02f,glassM(0,.1f),fr,3,1);}
 {Local l(wallF(N,V{-e.z,0,e.x}));for(int f=0;f<7;f++)for(int i=0;i<5;i++)pane(1.2f+i*4.2f,3.4f+f*3.3f,3.8f+i*4.2f,5.2f+f*3.3f,.02f,glassM(.4f,.1f),fr,3,1);}}
void farCity(){if(!WALK)southCity();archTower();
#ifdef ROUTE
 return;   // 北側遠景改由 route_n*.hpp 依實測位置建立
#endif
 // 遠處白色面磚樓（頂部有圓標）：簷角與圓標由 500、525、550 三格方位、仰角反推；轉角為內凹弧面，東側較高
 {M w=mt(0xffffff,.6f,4,.10f),wp=mt(0xffffff,.7f,4,.10f),dk=mt(0x2f3a40,.4f),ln=mt(0x6b7072,.6f),gl=mt(0x8fa3a8,.6f),fr=mt(0x52626a,.5f),tl[3]={mt(0x6a9ab4,.2f),mt(0x9dbcba,.25f),mt(0x93b4b4,.25f)};mats[w.id].col=V{1.0f,1.02f,1.02f};mats[wp.id].col=V{1.08f,1.08f,1.06f};
  V Q[]={{27.28f,0,-197.15f},{30.12f,0,-174.77f},{33.59f,0,-174.10f},{58,0,-169.4f}};const float TB=59.8f;
  // 上段方格磁磚：橫縫、直縫；下段白牆與青色窗帶
  auto wall_=[&](V a,V b,float H,int kind){Local l(wallF(a,b-a));float L=len(b-a),dp=kind==1?-.25f:-6;tb({0,TB,dp},{L,H,0},w);bounds({kind==1?0:-.1f,H,dp},{L+.1f,H+.5f,.25f},ln);if(kind!=1)bounds({-.1f,TB-.35f,-6},{L+.1f,TB+.05f,.3f},ln);bounds({0,0,dp},{L,TB,0},wp);
   for(float y=TB+1.05f;y<H-.3f;y+=1.12f)bounds({0,y,0},{L,y+.09f,.03f},gl);if(kind!=1)for(float x=1.1f;x<L;x+=2.2f)bounds({x,TB,0},{x+.10f,H,.03f},gl);else bounds({L*.5f-.05f,TB+4,0},{L*.5f+.05f,H,.03f},gl);
   for(int f=0;f<16;f++){float y=57.9f-f*3.55f,x1=kind==0&&f<2?L-(f?4.6f:6.6f):L;if(kind==1&&f<2)continue;float x0=kind==2&&f<2?6.6f:0;bounds({x0+(kind==0?1.0f:0),y-1.65f,0},{x1,y,.06f},tl[f==0?0:1+(f&1)]);if(kind==0){for(float x:{3.0f,4.7f})bounds({x,y-1.65f,.0f},{x+.5f,y+.05f,.14f},wp);bounds({4.7f,y-1.7f,.05f},{5.6f,y-.1f,.10f},fr);}if(f%2)bounds({x1-6.5f*(kind!=1),y-1.6f,.05f},{x1-6.5f*(kind!=1)+.8f,y-.1f,.12f},fr);}
   if(kind==0)for(int r=0;r<2;r++)for(int i=0;i<3;i++){float x=L-14.2f+i*3.55f+r*.4f,y=TB+1.6f+r*4.7f;bounds({x,y,.0f},{x+1.55f,y+2.0f,.05f},dk);bounds({x,y-.12f,0},{x+1.55f,y,.10f},w);}};
  wall_(Q[0],Q[1],71.9f,0);wall_(Q[2],Q[3],75.7f,2);
  {const int N=10;V ce{36.0f,0,-181.0f};vector<V> arc;for(int i=0;i<=N;i++){float t=float(i)/N;V q=ler(Q[1],Q[2],t);q=q+norm(ce-q)*(1.0f*sinf(t*PI));arc.push_back(q);}for(int i=0;i<N;i++)wall_(arc[i],arc[i+1],71.9f,1);
   {Local l(wallF(Q[1],Q[1]-Q[0]));bounds({-.5f,0,-6},{26,51.9f,.02f},wp);for(int f=2;f<16;f++){float y=57.9f-f*3.55f;bounds({-.5f,y-1.65f,0},{26,y,.06f},tl[1+(f&1)]);for(int i=0;i<3;i++)bounds({3.f+i*7.5f+(f*37%5),y-1.6f,.05f},{3.8f+i*7.5f+(f*37%5),y-.1f,.12f},fr);}}
   // 圓標：扇形外環、白圓盤、藍色標記；以圓心為原點每公尺 40 像素；弧面斜看，寬度壓成 0.385
   const float S=40;const int W=680,H=560,cx=340,cy=215;Canvas c(W,H,0xff000000);
   for(int y=0;y<H;y++)for(int x=0;x<W;x++){float X=(x+.5f-cx)/S,Yy=(y+.5f-cy)/S,r=hypotf(X,Yy),a=atan2f(Yy,X);int col=-1;
     if(Yy>-1.5f&&r<8.2f&&r>5.1f){col=r>7.85f||r<5.35f?0xeef3f3:0xcfdadb;if(r<=7.85f&&r>=5.35f&&fabsf(fmodf(a+10,.155f)-.077f)<.10f/r)col=0x8b9ea4;}
     if(r<5.1f){col=0xf2f6f6;if(fabsf(r-3.9f)<.07f||fabsf(r-3.1f)<.06f)col=0xb4c3c6;if(r>4.95f)col=0x9fb0b4;}
     if(col>=0)c.put(x,y,col);}
   {int B=0x2b6496;auto P_=[&](float x,float y){return array<float,2>{cx+(x*1.75f-y*.55f)*S,cy+y*S};};auto L_=[&](float x0,float y0,float x1,float y1,float w_,int k){auto p=P_(x0,y0),q=P_(x1,y1);c.line(p[0],p[1],q[0],q[1],w_*S,k);};
L_(-.45f,-1.3f,-.70f,1.1f,.62f,B);L_(.70f,-1.1f,.45f,1.3f,.62f,B);L_(-.35f,-1.55f,1.05f,-1.75f,.40f,B);L_(-1.05f,1.75f,.35f,1.55f,.40f,B);L_(-1.15f,.45f,-.6f,.2f,.5f,B);L_(.6f,-.2f,1.15f,-.45f,.5f,B);L_(.10f,-.8f,-.10f,.8f,.30f,0xf2f6f6);}
   M m=c.material(.6f,0,0,0,15);Into g(GLASS);const float yt=64.2f+cy/S,yb=64.2f-(H-cy)/S;Local l(wallF({31.95f,0,-174.0f},{.9816f,0,.19f}));const float k=.385f;quadUV({-cx/S*k,yb,0},{(W-cx)/S*k,yb,0},{(W-cx)/S*k,yt,0},{-cx/S*k,yt,0},m);}}
 Seed sd(400);auto blk=[&](V o,float ang,float L,float D,float H,int col){Local l(yaw(ang,o));M w=mt(col,.85f,20,.4f),d=mt(mul(col,.45f),.5f,20);bounds({-L/2,-1,-D},{L/2,H,0},w);int nf=H/3.4f,nb=L/3.4f;for(int f=0;f<nf-1;f++)for(int i=0;i<nb;i++)if(rnd()<.9f)quadUV({-L/2+.6f+i*3.4f,2.6f+f*3.4f,.04f},{-L/2+2.9f+i*3.4f,2.6f+f*3.4f,.04f},{-L/2+2.9f+i*3.4f,4.2f+f*3.4f,.04f},{-L/2+.6f+i*3.4f,4.2f+f*3.4f,.04f},d);if(rnd()<.6f)bounds({-L*.2f,H,-D*.7f},{L*.1f,H+rnd(2,4),-D*.3f},w);};
 for(int i=0;i<16;i++)blk({-120+i*16.f+rnd(-3,3),0,-190-rnd(0,60)},rnd(-8,8),rnd(12,20),14,rnd(14,34),pick({0xc4c1b8,0xb3afa5,0xd2cfc6,0xa8a49c,0x9a8f82}));
 for(int i=0;i<12;i++)blk({-52-rnd(0,40),0,-20-i*16.f},90+rnd(-6,6),rnd(12,18),14,rnd(8,13),pick({0xc4c1b8,0xb3afa5,0xd2cfc6,0x8f8577,0x9a8f82}));
 if(!WALK)for(int i=0;i<14;i++)blk({-90+i*15.f,0,78+rnd(0,30)},180+rnd(-6,6),rnd(12,16),14,rnd(14,40),pick({0xc4c1b8,0xb3afa5,0xd2cfc6,0x8f8577,0x9a8f82}));
 if(!WALK)for(int i=0;i<7;i++)blk({60+rnd(0,30),0,50-i*11.f},-90+rnd(-6,6),rnd(12,16),14,rnd(20,45),pick({0xc4c1b8,0xb3afa5,0xd2cfc6,0x8f8577}));
}
// 月球氣球：月海輪廓、大坑、曲折裂谷、棕色大斑的方位與仰角由球面展開量得（世界方位，180＝南）；其餘坑洞與斑紋由雜訊產生。
// 十度一格的低頻色偏放在 data/moon.txt，只量到方位 180–310；背面（320 之後、95 之前）平滑過渡到無色偏，免得回頭看有一條直線分界。
M moonTex(){int w=4096,h=2048;Canvas c(w,h);struct Cr{V d;float r,k,s;};vector<Cr> cr;{Seed sd(1969);for(int i=0;i<5200;i++){V d=rndDir();float r=.0066f*powf(rnd(.02f,1),-.42f);float az=atan2f(d.x,-d.z)/deg,el=asinf(d.y)/deg;if(az<0)az+=360;
  float dens=.45f+.55f*smooth(-2,14,el)*smooth(222,240,az)+.45f*smooth(262,285,az)*smooth(0,-12,el);if(rnd()>dens)continue;cr.push_back({d,min(r,.034f),rnd(.35f,1),rnd(.45f,1)});}}
 static const float MP[22][2]={{236.5f,24},{232,16},{226.6f,13},{225.5f,6.4f},{220.7f,3.2f},{217.2f,0},{216.2f,-5},{212.9f,-9.6f},{210.2f,-13.5f},{203.8f,-19.1f},{196,-21},{189,-20},{185.4f,-16},{185,-8},{186.6f,4},{191.3f,10},{197.5f,16},{204.7f,24},{212,33},{222,42},{234,44},{240,36}};
 // 橢圓斑：方位、仰角、半寬、半高、旋轉、濃度、邊緣柔度
 const vector<array<float,7>> spot={{218.6f,-12.6f,2.7f,2.5f,0,.62f,.22f},{225.4f,-9.1f,1.3f,1.0f,0,.6f,.35f},{217.3f,-23.9f,1.4f,1.2f,0,.8f,.5f},{220.7f,-20.8f,.9f,.7f,0,.7f,.5f},{221.5f,-24.5f,1.6f,.8f,0,.35f,.7f},{234.7f,-12.8f,1.5f,1.1f,0,.22f,.4f},{236.7f,6.8f,2.1f,1.7f,0,.24f,.35f},{224.3f,15.3f,2.2f,1.9f,0,.45f,.4f},{245.0f,-28.6f,2.7f,3.9f,8,1.25f,.45f},{249.0f,-26.0f,2.5f,2.3f,0,1.15f,.45f},{247.2f,-28.6f,2.6f,2.4f,0,.95f,.5f},{245.4f,-22.2f,.9f,1.6f,-25,.75f,.6f},{247.6f,-23.0f,1.6f,.7f,30,.55f,.7f},{240.9f,-25.2f,.8f,.7f,0,.65f,.6f},{249.4f,-35.8f,2.4f,1.1f,0,.75f,.7f},{244.5f,-37.5f,2.f,.9f,0,.45f,.7f},{60,20,24,18,0,.6f,.6f},{30,-15,18,14,0,.5f,.6f},{340,25,16,14,0,.35f,.6f},{80,-20,12,10,0,.45f,.6f},{128,21,13,15,15,.5f,.6f},{118,-34,14,8,0,.45f,.6f},{152,4,8,6,0,.35f,.6f},{165,-25,9,7,0,.5f,.6f}};
 const vector<array<float,5>> lite={{201.1f,17.6f,2.6f,1.0f,1.f},{203.5f,18.8f,1.2f,2.f,.8f},{187.4f,1.0f,2.2f,4.5f,.7f},{209.9f,1.0f,.7f,.6f,.9f},{187.2f,9.0f,.6f,1.2f,.7f},{211.4f,-12.4f,.45f,.5f,.8f},{212.6f,-8.2f,.45f,.5f,.8f},{209.6f,-15.8f,.5f,.4f,.7f},{214.6f,-4.4f,.5f,.6f,.6f},{230,1.9f,4.0f,3.2f,.50f},{238.5f,11.8f,5,4,.32f},{251.9f,-3.3f,4.5f,4.5f,.45f},{258.4f,7.6f,6,4,.30f},{277.7f,8.8f,7,5,.35f},{261,-9.3f,6,4,.25f},{256,-18.5f,6,4,.30f},{205,-23,6,2.2f,.35f},{229,-14,3,4,.25f},{242,-24,2.2f,3.5f,.30f}};
 float T[8][14][3];for(auto&a:T)for(auto&b:a)for(float&v:b)v=1;{ifstream f("data/moon.txt");string ln;int r=0;while(r<8&&getline(f,ln)){if(ln.empty()||ln[0]=='#')continue;stringstream ss(ln);for(int k=0;k<14;k++)for(int q=0;q<3;q++)ss>>T[r][k][q];r++;}}
 vector<vector<int>> band(64);for(size_t i=0;i<cr.size();i++){float b=acosf(clamp(cr[i].d.y,-1.f,1.f));for(int k=0;k<64;k++){float y=(k+.5f)/64*PI;if(fabsf(y-b)<cr[i].r*2.2f+PI/64)band[k].push_back(i);}}
 vector<jthread> t;for(int k=0;k<10;k++)t.emplace_back([&,k]{for(int y=k;y<h;y+=10)for(int x=0;x<w;x++){float a=((x+.5f)/w-.5f)*TAU,b=(y+.5f)/h*PI;V d{sinf(b)*sinf(a),cosf(b),sinf(b)*cosf(a)};float az=atan2f(d.x,-d.z)/deg,el=90-b/deg;if(az<0)az+=360;float ce=max(.05f,cosf(el*deg));
  float n=fbm(d*3.1f+V{5,2,9},6),n2=fbm(d*9+V{1,8,3},5),n3=fbm(d*31+V{4,4,1},4),n4=fbm(d*90,3);
  auto E=[&](float A,float B,float ra,float re,float ro){float u=az-A;if(u>180)u-=360;if(u<-180)u+=360;u*=cosf(B*deg);float v=el-B,cs=cosf(ro*deg),sn=sinf(ro*deg);float X=(u*cs+v*sn)/ra,Y=(-u*sn+v*cs)/re;return sqrtf(X*X+Y*Y);};
  auto seg=[&](float A,float B,float A2,float B2,float wx,float wy){float ux=(az-A)*ce+wx,uy=el-B+wy,vx=(A2-A)*ce,vy=B2-B,t=sat((ux*vx+uy*vy)/(vx*vx+vy*vy));return hypotf(ux-vx*t,uy-vy*t);};
  // 月海：多邊形輪廓的有號距離加雜訊，內部平滑、只有淡淡直向條紋
  float mr=0;if(az>170&&az<255&&el>-32&&el<56){bool in=false;float ds=99;for(int i=0,j=21;i<22;j=i++){if((MP[i][1]>el)!=(MP[j][1]>el)&&az<(MP[j][0]-MP[i][0])*(el-MP[i][1])/(MP[j][1]-MP[i][1])+MP[i][0])in=!in;ds=min(ds,seg(MP[i][0],MP[i][1],MP[j][0],MP[j][1],0,0));}
   if(in)ds=-ds;ds+=(n2-.5f)*9+(n3-.5f)*7+(n4-.5f)*2.5f;mr=smooth(2.6f,-2.8f,ds)*(1-.42f*smooth(6,20,el)*smooth(214,226,az));}
  float sp=0,l=0;for(auto&q:spot){float r=E(q[0],q[1],q[2],q[3],q[4]);if(r>2.6f)continue;float z=min(1.f,q[2]/3);r+=(n2-.5f)*.9f*z*q[6]*2+(n3-.5f)*1.5f*q[6]+(n4-.5f)*.8f*q[6];sp=max(sp,q[5]*smooth(1+q[6],1-q[6]*1.1f,r));}
  for(auto&q:lite){float r=E(q[0],q[1],q[2],q[3],0);if(r<2.6f){r+=(n2-.5f)*1.1f+(n3-.5f)*1.6f;l=max(l,q[4]*smooth(1.5f,.35f,r));}}
  {static const float RL[8][2]={{248.6f,-17.2f},{244.2f,-17},{241.9f,-16.3f},{240.7f,-17.8f},{239,-19.9f},{237.8f,-22.7f},{235.1f,-27},{236.2f,-29.3f}},R2[5][2]={{235.2f,-18.4f},{234,-18.6f},{232.7f,-19.7f},{232.1f,-21.5f},{232.6f,-22.4f}},R3[2][2]={{231.4f,-24.7f},{230.2f,-26.1f}};
   if(az>226&&az<253&&el<-13&&el>-33){auto ln=[&](const float(*P)[2],int c,float wd,float k){float d=99;for(int i=0;i+1<c;i++)d=min(d,seg(P[i][0],P[i][1],P[i+1][0],P[i+1][1],(n4-.5f)*2.2f,(n3-.5f)*2.4f));sp=max(sp,k*smooth(wd*1.7f,wd*.3f,d+(n4-.5f)*.8f)*smooth(.24f,.40f,n3));};ln(RL,8,.46f,.62f);ln(R2,5,.42f,.62f);ln(R3,2,.3f,.45f);}}
  // 斑駁：橘褐底，淡紫白的雲霧狀斑，沿一個方向拉長的細條
  float st=fbm(V{d.x*13+d.z*4,d.y*52-d.x*9,d.z*13}+V{3,1,7},4),hz=fbm(d*5.6f+V{9,1,4},5),br=fbm(d*7.3f+V{2,7,5},5);float sv=fbm(V{d.x*34,d.y*7,d.z*34}+V{6,2,8},4),pale=sat(.60f*smooth(.42f,.72f,hz+.35f*(n3-.5f)+.25f*(sv-.5f))+.8f*l);
  float v=.66f+.20f*(n2-.5f)+.24f*(n3-.5f)+.22f*(n4-.5f)+.16f*(st-.5f)+.34f*(sv-.5f)+l*.12f;float brn=.40f*smooth(.44f,.72f,br)*(1-pale)*smooth(.35f,.6f,n3+.25f*(st-.5f));
  float pit=0;for(int i:band[min(63,int(b/PI*64))]){auto&q=cr[i];float r=dot(q.d,d);if(r<cosf(q.r*2.2f))continue;V dd=d-q.d;float e=acosf(min(1.f,r))/q.r;{float uy=dd.y/q.r,ux2=max(0.f,e*e-uy*uy);e=sqrtf(ux2/(q.s*q.s)+uy*uy);}e+=(n4-.5f)*.8f;float sh=dot(norm(dd+V{1e-6f,0,0}),norm(V{.3f,.75f,.1f}));if(e<1)pit=max(pit,q.k*(1-.6f*mr)*smooth(1,.55f,e)*(.30f+.70f*sat(.45f+.7f*sh)));else v+=q.k*.16f*expf(-(e-1)*4.5f)*(.35f-.75f*sh)*(1-.5f*mr);}
  v=sat(v);V tan_=V{.78f,.60f,.44f}*(.62f+.58f*v),lv=V{.87f,.735f,.65f}*(.66f+.52f*v),bw=V{.50f,.34f,.20f}*(.62f+.58f*v),ov=V{.52f,.395f,.26f}*(.80f+.30f*v+.22f*(sv-.5f)),dk{.37f,.215f,.075f};
  V col=ler(tan_,lv,.85f*pale);col=ler(col,bw,brn);col=ler(col,ov,mr*(1-.8f*sat(l*1.2f)));col=ler(col,V{.52f,.335f,.165f},pit*.66f);col=ler(col,ler(V{.52f,.335f,.155f},dk,sat((sp-.55f)*1.5f)),sat(sp*(1.f+1.5f*(n3-.5f)+.7f*(n2-.5f))));
  {float fx=clamp((az-180)/10,0.f,12.999f),fy=clamp((30-el)/10,0.f,6.999f);int i=fx,j=fy;fx-=i;fy-=j;float bk=0;if(az<180||az>320){float u=az<180?180-az:0,w2=az>320?az-320:0;i=az<180?0:12;fx=az<180?0:1;bk=smooth(85,135,u)+smooth(0,40,w2);}float q[3];for(int k=0;k<3;k++)q[k]=ler(ler(T[j][i][k],T[j][i+1][k],fx),ler(T[j+1][i][k],T[j+1][i+1][k],fx),fy)*(1-bk)+bk;col=V{col.x*q[0],col.y*q[1],col.z*q[2]};}
  c.pix[y*w+x]=color(col);}});t.clear();return c.material(.55f,0,0,0,12);}
void moon(){
 V C{-1.638f,4.735f,-28.107f};float R=2.315f;M m=moonTex();int p=newPart();{Into i(p);ball(O,{R,R,R},m,200,100);}insts.push_back({F{C},p,1});
 M c=mt(0xaaabaa,.85f,3,.45f,.5f,3.4f,1.7f),dk=mt(0x777a78,.8f,3,.5f),st=mt(0x9a9c98,.4f,11,.2f);bounds({-3.75f,.2f,-31.7f},{1.0f,2.02f,-25.75f},c);bounds({-3.75f,2.02f,-31.7f},{1.0f,2.27f,-25.95f},dk);bounds({-3.98f,2.25f,-31.9f},{1.25f,2.66f,-25.45f},c);rod(C-Y*(R+.05f),C-Y*(R-.25f),1.0f,dk,40);
 for(int i=0;i<6;i++){float a=i*TAU/6+.3f;V q=C+V{cosf(a)*R*.62f,-R*.80f,sinf(a)*R*.62f};rod(q,V{C.x+cosf(a)*2.0f,2.66f,C.z+sinf(a)*2.0f},.006f,st,5);}
}
