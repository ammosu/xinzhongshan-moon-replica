#pragma once
// R9 出口：西牆斜窗、南側斜頂、弧形雨遮與天窗、出入口、電梯塔、左側矮牆與通風百葉
#include "lift.hpp"
struct Loop{vector<V> p;}; // 封閉曲線，依繞中心角度取樣
vector<V> ringAt(vector<V> k,V c,int n){k.push_back(k[0]);auto d=curve(k,10);d.pop_back();vector<pair<float,V>> a;for(auto&q:d)a.push_back({atan2f(q.x-c.x,q.z-c.z),q});sort(a.begin(),a.end(),[](auto&x,auto&y){return x.first<y.first;});vector<V> o;for(int i=0;i<n;i++){float t=-PI+TAU*(i+.5f)/n;size_t j=0;while(j<a.size()&&a[j].first<t)j++;auto A=a[(j+a.size()-1)%a.size()],B=a[j%a.size()];float ta=A.first,tb=B.first;if(ta>t)ta-=TAU;if(tb<t)tb+=TAU;o.push_back(ler(A.second,B.second,(t-ta)/max(1e-5f,tb-ta)));}return o;}
void loft(const vector<V>&a,const vector<V>&b,M m,V toward){int n=a.size();auto nor=[&](int i){V t=(a[(i+1)%n]-a[(i+n-1)%n])+(b[(i+1)%n]-b[(i+n-1)%n]);V k=norm(cross(t,b[i]-a[i]));if(dot(k,toward-a[i])<0)k=-k;return k;};for(int i=0;i<n;i++){int j=(i+1)%n;V ni=nor(i),nj=nor(j);quad({a[i],0,ni,0},{a[j],0,nj,0},{b[j],0,nj,1},{b[i],0,ni,1},m);}}
int GLASS=0,DECAL=0; // 玻璃；地面汙漬貼片（只有直視光線看得到）
const V WO{-5.25f,0,-34.7f},WE{-.1297f,0,-.99155f},WN{-.99155f,0,.1297f};   // 西牆：原點、往北方向、朝外法線
V W(float s,float y,float d=0){return WO+WE*s+Y*y+WN*d;}
const float BW=11.1f; // 書街橫幅寬（公尺），s 由 -1.8 起
#ifdef ROUTE
extern const char*EXIT_NO;
#define EXIT_TXT EXIT_NO
#else
#define EXIT_TXT "R9"
#endif
Canvas bookSign(int w,int h){ // 書街橫幅：上段深色玻璃、中段灰藍貼膜與白字、兩端書頁圖案；最高位元組＝透明度。座標由 662、700、880 三格投到牆面讀得
 const u32 CLR=0xff000000;Canvas c(w,h,CLR);float px=w/BW;auto X=[&](float s){return w-(s+1.8f)*px;};auto Yy=[&](float y){return (5.2f-y)*px;}; // s 往北＝畫面左
 auto S=[&](int x){return (w-x-.5f)/px-1.8f;};auto H=[&](int y){return 5.2f-(y+.5f)/px;};auto bot=[](float s){return ler(3.21f,3.13f,sat((s+1.2f)/7.f));};auto top=[](float s){return ler(4.23f,4.15f,sat(s/6.5f));};
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){float s=S(x),v=H(y);if(v>top(s)){float n=vnoise({s*1.3f,v*2.f,1});c.pix[y*w+x]=(u32(105)<<24)|u32(mul(0x46595c,.75f+.6f*n));}else if(v>bot(s)){float t=(top(s)-v)/(top(s)-bot(s));c.pix[y*w+x]=mul(0x7f97a6,1.05f-.12f*t+.05f*(vnoise({s*.9f,v,4})-.5f));}}
 auto in=[](const Poly&p,float x,float y){return inside(p,x,y);};auto stroke=[&](vector<P2> k,float r0,float r1,int col,float a0,float a1){int n=k.size()-1;for(int i=0;i<=360;i++){float t=i/360.f;P2 q[4];for(int j=0;j<=n;j++)q[j]=k[j];for(int m=n;m>0;m--)for(int j=0;j<m;j++)q[j]={ler(q[j][0],q[j+1][0],t),ler(q[j][1],q[j+1][1],t)};float X1=X(q[0][0]),Y1=Yy(q[0][1]),r=ler(r0,r1,t)*px,a=ler(a0,a1,t);for(int yy=int(Y1-r-1);yy<=Y1+r+1;yy++)for(int xx=int(X1-r-1);xx<=X1+r+1;xx++)if(xx>=0&&yy>=0&&xx<w&&yy<h&&!(c.pix[yy*w+xx]>>24)){float d=hypotf(xx-X1,yy-Y1);c.put(xx,yy,col,a*sat(1-d/(r+.6f)));}}};
 // 北端海報：翻開的書頁、放射頁緣、右側亮邊
 const Poly np={{9.3f,4.95f},{6.89f,4.95f},{6.86f,4.87f},{6.55f,4.17f},{6.24f,3.36f},{6.19f,3.14f},{9.3f,3.14f}};
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){float s=S(x),v=H(y);if(!in(np,s,v))continue;float t=sat((4.9f-v)/1.75f),l=sat((s-7.5f)/1.4f),f=vnoise({s*2.2f+v*1.1f,v*2.6f-s*1.2f,7}),g=vnoise({s*5.f+v*3,v*3.f,9});float k=l>0?.70f-.85f*t+.38f*l+.55f*(f-.5f)+.14f*(g-.5f):.34f-.30f*t+.20f*(g-.5f);c.pix[y*w+x]=mixc(0x1b2c37,0x8fabb2,sat(k));}
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){float s=S(x),v=H(y);const Poly pg={{6.95f,4.95f},{6.86f,4.87f},{6.55f,4.17f},{6.24f,3.36f},{6.19f,3.14f},{6.52f,3.14f},{6.80f,4.0f},{6.97f,4.68f},{7.12f,4.92f}};if(in(pg,s,v)){float e=ler(6.19f,6.86f,sat((v-3.14f)/1.73f));c.pix[y*w+x]=mixc(0x2a3d47,0x7d99a2,sat(1-(s-e)/.34f)*.75f);}}
 {Seed sd(92);for(int i=0;i<34;i++){float b=rnd(),k=rnd();int col=mixc(0x24363f,0xe4eef0,k);float u=ler(8.27f,7.72f,b);stroke({{7.68f-.05f*b,4.90f},{7.80f-.08f*b,4.45f},{u,4.02f}},.010f,rnd(.012f,.03f),col,.75f,.55f);stroke({{u,4.02f},{u-.05f,3.6f},{u-rnd(.05f,.18f),3.16f}},.012f,.03f,col,.45f,0);}
  for(int i=0;i<78;i++){float b=powf(rnd(),.8f),k=powf(rnd(),1.5f);int col=mixc(0x20323c,0xeef4f4,k);stroke({{ler(7.66f,7.20f,b),4.92f},{ler(7.60f,6.92f,b),4.52f},{ler(7.50f,6.98f,b),3.9f},{ler(7.42f,6.62f,b),3.14f}},rnd(.004f,.013f),rnd(.01f,.03f),col,.8f,.0f);}}
 stroke({{7.22f,4.92f},{6.99f,4.68f},{7.01f,4.50f}},.03f,.018f,0xc9d8db,.6f,.35f);stroke({{7.67f,4.90f},{7.80f,4.50f},{8.27f,3.99f}},.016f,.022f,0xeef5f5,1,.95f);stroke({{8.27f,3.99f},{8.12f,3.6f},{7.95f,3.2f}},.016f,.03f,0xbcd0d4,.7f,.1f);stroke({{6.86f,4.90f},{6.56f,4.2f},{6.26f,3.42f}},.014f,.030f,0xe8f1f2,.95f,.85f);
 for(int i=0;i<8;i++)stroke({{8.62f+.02f*i,4.36f-.035f*i},{7.55f,5.02f-.085f*i},{6.80f,4.62f-.12f*i},{i<1?6.42f:6.08f+.03f*i,4.08f-.125f*i}},.0024f,.0032f,0xc9d8dc,.30f,.75f);
 const int wt=0xeef3f4;auto P=[&](vector<P2> q){vector<pair<float,float>> o;for(auto&k:q)o.push_back({X(k[0]),Yy(k[1])});c.poly(o,wt);};
 P({{8.29f,3.96f},{8.19f,3.95f},{7.72f,3.44f},{7.76f,3.35f},{7.80f,3.38f},{8.28f,3.85f}});P({{7.77f,3.90f},{7.68f,3.84f},{7.67f,3.33f},{7.77f,3.36f}});P({{8.21f,3.40f},{7.72f,3.44f},{7.67f,3.33f},{8.16f,3.31f}});
 // 南端海報：鋸齒邊的白色書疊、深色書脊、白色斜線與弧線
 const Poly win={{.55f,5.0f},{.09f,4.95f},{-.28f,4.77f},{-.48f,4.60f},{-.66f,4.30f},{-.99f,3.66f},{-1.25f,3.2f},{.95f,3.2f},{.95f,5}};
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){float s=S(x),v=H(y);if(s>.9f||s<-1.3f)continue;auto set=[&](int col){c.pix[y*w+x]=col;};float tooth=.045f*fabsf(v/.075f-floorf(v/.075f)-.5f)*2;
   const Poly bx={{.46f,4.42f},{.46f,4.74f},{.30f,4.77f},{.02f,4.97f},{-.30f,4.97f},{-.62f,4.5f},{-.09f,4.42f}},rb={{-.30f,4.80f},{.06f,4.38f},{.19f,4.14f},{.06f,3.95f},{-.30f,4.08f},{-.72f,4.24f},{-.66f,4.55f}},sm={{.60f,3.86f},{.34f,3.86f},{.20f,4.05f},{.22f,4.18f},{.40f,4.10f}};
   if(in(bx,s-(s>.3f?tooth:0),v)){float q=vnoise({s*7+v*9,v*3,2});set(mixc(0x8fa6b4,0xdfe9ee,sat(.35f+.8f*q)));}if(in(sm,s-(s>.33f?tooth:0),v))set(mixc(0x90aabb,0xd4e2ea,sat((s-.2f)/.35f)));if(in(rb,s,v)){float q=sat((s+.72f)/.9f);float r=.5f+.5f*sinf((s*2.0f+v*1.7f)*9.f);set(mixc(0x182631,0x8ba6b5,sat(.12f+.55f*r*q)));}}
 for(int i=0;i<6;i++)stroke({{.05f,3.98f-.055f*i+.15f},{-.35f,4.26f-.055f*i},{-1.0f,3.92f-.05f*i}},.004f,.006f,0xd3dfe4,.55f,.75f);
 stroke({{-.74f,4.17f},{.70f,3.70f}},.045f,.030f,0x15222b,.85f,.8f);stroke({{-.74f,4.21f},{.72f,3.75f}},.022f,.022f,wt,1,1);
 // 中文大字與英文
 {const char*z[]={"中","山","地","下","書","街"};for(int i=0;i<6;i++)c.text(X(array<float,6>{6.91f,6.47f,5.94f,5.44f,4.95f,4.42f}[i]),Yy(3.61f),.43f*px,z[i],0xf0f4f4,HEI_LIGHT,1.f);}
 c.text(X(3.66f),Yy(3.67f),.245f*px,"Underground  Book  Street",0xeef2f2,7,1.0f);c.text(X(2.50f),Yy(3.39f),.20f*px,"地下 ‧ 閱讀 ‧ 丰聚落",0xeef2f2,HEI_MED,1.0f);
 for(auto&p:c.pix)if((p>>24)==0)p=p&0xffffff;return c;}
void exitHall(){
 M wall(0xa5a4a3,.7f,0,0,0,2,1.3f,.24f,.5f,.5f),panel_(0xc0bbbd,.7f,0,0,0,2,1.65f,.50f,.6f,.7f),lower(0xbbbdc3,.7f,0,0,0,2,1.5f,.38f,.6f,.12f),inner(0x84857b,.7f,0,0,0,2,1,.25f,.5f,.2f),smoothc=mt(0xaab1a7,.8f,3,.12f),soff=mt(0x858a88,.8f,3,.16f),joint=mt(0x2a2826,.9f),fr=mt(0x4c5054,.4f,11,.3f,.0f),steel=mt(0xa8a6a0,.32f,10,.5f,0,0,0,1),dark=mt(0x1c272b,.8f),gk_=mt(0x0e0f10,.9f),trim=mt(0xc6cbc3,.8f,3,.08f);
 const float T=.34f;
 vector<P2> top={{-2.1f,2.2f},{-1.95f,2.5f},{-1.5f,3.37f},{-1.05f,4.28f},{-.6f,4.94f},{-.15f,5.22f},{.5f,5.39f},{1.2f,5.44f},{3.4f,5.53f},{7,5.56f},{9.5f,5.54f},{10.6f,5.60f},{11.5f,5.66f},{12.2f,5.68f},{13,5.66f}},
  wt={{-1.75f,2.45f},{-1.47f,3.07f},{-1.11f,3.65f},{-.79f,4.21f},{-.57f,4.53f},{-.37f,4.76f},{-.08f,4.93f},{.24f,5.03f},{.8f,5.10f},{1.24f,5.12f},{3.47f,5.07f},{9.22f,4.90f}},
  op={{.6f,10.32f},{.8f,10.22f},{.96f,10.14f},{1.12f,10.09f},{1.32f,10.08f},{1.5f,10.11f},{1.74f,10.18f},{2.1f,10.29f},{2.47f,10.42f},{2.84f,10.55f},{3.14f,10.69f},{3.47f,10.84f},{3.84f,10.93f},{3.96f,11.0f},{4.11f,11.13f},{4.21f,11.21f},{4.30f,11.30f},{4.43f,11.46f},{4.58f,11.67f},{4.73f,11.93f},{4.86f,12.20f},{4.96f,12.44f}},
  tj={{3.7f,T},{4.0f,.30f},{4.2f,.24f},{4.3f,.26f},{4.43f,.34f},{4.58f,.48f},{4.73f,.49f},{4.86f,.47f},{4.96f,.30f}}; // 洞口側壁厚度隨高度變
 auto wb=[](float s){return 2.42f-.0182f*(s+1.75f);};auto side=[&](float s0,float s1,float a0,float a1,float b0,float b1,M m){ // 內外兩面
   for(float d:{0.f,-T}){V n=d<0?-WN:WN;quad({W(s0,a0,d),0,n,0},{W(s1,a1,d),0,n,0},{W(s1,b1,d),0,n,0},{W(s0,b0,d),0,n,0},d<0?inner:m);}};
 // 窗下牆：接縫 y 約 2.22 以下較亮
 for(float s=-3;s<9.21f;s+=.25f){float e=min(9.22f,s+.25f);side(s,e,W(s,0).y+gA(W(s,0).x,W(s,0).z)-.05f,gA(W(e,0).x,W(e,0).z)-.05f,wb(s),wb(e),lower);}
 // 窗頂到牆頂
 {vector<float> S;for(float s=-2.1f;s<9.22f;s+=.1f)S.push_back(s);S.push_back(9.22f);for(size_t i=0;i+1<S.size();i++){float a=S[i],b=S[i+1];auto lo=[&](float s){return s<-1.75f?min(wb(s),lut(top,s)):lut(wt,s);};side(a,b,lo(a),lo(b),lut(top,a),lut(top,b),wall);}}
 // 窗左緣到開口
 {auto L=[&](float y){return y<2.24f?9.22f:y<4.9f?ler(8.77f,9.22f,(y-2.24f)/2.66f):9.22f;};for(float y=.6f;y<4.955f;y+=.07f){float z=min(4.96f,y+.07f);M m=y<2.20f?lower:panel_;float ty=lut(tj,y),tz=lut(tj,z);for(int k=0;k<2;k++){float d=k?-ty:0.f,e=k?-tz:0.f;V n=k?-WN:WN;quad({W(L(y),y,k?-T:0),0,n,0},{W(lut(op,y),y,d),0,n,0},{W(lut(op,z),z,e),0,n,0},{W(L(z),z,k?-T:0),0,n,0},k?inner:m);}
   V a=W(lut(op,y),y),b=W(lut(op,z),z),n=norm(cross(b-a,WN));if(dot(n,WE)<0)n=-n;quad({a,0,n,0},{b,0,n,0},{b-WN*tz,0,n,0},{a-WN*ty,0,n,0},y<2.2f?lower:panel_);}
  for(float s=9.22f;s<12.4f;s+=.1f){float e=min(12.41f,s+.1f);side(s,e,4.96f,4.96f,lut(top,s),lut(top,e),wall);}
  // 上梁與下牆板的接縫、窗臺線
  auto seam=[&](vector<P2> q,float w_=.0045f,M jm=mt(0x4a4643,.9f)){for(size_t i=0;i+1<q.size();i++){V a=W(q[i][0],q[i][1],.002f),b=W(q[i+1][0],q[i+1][1],.002f),u=norm(cross(b-a,WN))*w_;face(a-u,b-u,b+u,a+u,jm);}};seam({{9.22f,4.88f},{9.9f,4.86f},{11.09f,4.92f},{11.3f,4.92f},{11.45f,4.88f},{11.56f,4.78f},{11.62f,4.62f},{11.63f,4.50f}});seam({{8.77f,2.235f},{9.5f,2.225f},{10.33f,2.225f}},.003f,mt(0x6f6a66,.9f));for(float s:{.55f,4.1f,7.6f})seam({{s,wb(s)},{s,W(s,0).y+.95f}},.003f,mt(0x7a7672,.9f));}
 // R9 牌：貼在西牆上段的圓角深色板
 {const int PW=760,PH=490;Canvas c(PW,PH,0xff000000);auto rr=[&](int in,int col){const int r=112-in;for(int y=in;y<PH-in;y++)for(int x=in;x<PW-in;x++){float dx=0,dy=0;if(x>PW-in-r&&y<in+r)dx=x-(PW-in-r),dy=in+r-y;if(x<in+r&&y>PH-in-r)dx=in+r-x,dy=y-(PH-in-r);if(dx*dx+dy*dy<=r*r)c.put(x,y,col);}};rr(0,0xa9a7a8);rr(5,0x776b70); // 右上、左下圓角
  c.fx.bold=.035f;for(int dx=-5;dx<=5;dx+=5)for(int dy=-5;dy<=5;dy+=5)c.text(58+dx,288+dy,300,EXIT_TXT,0xe9cfc4,1,1.0f);c.text(58,288,300,EXIT_TXT,0xf2604e,1,1.0f);c.fx={};c.fill(52,312,678,5,0xd9c4bc);c.text(50,395,72,"中山地下街",0xe6dcd6,HEI_MED);c.text(50,447,46,"Zhongshan Metro Mall",0xe6dcd6,1,1.0f);
  M m=c.material(.5f,0,0,0,15);Into g(GLASS);quadUV(W(10.85f,4.26f,.012f),W(9.9f,4.26f,.012f),W(9.9f,4.87f,.012f),W(10.85f,4.87f,.012f),m);}
 quad({W(8.72f,2.15f,-.004f),0,WN,0},{W(9.3f,2.15f,-.004f),0,WN,0},{W(9.3f,2.33f,-.004f),0,WN,0},{W(8.785f,2.33f,-.004f),0,WN,0},panel_);
 // 窗洞內側
 {vector<V> h;for(auto&q:wt)h.push_back(W(q[0],q[1]));h.push_back(W(8.77f,2.235f));h.push_back(h[0]);for(size_t i=0;i+1<h.size();i++)face(h[i],h[i+1],h[i+1]-WN*T,h[i]-WN*T,wall);
  // 玻璃（貼膜紋理）、窗框、百葉
  int tw=3330,th=960;Canvas c=bookSign(tw,th);M film=c.material(.1f,0,0,0,15);mats[film.id].col=rgb(0xccd7df);auto uv=[&](float s,float y){return P2{1-(s+1.8f)/BW,(5.2f-y)/(BW*th/tw)};};
  {Into g(GLASS);float d=-.022f;for(float s=-1.75f;s<9.21f;s+=.1f){float e=min(9.22f,s+.1f);auto lo=[&](float q){return q<8.77f?wb(q):ler(2.24f,4.9f,(q-8.77f)/.45f);};auto Vt=[&](float q,float y){auto t=uv(q,y);return Vertex{W(q,y,d),t[0],WN,t[1]};};quad(Vt(s,lo(s)),Vt(e,min(lo(e),lut(wt,e))),Vt(e,lut(wt,e)),Vt(s,lut(wt,s)),film);}}
  // 玻璃直接對接：細黑縫、上下兩處夾具；下緣細框、上緣黑縫
  M sm_=mt(0x24272a,.5f),gk=mt(0x0e0f10,.9f);for(float s:{.03f,1.45f,2.87f,4.40f,5.97f,7.40f}){auto at=[&](float y){return s+(y-3.2f)*.18f;};float y0=wb(s)+.02f,y1=min(lut(wt,at(4.9f)),4.95f);V a=W(at(y0),y0,-.016f),b=W(at(y1),y1,-.016f);beam(a,b,.017f,.016f,sm_,0,WE);for(float y:{4.19f,3.06f}){V p=W(at(y)+.012f,y-.05f,-.010f);beam(p,p+(b-a)*(.11f/len(b-a)),.045f,.03f,sm_,.002f,WE);}}
  for(float s=-1.7f;s<8.7f;s+=.25f){float e=min(8.77f,s+.25f);beam(W(s,wb(s)+.018f,-.012f),W(e,wb(e)+.018f,-.012f),.035f,.03f,fr,0,WN);}
  for(size_t i=0;i+1<wt.size();i++)beam(W(wt[i][0],wt[i][1]-.012f,-.02f),W(wt[i+1][0],wt[i+1][1]-.012f,-.02f),.03f,.03f,gk,0,WN);beam(W(9.21f,4.87f,-.02f),W(8.78f,2.27f,-.02f),.022f,.03f,sm_,0,WN);
  M bl=mt(0xf2f6f4,.6f);{Seed sd(5);for(int i=0;i<27;i++){float f=i/27.f;for(float s=-1.45f;s<8.7f;s+=.42f){float e=min(8.765f,s+.42f);auto yy=[&](float q){return wb(q)+.06f+f*(ler(.92f,.78f,sat(q/9.f)))+.004f*sinf(q*3+i);};if(yy(s)>lut(wt,s)-.05f)continue;V a=W(s,yy(s),-.055f),b=W(e,yy(e),-.055f),n=norm(WN*.55f+Y*.8f)*.0125f,t=norm(WN*.38f-Y*.92f)*.0128f;(void)n;face(a-t,b-t,b+t,a+t,bl);}}}}
 // 南側斜頂：西牆頂緣輪廓往東南方向拉伸
 {V e=norm(V{5,0,-1.1f});float L=5.6f;vector<P2> pf={{-3.4f,.6f},{-2.6f,1.6f},{-2.1f,2.2f},{-1.95f,2.5f},{-1.5f,3.37f},{-1.05f,4.28f},{-.6f,4.94f},{-.15f,5.22f},{.5f,5.39f},{1.2f,5.44f},{3.4f,5.53f}};int n=pf.size();vector<Vertex> A,B;for(int i=0;i<n;i++){P2 a=pf[max(0,i-1)],b=pf[min(n-1,i+1)];V t=W(b[0],b[1])-W(a[0],a[1]),nn=norm(cross(t,e));if(nn.y<0)nn=-nn;V p=W(pf[i][0],pf[i][1]);A.push_back({p,0,nn,0});B.push_back({p+e*L,1,nn,0});}M so(0x9b9794,.7f,0,0,0,2,1,.28f,.5f,.5f);for(int i=0;i+1<n;i++)quad(A[i],B[i],B[i+1],A[i+1],so);
  // 平屋頂
  auto R=[&](float s){return V{ler(-.2f,-1.9f,(s+.0f)/12),0,W(s,0).z};};for(float s=3.4f;s<10.2f;s+=.5f){V a=W(s,lut(top,s)),b=W(min(10.4f,s+.5f),lut(top,s+.5f)),c=R(s+.5f),d=R(s);c.y=d.y=5.5f;face(a,b,c,d,so);}}
 // ── 雨遮：外緣、下唇、天窗口三圈 ──
 {V C{-4.4f,0,-47.4f};const int N=160;
  vector<V> lipK={{-5.46f,4.26f,-45.44f},{-5.17f,4.25f,-45.20f},{-4.83f,4.24f,-44.99f},{-4.40f,4.15f,-44.91f},{-4.10f,4.04f,-44.98f},{-3.79f,4.02f,-45.01f},{-3.28f,4.04f,-45.09f},{-2.78f,4.09f,-45.38f},{-2.50f,4.23f,-45.89f},{-2.36f,4.42f,-46.41f},{-2.22f,4.62f,-46.82f},{-2.09f,4.79f,-47.14f},{-2.07f,4.94f,-47.54f},{-2.20f,5.04f,-48.12f},{-2.59f,5.14f,-48.90f},{-2.95f,5.29f,-49.77f},{-3.49f,5.33f,-50.40f},{-4.27f,5.23f,-50.30f},{-5.00f,5.10f,-49.93f},{-5.63f,5.01f,-49.46f},{-6.20f,5.02f,-48.93f},{-6.50f,5.02f,-48.20f},{-6.46f,4.96f,-47.39f},{-6.25f,4.80f,-46.60f},{-5.83f,4.49f,-45.95f}},
   outK={{-6.34f,3.84f,-45.40f},{-6.37f,3.96f,-45.65f},{-6.41f,4.11f,-45.77f},{-6.46f,4.21f,-45.85f},{-6.457f,4.30f,-45.94f},{-6.399f,4.43f,-46.107f},{-6.288f,4.58f,-46.334f},{-6.311f,4.73f,-46.593f},{-6.366f,4.86f,-46.858f},{-6.604f,4.92f,-46.978f},{-6.882f,4.955f,-47.019f},{-6.97f,5.13f,-47.72f},{-7.03f,5.16f,-48.35f},{-6.96f,5.14f,-49.02f},{-6.65f,5.18f,-49.77f},{-5.86f,5.10f,-50.61f},{-4.60f,5.24f,-51.0f},{-3.40f,5.36f,-51.10f},{-2.50f,5.38f,-50.60f},{-1.85f,5.38f,-49.80f},{-1.50f,5.27f,-48.90f},{-1.50f,5.12f,-48.37f},{-1.62f,4.96f,-47.90f},{-1.86f,4.78f,-47.50f},{-1.93f,4.60f,-47.10f},{-1.97f,4.42f,-46.75f},{-1.95f,4.22f,-46.30f},{-1.90f,4.00f,-45.80f},{-1.89f,3.80f,-45.44f},{-3.00f,3.82f,-45.23f},{-4.90f,3.84f,-44.88f},{-6.24f,3.86f,-44.64f}},
   glK={{-4.35f,5.677f,-50.49f},{-4.91f,5.564f,-50.24f},{-5.40f,5.458f,-49.96f},{-5.79f,5.357f,-49.59f},{-6.10f,5.265f,-49.17f},{-6.30f,5.184f,-48.73f},{-6.41f,5.116f,-48.27f},{-6.44f,5.061f,-47.82f},{-6.38f,5.020f,-47.39f},{-6.26f,4.993f,-46.98f},{-6.07f,4.979f,-46.60f},{-5.83f,4.977f,-46.27f},{-5.54f,4.989f,-45.97f},{-5.19f,5.012f,-45.71f},{-4.79f,5.048f,-45.51f},{-4.35f,5.103f,-45.39f},{-3.88f,5.174f,-45.40f},{-3.39f,5.253f,-45.44f},{-2.98f,5.346f,-45.71f},{-2.82f,5.427f,-46.22f},{-2.80f,5.485f,-46.70f},{-2.72f,5.538f,-47.07f},{-2.70f,5.580f,-47.43f},{-2.70f,5.620f,-47.77f},{-2.67f,5.666f,-48.14f},{-2.73f,5.702f,-48.54f},{-2.83f,5.736f,-48.97f},{-3.04f,5.753f,-49.41f},{-3.24f,5.799f,-50.09f},{-3.70f,5.794f,-50.66f}}; // 天窗玻璃下緣：1072–1199 共 18 格輪廓擬合成一個斜面上的平滑曲線（中位數約 1.7 px）
  auto lip=ringAt(lipK,C,N),out=ringAt(outK,C,N),gt=ringAt(glK,C,N);auto gy=[](float x,float z){return 5.351f+.151f*(x+4.35f)-.1127f*(z+47.6f);};vector<V> l2=lip,o2=out,topo=out,o3=out,gl=gt;
  for(int i=0;i<N;i++){V d=norm(V{gt[i].x-C.x,0,gt[i].z-C.z});float a=atan2f(d.x,-d.z)*57.3f,h=smooth(8,50,a)*(1-smooth(62,104,a));gl[i]=gt[i]-d*(.010f-.27f*h)-Y*(.014f+.11f*h);} // 東北側混凝土內緣比玻璃退後一截，露出受光的斜窗臺
  V in{C.x,3.2f,C.z};
  // 唇緣倒角（亮邊）；天窗玻璃略往南傾
  for(int i=0;i<N;i++){V d=norm(V{lip[i].x-C.x,0,lip[i].z-C.z});l2[i]=lip[i]+d*.014f-Y*.030f;o2[i]=out[i];{float R0=hypot(out[i].x-C.x,out[i].z-C.z),R1=max(hypot(lip[i].x-C.x,lip[i].z-C.z),hypot(gl[i].x-C.x,gl[i].z-C.z))+.22f,k=out[i].x<-6.3f?1.f:max(1.f,R1/R0);o3[i]=V{C.x+(out[i].x-C.x)*k,out[i].y,C.z+(out[i].z-C.z)*k};topo[i]=o3[i];}topo[i].y=5.88f;}
  // 內錐：唇緣 → 天窗，略帶弧度
  const int K=8;vector<vector<V>> cone(K+1,lip);for(int k=0;k<=K;k++)for(int i=0;i<N;i++){float t=float(k)/K,h=sinf(t*PI/2),e=1-cosf(t*PI/2);V q=ler(lip[i],gl[i],0);q.x=ler(lip[i].x,gl[i].x,ler(t,e,.55f));q.z=ler(lip[i].z,gl[i].z,ler(t,e,.55f));q.y=ler(lip[i].y,gl[i].y,ler(t,h,.35f));cone[k][i]=q;}
  for(int k=0;k<K;k++)loft(cone[k],cone[k+1],smoothc,in);loft(lip,l2,trim,V{C.x,0,C.z});loft(l2,o2,soff,V{C.x,-3,C.z});loft(gl,gt,M(0xb0baa9,.8f,0,.022f,0,19),in);
  // 外側立面（西側接牆頂 5.6；電梯塔側埋入塔體）與頂面
  loft(o2,o3,soff,V{C.x,-3,C.z});
  // 外緣法線取水平切線（平滑），與西牆共面的一段直接用牆的法線並退到牆後，避免交錯出直條
  auto fd=[&](int i){return dot(out[i]-WO,WN);};auto fs=[&](int i){return dot(out[i]-WO,WE);};auto fn=[&](int i){V t=out[(i+4)%N]-out[(i+N-4)%N];t.y=0;V n=norm(cross(t,Y));if(dot(n,V{out[i].x-C.x,0,out[i].z-C.z})<0)n=-n;float k=fs(i)>10.6f?1-smooth(.02f,.22f,fabsf(fd(i))):0;return norm(ler(n,WN,k));};auto fo=[&](int i){return fs(i)>10.6f&&fs(i)<12.36f&&fabsf(fd(i))<.03f?-.014f-fd(i):.001f;};
  for(int i=0;i<N;i++){int j=(i+1)%N;V n1=fn(i),n2=fn(j),o1=n1*fo(i),o2_=n2*fo(j);quad({o3[i]+o1,0,n1,0},{o3[j]+o2_,0,n2,0},{topo[j]+o2_,0,n2,1},{topo[i]+o1,0,n1,1},wall);face(topo[i],topo[j],gt[j],gt[i],wall);}
  // 天窗：霧玻璃與骨架
  // 五塊玻璃由四道扇形骨架分開（把原片攤到玻璃斜面上讀得端點），各塊透光色略有不同
  {const float bm[4][4]={{-6.60f,-48.11f,-3.13f,-49.61f},{-6.60f,-47.16f,-2.76f,-48.56f},{-6.60f,-46.40f,-2.76f,-47.56f},{-6.60f,-45.91f,-2.80f,-46.65f}};const int tc[5]={0x8aa8a9,0x8ea7a4,0x97aeb9,0x8fafab,0x97b0b0};auto G=[&](P2 q){return V{q[0],gy(q[0],q[1]),q[1]};};auto sd=[&](int k,P2 q){auto*b=bm[k];return (q[1]-b[1])*(b[2]-b[0])-(q[0]-b[0])*(b[3]-b[1]);};
   auto clip=[&](Poly g,int k,float s){Poly o;for(size_t i=0;i<g.size();i++){P2 a=g[i],b=g[(i+1)%g.size()];float x=sd(k,a)*s,y=sd(k,b)*s;if(x>=0)o.push_back(a);if((x>=0)!=(y>=0)){float t=x/(x-y);o.push_back({ler(a[0],b[0],t),ler(a[1],b[1],t)});}}return o;};
   Poly g;for(auto&q:gt)g.push_back({q.x,q.z});for(int i=0;i<5;i++){Poly q=g;if(i>0)q=clip(q,i-1,1);if(i<4)q=clip(q,i,-1);if(q.size()<3)continue;P2 c{0,0};for(auto&e:q)c[0]+=e[0]/q.size(),c[1]+=e[1]/q.size();M mk=mt(tc[i],.25f,21,.40f);for(size_t j=0;j<q.size();j++)triangle({G(c),0,Y,0},{G(q[j]),0,Y,0},{G(q[(j+1)%q.size()]),0,Y,0},mk);}
   M sk=mt(0x2e3233,.6f);for(auto&b:bm){float a=2,z=-1;for(int i=0;i<=300;i++){float t=i/300.f*1.05f;if(inside(g,ler(b[0],b[2],t),ler(b[1],b[3],t))){a=min(a,t);z=max(z,t);}}if(z>a){auto P=[&](float t){V q=G({ler(b[0],b[2],t),ler(b[1],b[3],t)});q.y-=.034f;return q;};beam(P(a-.01f),P(z+.008f),.060f,.055f,sk,.002f,Y);}}}}
 // ── 東側廣場邊緣欄杆：立桿往北傾、兩道橫桿，外側落差以擋土牆收邊 ──
 {M st=mt(0xd3d6da,.3f,10,.1f,0,0,0,1),cb=mt(0x94969a,.8f,3,.25f);V e=norm(V{2.53f,0,9.15f}),n{e.z,0,-e.x};auto R=[&](float s,float h,float o=0){V p=V{2.02f,0,-54.12f}+e*s+n*o;p.y=.66f+h;return p;};
  for(float s=-6.51f;s<13.5f;s+=1.02f){V a=R(s+.40f,0),b=R(s,1.0f);beam(a-e*.012f,b-e*.012f,.045f,.010f,st,.001f,n);beam(a+e*.012f,b+e*.012f,.045f,.010f,st,.001f,n);}for(float h:{.63f,1.02f})rod(R(-7,h,-.03f),R(13.5f,h,-.03f),.018f,st,12);
  face(R(-7,.0f,-.10f)+Y*.05f,R(13.5f,0,-.10f)+Y*.05f,R(13.5f,0,.16f)+Y*.05f,R(-7,0,.16f)+Y*.05f,cb);face(R(-7,-.1f,-.10f),R(13.5f,-.1f,-.10f),R(13.5f,.05f,-.10f),R(-7,.05f,-.10f),cb);face(R(-7,-2,.16f),R(13.5f,-2,.16f),R(13.5f,.05f,.16f),R(-7,.05f,.16f),cb);}
 // ── 出入口：門楣、招牌、東側牆柱、門檻 ──
 V DO{-5.8f,0,-44.8f},DE=norm(V{3.1f,0,-.4f});V DN{DE.z,0,-DE.x};if(DN.z>0)DN=-DN;auto D=[&](float s,float y,float d=0){return DO+DE*s+Y*y+DN*d;}; // d>0 朝北（外側）
 {auto slabD=[&](float s0,float s1,float y0,float y1,float d0,float d1,M m){Local l({DO,DE,Y,DN});bounds({s0,y0,d0},{s1,y1,d1},m);};
  // 門楣（1140–1190 五格擬合的混凝土下緣）：白漆殘邊、內凹暗縫、帶溝不鏽鋼橫梁、深色吊板、內退的豎板
  {Local l(wallF({-1.86f,0,-45.445f},{-4.44f,0,.815f}));const float L=4.52f;M tan_=mt(0xb4a89d,.42f,10,.5f,0,0,0,.5f),gr=mt(0x4d4742,.6f),sf=mt(0x5b6669,.28f,11,.25f);
   bounds({.55f,3.832f,-.02f},{3.35f,3.846f,.004f},mt(0xcfc6b4,.7f,3,.4f));bounds({0,3.80f,-.30f},{L,3.90f,-.10f},mt(0x737777,.6f,11,.4f));bounds({0,3.778f,-.24f},{L,3.80f,-.12f},gk_);
   bounds({0,3.712f,-.20f},{L,3.778f,-.105f},tan_);for(float y:{3.724f,3.738f})bounds({0,y,-.11f},{L,y+.004f,-.1035f},gr);
   face({0,3.714f,-.62f},{L,3.714f,-.62f},{L,3.714f,-.19f},{0,3.714f,-.19f},sf);face({0,3.714f,-.62f},{L,3.714f,-.62f},{L,5.3f,-.62f},{0,5.3f,-.62f},dark);bounds({0,3.90f,-.60f},{L,5.6f,-.32f},inner);}
  // 懸吊招牌燈箱（1165、1190、1199 三格交會四角）
  {Local l(wallF({-2.932f,0,-45.162f},{-1.866f,0,.355f}));const float L=1.90f,y0=3.365f,y1=3.755f;const int CW=1500,CH=290;Canvas c(CW,CH,0xbccaca);auto ct=[&](float x,float y,float sz,const char*t,int col,int f,float k){c.text(x*CW,y*CH,sz*CH,t,col,f,k);};
   {float x=.064f;const char*z[]={"中","山","地","下","街"};c.fx.bold=.07f;for(int i=0;i<5;i++)ct(x+i*.0485f,.61f-(i%2)*.03f,.31f,z[i],0x14181a,KAI,1.0f);c.fx={};ct(.090f,.70f,.062f,"ZHONGSHAN METRO MALL",0x4a5456,1,1);}
   {float q=.045f*CH;auto sq=[&](float i,float j){c.fill(int(.397f*CW+i*q),int(.47f*CH+j*q),int(q+.5f),int(q+.5f),0x24292b);};sq(0,1);sq(0,2);sq(1,0);sq(1,1.02f);sq(2,1);sq(2,2);sq(1,2.9f);}ct(.443f,.60f,.20f,"誠品R79",0x2c3436,MING,.86f);ct(.397f,.735f,.10f,"eslite",0x30383a,7,1);ct(.450f,.735f,.085f,"UNDERGROUND",0x647173,7,1);
   {int X0=.743f*CW,X1=.975f*CW,Y0=.13f*CH,Y1=.90f*CH,r=.26f*CH;for(int y=Y0;y<Y1;y++)for(int x=X0;x<X1;x++){float dx=0,dy=0;if(x>X1-r&&y<Y0+r)dx=x-(X1-r),dy=Y0+r-y;if(x<X0+r&&y>Y1-r)dx=X0+r-x,dy=y-(Y1-r);if(dx*dx+dy*dy<=r*r)c.put(x,y,0x27323c);}
    c.fx.bold=.03f;for(int dx=-5;dx<=5;dx+=5)for(int dy=-5;dy<=5;dy+=5)c.text(.785f*CW+dx,.70f*CH+dy,.56f*CH,EXIT_TXT,0xb99a9c,1,1);c.text(.785f*CW,.70f*CH,.56f*CH,EXIT_TXT,0xa8363f,1,1);c.fx={};}
   c.art("r9_hang");
#ifdef ROUTE
   if(string(EXIT_NO)=="R7"){c.fill(int(.879f*CW),int(.25f*CH),int(.070f*CW),int(.52f*CH),0x3b5368);c.fx.bold=.03f;for(int dx=-4;dx<=4;dx+=4)for(int dy=-4;dy<=4;dy+=4)c.text(.884f*CW+dx,.705f*CH+dy,.55f*CH,"7",0xf3e6e2,1,1);c.text(.884f*CW,.705f*CH,.55f*CH,"7",0xe44a52,1,1);c.fx={};}
#endif
   M sg=c.material(.4f,0,.03f),fr=mt(0xb9a79b,.45f,10,.4f,0,0,0,.45f);bounds({0,y0,-.12f},{L,y1,-.004f},mt(0x8f8880,.5f));quadUV({.02f,y0+.02f,0},{L-.02f,y0+.02f,0},{L-.02f,y1-.02f,0},{.02f,y1-.02f,0},sg);
   mats[sg.id].col=V{.76f,.78f,.78f};for(float y:{y0,y1-.022f})bounds({0,y,-.125f},{L,y+.022f,.012f},fr);for(float x:{0.f,L-.022f})bounds({x,y0,-.125f},{x+.022f,y1,.012f},fr);for(float x:{.53f,1.47f}){rod({x,y1,-.06f},{x,y1+.24f,-.06f},.017f,steel);rod({x,y1,-.06f},{x,y1+.012f,-.06f},.035f,steel,14);}}
  // 東牆柱：開口緣輪廓
  M pi_(0x5f615b,.7f,0,0,0,2,1.1f,.25f,.5f,.2f),pl_(0x9c9e99,.7f,0,0,0,2,1.2f,.34f,.6f,.2f);vector<P2> ed={{.6f,-45.80f},{.8f,-45.70f},{1.06f,-45.59f},{1.62f,-45.66f},{2.22f,-45.82f},{2.82f,-46.03f},{3.35f,-46.22f},{3.87f,-46.42f},{4.29f,-46.72f},{4.56f,-47.11f},{4.89f,-47.73f}};for(float y=.6f;y<4.88f;y+=.08f){float z=y+.08f;auto P=[&](float yy,float x){return V{x,yy,lut(ed,yy)};};M m=y<2.05f?lower:inner;vector<P2> xi={{2.6f,-1.71f},{3.8f,-1.90f},{4.58f,-1.95f},{4.9f,-1.80f}};float xa=lut(xi,y),xz=lut(xi,z),xb=-1.36f;m=y<2.05f?pl_:pi_;face({xa,y,-44.9f},P(y,xa),P(z,xz),{xz,z,-44.9f},m);face({xb,y,-44.9f},P(y,xb),P(z,xb),{xb,z,-44.9f},m);face(P(y,xa),P(y,xb),P(z,xb),P(z,xz),m);}
  // 牆柱上的告示與插座盒
  Canvas n1(160,250,0xe9eef0);n1.fill(0,0,160,34,0x2f8fc0);n1.poly({{0,34},{0,60},{90,34}},0x2f8fc0);n1.text(10,26,20,"公告 Notice",0xffffff,4);for(int i=0;i<11;i++)n1.fill(14,72+i*14,int(60+hsh(i,3,1)*70),4,0x8b959b);n1.art("notice");M nm=n1.material(.5f);{V a{-1.722f,2.31f,-45.44f},b{-1.722f,2.31f,-45.69f};quadUV(b,a,a+Y*.39f,b+Y*.39f,nm);}bounds({-1.74f,2.35f,-45.42f},{-1.71f,2.43f,-45.35f},mt(0xc9bfa6,.6f));bounds({-1.76f,1.93f,-45.43f},{-1.71f,2.10f,-45.23f},mt(0x9da3a2,.4f));bounds({-1.764f,1.96f,-45.36f},{-1.759f,2.05f,-45.27f},mt(0xdfe3e2,.5f));
 }
 // ── 室內：東牆與外推斜窗、防洪閘板與溝槽、H 形門柱、樓梯口、頂棚（1140–1199 格交會）──
 {V EO{-1.608f,0,-45.05f},EE=norm(V{.1165f,0,1}),EN{-EE.z,0,EE.x};auto E=[&](float s,float y,float d=0){return EO+EE*s+Y*y+EN*d;}; // 東牆內面：s 往南、d 往室內
  auto q=[&](float s0,float s1,float y0,float y1,float d,M m){face(E(s0,y0,d),E(s1,y0,d),E(s1,y1,d),E(s0,y1,d),m);};
  auto G=[&](float z,float y,float o=0){return V{-.743f+.054f*(z+45)+.092f*(y-2.2f)+o,y,z};}; // 斜窗平面
  M low=mt(0xf3f3ec,.8f,3,.7f,.35f,1.31f,1.8f);mats[low.id].col=V{1.05f,1.05f,1.02f};q(0,9.2f,.4f,2.20f,0,low);for(float s:{2.27f,3.58f,4.9f,6.2f,7.5f})q(s-.006f,s+.006f,.4f,2.20f,.002f,joint);
  q(0,9.2f,2.20f,2.262f,.004f,dark);face(E(0,2.262f,.004f),E(9.2f,2.262f,.004f),G(-35.9f,2.24f),G(-44.4f,2.24f),dark);tube({E(2.3f,2.17f,.02f),E(3.0f,2.13f,.02f),E(3.6f,2.17f,.02f),E(5.f,2.18f,.02f)},.012f,dark,6);
  // 窗左的牆面與斜側牆
  {V a=E(.74f,2.24f),b=E(.53f,3.9f),c=E(.40f,5.3f),l=G(-43.80f,2.24f),m=G(-43.90f,3.9f),n=G(-43.98f,5.3f);face(E(0,2.2f),a,b,E(0,3.9f),inner);face(E(0,3.9f),b,c,E(0,5.3f),inner);face(a,l,m,b,inner);face(b,m,n,c,inner);}
  auto t=[&](float z){return lut({{-44,4.35f},{-42.4f,4.72f},{-39.2f,4.76f},{-38.2f,4.58f},{-37.1f,4.2f},{-36.5f,3.5f},{-36.2f,2.7f}},z);};
  for(float z=-43.98f;z<-35.95f;z+=.4f){float e=min(z+.4f,-35.9f);face(G(z,t(z)),G(e,t(e)),G(e,5.4f),G(z,5.4f),dark);face(G(z,t(z),.3f),G(e,t(e),.3f),G(e,5.4f,.3f),G(z,5.4f,.3f),wall);}
  face(V{-1.36f,.4f,-45.0f},G(-44.4f,.4f,.3f),G(-44.4f,5.4f,.3f),V{-1.36f,5.4f,-45.0f},wall);face(G(-44.4f,.4f,.46f),G(-35.9f,.4f,.46f),G(-35.9f,2.24f,.3f),G(-44.4f,2.24f,.3f),lower);face(G(-44.4f,2.24f,.3f),G(-35.9f,2.24f,.3f),G(-35.9f,2.24f),G(-44.4f,2.24f),lower);
  for(float z:{-43.93f,-42.75f,-41.62f,-40.24f,-39.06f,-38.06f,-36.95f}){beam(G(z,2.2f,-.10f),G(z-.05f,5.0f,-.10f),.075f,.24f,dark,.002f,V{0,0,1});for(float y:{2.75f,3.2f,3.95f})box(G(z+.05f,y,-.2f),{.05f,.07f,.06f},dark,.004f);}
  // 貼膜：半透明灰綠帶、反字、箭頭
  auto ftop=[](float z){return lut({{-43.9f,4.24f},{-42.6f,4.12f},{-41.6f,4.03f},{-40.4f,3.98f},{-39.2f,3.92f},{-38.1f,3.88f},{-36.2f,3.70f}},z);};
  int tw=1900,th=560;Canvas c(tw,th,0xff000000u);float px=tw/7.8f;auto X=[&](float z){return (-36.15f-z)*px;};auto Yy=[&](float y){return (4.45f-y)*px;};
  for(int y=0;y<th;y++)for(int x=0;x<tw;x++){float z=-36.15f-x/px,yy=4.45f-y/px;if(yy<ftop(z)&&yy>lut({{-43.9f,3.03f},{-42.9f,3.01f},{-41.5f,2.97f},{-40.f,2.93f},{-36.2f,2.85f}},z))c.pix[y*tw+x]=0x5c6462;}
  const int wt=0xa9a59b;auto ln=[&](float z0,float y0,float z1,float y1,float w,int col=0xa9a59b){V d=norm(V{z1-z0,y1-y0,0});float ux=-d.y*w,uy=d.x*w;c.poly({{X(z0+ux),Yy(y0+uy)},{X(z1+ux),Yy(y1+uy)},{X(z1-ux),Yy(y1-uy)},{X(z0-ux),Yy(y0-uy)}},col);};auto pg=[&](const vector<P2>&q,int col){vector<pair<float,float>> o;for(auto&k:q)o.push_back({X(k[0]),Yy(k[1])});c.poly(o,col);};
  // 背光看到的貼膜圖案（1163、1175、1199 三格投到斜窗平面讀得）：淺灰色塊、箭頭、深色書脊與白弧、書頁疊
  pg({{-43.90f,3.62f},{-43.60f,3.62f},{-43.57f,3.32f},{-43.90f,3.32f}},0x747a79);pg({{-42.97f,3.56f},{-42.43f,3.53f},{-42.49f,3.21f},{-43.01f,3.19f}},0x6d7473);ln(-43.80f,3.88f,-43.38f,3.26f,.045f);ln(-43.28f,3.80f,-43.24f,3.24f,.045f);ln(-43.76f,3.32f,-43.24f,3.24f,.045f);
  pg({{-43.70f,4.30f},{-42.60f,4.30f},{-42.62f,4.05f},{-42.25f,3.73f},{-42.17f,3.60f},{-42.24f,3.57f},{-42.76f,3.78f},{-43.24f,3.99f}},0x0f1213);ln(-43.40f,4.10f,-42.88f,3.91f,.020f,0xb9b5ab);ln(-42.90f,3.92f,-42.43f,3.75f,.022f,0xb9b5ab);ln(-42.45f,3.76f,-42.23f,3.64f,.018f,0xb9b5ab);
  pg({{-42.75f,4.20f},{-42.55f,4.20f},{-42.31f,3.94f},{-42.35f,3.77f},{-42.72f,3.95f}},0x7d817e);for(int i=0;i<4;i++)ln(-42.72f+.02f*i,4.17f-.055f*i,-42.36f+.01f*i,3.93f-.04f*i,.008f,i%2?0x4a4f4e:0xa9a59b);
  pg({{-38.00f,4.45f},{-36.16f,4.45f},{-36.16f,3.02f},{-38.0f,3.02f}},0x101415);
  {const char*w[]={"中","山","地","下","街"};for(int i=0;i<5;i++)c.text(X(-37.45f-i*.443f),Yy(3.40f),.42f*px,w[i],wt,HEI_LIGHT);}c.text(X(-39.83f),Yy(3.44f),.21f*px,"Underground  Book  Street",wt,7,1.0f);c.text(X(-40.66f),Yy(3.18f),.18f*px,"地下‧閱讀‧丰聚落",wt,HEI_MED,1.0f);
  for(int i=0;i<7;i++)ln(-37.62f+.07f*i,4.44f,-37.35f+.05f*i,3.05f,i==4?.022f:.007f,i%3==1?0x8f918c:0x5b5f5d);ln(-36.75f,4.27f,-36.55f,3.83f,.014f,0x9a9b95);ln(-36.55f,3.83f,-36.73f,3.42f,.014f,0x9a9b95);
  M film=c.material(.1f,0,0,0,15);mats[film.id].col=rgb(0xf4fbf6);mats[film.id].emit=.20f; /* 透光比例 */{Into g(GLASS);auto Vt=[&](float z,float y){return Vertex{G(z,y,.03f),(-36.15f-z)/7.8f,norm(V{-1,.09f,.05f}),(4.45f-y)/(th/px)};};quad(Vt(-43.9f,2.24f),Vt(-36.2f,2.24f),Vt(-36.2f,4.40f),Vt(-43.9f,4.40f),film);}
  // 上段玻璃：室內曝光拉高時看到的遠景（藍灰樓房、樹梢、帶雲的天），方位與仰角由 1150–1199 五格量得
  {const int W_=900,H_=540;Canvas v(W_,H_);auto az=[&](int x){return 116+30.f*x/W_;};auto el=[&](int y){return 24-18.f*y/H_;};
   for(int y=0;y<H_;y++)for(int x=0;x<W_;x++){float a=az(x),e=el(y);float n=fbm({a*.42f,e*.75f,3},5),n2=fbm({a*1.3f,e*2.1f,8},4);int c=mixc(0x9cc4e6,0x6fa3da,sat((e-9)/9));float cl=sat((n-.50f)*5+.9f*sat(1-fabsf(a-138.9f)/1.6f)*sat(1-fabsf(e-10.6f)/1.9f)+.5f*sat((a-140)/2));c=mixc(c,mixc(0xb9c2cf,0xfffdf6,sat(.35f+1.6f*(n2-.35f))),cl);
    // 樹梢：團塊輪廓，略透天光
    auto tree=[&](float a0,float r,float top,int col,float al){float u=(a-a0)/r;if(fabsf(u)>1.15f)return;float h=top-u*u*1.6f*(1+.3f*sinf(a0))+1.5f*(fbm({a*2.2f,a0,1},4)-.5f)+.55f*(fbm({a*8.f,e*8.f,a0},3)-.5f);if(e<h){float k=fbm({a*3.1f,e*3.4f,a0+5},4);float g=fbm({a*6.f,e*6.f,a0+9},3);if(g>.60f&&h-e<1.6f)return;c=mixc(c,mixc(mul(col,.62f),mul(col,1.25f),k),al);}};
    tree(133.6f,1.35f,10.4f,0x5d8091,.80f);tree(136.7f,1.75f,11.5f,0x55748c,.88f);tree(140.2f,1.7f,11.0f,0x7b8a9c,.72f);tree(143.5f,2.6f,12.2f,0x4c5f70,.85f);
    // 左側樓房：藍灰玻璃、米白柱與水平帶
    float R=132.3f+.10f*(12-e),rf=12.6f+.42f*(132.3f-a)*.55f;if(a<R&&e<rf){float q=(a-118.f);int b=mixc(0x7f9ccb,0x9fb8dd,sat(.5f+.8f*(fbm({a*.7f,e*.5f,2},3)-.4f)+(a>127?.0f:.15f)));auto bar=[&](float c0,float w,int col){if(fabsf(a-c0)<w)b=col;};bar(123.6f,.55f,0xe9e2cf);bar(131.6f,.10f,0x6d86b2);bar(130.2f,.10f,0xc9c6bd);bar(129.4f,.10f,0xc9c6bd);bar(128.3f,.12f,0x6d86b2);if(fabsf(e-(10.9f-.03f*q))<.10f&&a<128.6f)b=0xe6e0d0;if(e>rf-.28f)b=0xe4dfd2;c=b;}
    if(fabsf(a-134.7f)<.10f||fabsf(a-135.3f)<.08f)if(e<10.2f&&e>9.0f)c=mixc(c,0xe2c39a,.55f);
    v.pix[y*W_+x]=c;}
   M dg=v.material(.05f,0,.30f,0,22);for(float z=-43.9f;z<-38.1f;z+=.2f){float e=z+.2f;face(G(z,ftop(z)-.01f,.045f),G(e,ftop(e)-.01f,.045f),G(e,t(e)+.02f,.045f),G(z,t(z)+.02f,.045f),dg);}}
  M bl(0xc2c5bf,.6f,0,0,0,21,.36f);for(int i=0;i<27;i++){float y=2.26f+i*.0305f;V n=norm(V{.62f,.78f,0})*.0160f;face(G(-43.88f,y,.10f)-n,G(-36.2f,y,.10f)-n,G(-36.2f,y,.10f)+n,G(-43.88f,y,.10f)+n,bl);}
  // 頂棚、後牆
  V a=W(1.0f,5.05f,-.36f),b=W(9.8f,5.05f,-.36f);face(a,b,G(-44.6f,5.2f),G(-35.9f,5.2f),dark);face(b,V{-6.3f,5.15f,-44.0f},V{-1.7f,5.2f,-44.75f},G(-44.6f,5.2f),dark);face(W(1.0f,.4f,-.36f),G(-35.9f,.4f),G(-35.9f,5.2f),W(1.0f,5.2f,-.36f),dark);
  for(V p:{V{-1.38f,5.035f,-40.0f},V{-2.55f,5.035f,-40.5f},V{-1.01f,5.035f,-38.40f},V{-0.67f,5.035f,-36.83f},V{-0.40f,5.035f,-35.28f}})ball(p,{.045f,.006f,.045f},M(0xfff1dd,.5f,0,.55f,0,19),12,4);
  // 防洪閘板：上段深、下段亮，溝槽在左右
  M sp=mt(0xf0d8b8,.45f,10,1.9f,1,0,0,.18f),sp2=mt(0x605040,.42f,10,2.2f,1,0,0,.30f),ed_=mt(0xd8cfc2,.35f,10,.3f,0,0,0,.8f);{Local l(wallF({-1.806f,0,-45.055f},{.273f,0,1.893f}));const float L=1.913f;
   bounds({0,.765f,-.05f},{L,1.765f,0},sp);bounds({0,1.775f,-.05f},{L,2.25f,-.012f},sp2);
   quadUV({0,.765f,.002f},{L,.765f,.002f},{L,1.765f,.002f},{0,1.765f,.002f},sheet(480,250,363,V{.68f,.625f,.555f},V{.69f,.63f,.56f},.10f,{{.0f,.35f,.09f,.6f,-.35f},{.14f,.45f,.06f,.5f,.18f},{.26f,.55f,.020f,.26f,-.45f},{.25f,.95f,.05f,.2f,-.25f},{.30f,.03f,.12f,.08f,.30f},{.47f,.40f,.03f,.3f,-.28f},{.45f,.62f,.025f,.10f,-.45f},{.585f,.58f,.018f,.10f,-.55f},{.60f,.35f,.05f,.25f,-.15f},{.68f,.29f,.03f,.03f,-.40f},{.72f,.04f,.05f,.02f,-.5f},{.42f,.95f,.20f,.22f,-.35f},{.83f,.25f,.04f,.2f,-.22f},{.93f,.72f,.07f,.22f,.25f},{.84f,.92f,.14f,.10f,-.22f}},24,.14f).material(.45f));
   quadUV({0,1.777f,-.010f},{L,1.777f,-.010f},{L,2.25f,-.010f},{0,2.25f,-.010f},sheet(480,120,364,V{.44f,.40f,.345f},V{.37f,.34f,.30f},.10f,{{.10f,.05f,.10f,.35f,1.0f},{.55f,.05f,.10f,.35f,.8f},{.88f,.05f,.08f,.40f,1.0f},{.33f,.5f,.12f,.5f,-.35f},{.72f,.5f,.10f,.6f,-.3f},{.5f,.85f,.5f,.25f,-.25f}},14,.22f).material(.45f));bounds({0,1.755f,-.02f},{L,1.779f,.006f},ed_);bounds({0,2.244f,-.05f},{L,2.254f,-.004f},ed_);bounds({-.002f,.765f,-.05f},{.008f,2.25f,.003f},ed_);
   bounds({L+.012f,.6f,-.14f},{L+.10f,2.30f,.03f},dark);bounds({L+.10f,.6f,-.14f},{L+.125f,2.30f,.0f},mt(0x4a4b4a,.4f,10,.4f));
   bounds({-.095f,.6f,-.14f},{-.012f,2.35f,-.05f},dark);for(float y:{1.35f,1.75f,2.05f})rod({-.05f,y,-.05f},{-.05f,y,-.03f},.012f,steel,8);}
  // 閘板左側的溝槽：貼著隨高度外傾的東柱內面直上門楣
  {vector<P2> xi={{2.6f,-1.715f},{3.8f,-1.905f}};auto strip=[&](float z0,float z1,float d,M m){for(float y=.6f;y<3.79f;y+=.2f){float yy=min(3.80f,y+.2f);V a{lut(xi,y)-d,y,z0},b{lut(xi,y)-d,y,z1},c{lut(xi,yy)-d,yy,z1},f{lut(xi,yy)-d,yy,z0};face(a,b,c,f,m);V o{d,0,0};face(a+o,a,f,f+o,m);face(b,b+o,c+o,c,m);}};
   strip(-45.30f,-45.215f,.018f,mt(0x5c5e5c,.5f,11,.2f));strip(-45.205f,-45.185f,.030f,mt(0xb9bbb8,.35f,10,.3f,0,0,0,.6f));strip(-45.175f,-45.06f,.006f,dark);}
  // H 形門柱：兩片混凝土翼板夾閘槽，西側有不鏽鋼扣座
  {M gp(0x8f8f94,.7f,0,0,0,2,1.5f,.2f,.4f,.2f),ge(0xa3988f,.7f,0,0,0,2,1.0f,.2f,.4f,.2f);const float x0=-3.30f,x1=-3.585f;for(float z:{-42.90f,-42.52f}){bounds({x1+.012f,.5f,z},{x0,2.268f,z+.11f},gp);bounds({x1,.5f,z},{x1+.012f,2.268f,z+.11f},ge);bounds({x0,.5f,z},{x0+.012f,2.268f,z+.11f},ge);}
   bounds({-3.40f,.5f,-42.80f},{-3.34f,2.262f,-42.51f},dark);bounds({x1-.004f,.5f,-42.795f},{-3.42f,2.262f,-42.786f},dark);M cs=mt(0xd0ccc4,.35f,10,.2f,0,0,0,.5f);
   for(float y:{.93f,1.24f,1.54f,1.97f}){float X_=x1-.006f;for(float z:{-42.888f,-42.818f})bounds({X_,y-.06f,z},{X_+.01f,y+.06f,z+.008f},cs);for(float yy:{y-.062f,y+.054f})bounds({X_,yy,-42.888f},{X_+.01f,yy+.008f,-42.81f},cs);bounds({X_+.004f,y-.05f,-42.88f},{X_+.012f,y+.05f,-42.82f},dark);}}
  // 地坎兩段（門柱兩側）與遠緣磨亮的鋼邊
  {M sl=mt(0x595852,.55f,11,.35f);auto fl=[&](P2 a,P2 b,P2 c,P2 d,M m,float h){auto P=[&](P2 p){return V{p[0],gA(p[0],p[1])+h,p[1]};};const int n=8;for(int i=0;i<n;i++){float u=i/float(n),v=(i+1)/float(n);auto L=[&](P2 a,P2 b,float t){return P2{ler(a[0],b[0],t),ler(a[1],b[1],t)};};face(P(L(a,b,u)),P(L(a,b,v)),P(L(d,c,v)),P(L(d,c,u)),m);}};
   fl({-1.50f,-43.52f},{-3.28f,-43.10f},{-3.22f,-42.54f},{-1.42f,-42.96f},sl,.006f);fl({-3.65f,-43.10f},{-5.75f,-42.66f},{-5.7f,-42.05f},{-3.5f,-42.56f},sl,.006f);fl({-3.58f,-42.57f},{-4.2f,-42.425f},{-4.2f,-42.405f},{-3.58f,-42.55f},ed_,.010f);
   // 樓梯口前的深色格柵
   M gr=mt(0x15171a,.7f);fl({-.6f,-40.75f},{-5.3f,-40.66f},{-5.3f,-38.5f},{-.4f,-38.5f},gr,.004f);for(int i=0;i<9;i++)fl({-.9f,-40.45f+i*.2f},{-3.0f,-40.45f+i*.2f},{-3.0f,-40.41f+i*.2f},{-.9f,-40.41f+i*.2f},mt(0x34383c,.6f),.006f);
   // 門檻條：沿洞口斜切，每段約 1.25 公尺，段間有亮邊
   P2 A{-1.32f,-45.61f},B{-6.16f,-44.80f};float L=hypot(B[0]-A[0],B[1]-A[1]);P2 u{(B[0]-A[0])/L,(B[1]-A[1])/L},v{-u[1],u[0]};if(v[1]<0)v={-v[0],-v[1]};auto S=[&](float s,float w){return P2{A[0]+u[0]*s+v[0]*w,A[1]+u[1]*s+v[1]*w};};float cut[]={0,1.12f,2.40f,3.68f,L};int col[]={0x6a6460,0x84786c,0x92877a,0x5f5a56};
   for(int i=0;i<4;i++){float a=cut[i]+.006f,b=cut[i+1]-.006f;fl(S(a,0),S(b,0),S(b,.155f),S(a,.155f),mt(col[i],.42f,10,.9f,0,0,0,.45f),.006f);for(float w:{0.f,.149f})fl(S(a,w),S(b,w),S(b,w+.006f),S(a,w+.006f),mt(0x9a9084,.4f,10,.6f,0,0,0,.4f),.009f);if(i)for(float s:{a-.004f,cut[i]-.012f})fl(S(s,0),S(s+.006f,0),S(s+.006f,.155f),S(s,.155f),ed_,.010f);}
   for(float s:{.55f,1.75f,3.05f,4.3f}){P2 p=S(s,.075f);ball({p[0],gA(p[0],p[1])+.006f,p[1]},{.014f,.003f,.014f},dark,8,4);}}
  // 樓梯口：不鏽鋼立柱與扶手、黑色側板、後方灰色梁帶
  {float g=gA(-2.98f,-40.7f);M gb=mt(0x8d949a,.7f,3,.3f);bounds({-3.02f,g,-40.74f},{-2.95f,1.86f,-40.68f},mt(0xd6d2ca,.35f,10,.3f,1,0,0,.5f));bounds({-3.04f,g,-40.78f},{-2.92f,g+.012f,-40.64f},steel);tube({{-3.03f,1.10f,-40.76f},{-3.05f,1.32f,-40.77f},{-3.10f,1.38f,-40.77f},{-3.16f,1.33f,-40.77f},{-3.22f,1.17f,-40.77f}},.012f,steel,8);bounds({-3.23f,1.14f,-40.78f},{-3.15f,1.17f,-40.76f},steel);
   face({-3.02f,g-.02f,-40.70f},{-5.6f,g-.02f,-40.35f},{-5.6f,1.88f,-40.35f},{-3.02f,1.82f,-40.70f},mt(0x1c2023,.35f,11,.2f));bounds({-5.6f,1.80f,-40.68f},{-3.7f,1.87f,-40.40f},mt(0x222629,.3f,11,.2f));
   face({-.7f,1.70f,-39.3f},{-2.9f,1.78f,-39.3f},{-2.62f,2.18f,-39.3f},{-.7f,2.15f,-39.3f},gb);face({-.7f,.62f,-40.3f},{-3.0f,1.36f,-40.3f},{-3.0f,1.55f,-40.3f},{-.7f,.80f,-40.3f},gb);face({-.5f,.3f,-38.4f},{-5.6f,.3f,-38.4f},{-5.6f,2.3f,-38.4f},{-.5f,2.3f,-38.4f},dark);}
  // 西側折疊門邊條與鉸鏈
  {M wp=mt(0x857f76,.4f,10,.6f,1,0,0,.45f);bounds({-5.865f,.80f,-44.40f},{-5.785f,2.275f,-44.33f},wp);bounds({-5.955f,.82f,-44.36f},{-5.925f,2.0f,-44.31f},mt(0x5c5852,.4f,10,.3f,1,0,0,.5f));bounds({-6.05f,.7f,-44.30f},{-5.80f,2.45f,-44.22f},dark);for(float y:{1.00f,1.32f,1.62f,2.03f}){rod({-5.86f,y,-44.38f},{-5.95f,y,-44.38f},.012f,steel,8);rod({-5.90f,y-.09f,-44.39f},{-5.90f,y+.05f,-44.39f},.010f,steel,8);}}}
 // ── 電梯塔 ──
 {const V fc{-6.402f,gA(-6.402f,-45.156f)+.009f,-45.156f};revolve(fc,{{.066f,.0f},{.068f,.006f},{.082f,.007f},{.094f,.004f},{.098f,-.012f}},mt(0x86847c,.45f,11,.35f),40);revolve(fc,{{0,.0035f},{.067f,.0035f}},mt(0x5f6a66,.35f,11,.25f),32);}   // 門柱腳的地面圓蓋（1040、1060、1175 三格交會）
 {M wt(0xcdc6c1,.7f,0,0,0,2,1.6f,.26f,.5f,.5f);liftFace(wt,lower,joint,steel,dark);const V BO=LO,BE=LE;
  // 塔身側面（1000、1020、1040 三格交會）：折角在正面 s=.27，往北走，後段略低
  {V a=BO+BE*.30f,b{-6.47f,0,-50.45f},b2{-6.63f,0,-52.0f},c{-3.3f,0,-52.3f},d=BO+BE*3.21f;auto sd=[&](V u,V v,float h0,float h1,M up){V n=norm(cross(Y,u-v));n=dot(n,V{-1,0,0})<0&&u.x<-6?-n:n;face(u+Y*.4f,v+Y*.4f,v+Y*2.2f,u+Y*2.2f,lower);V o{};face(u+o+Y*2.2f,v+o+Y*2.2f,v+o+Y*h1,u+o+Y*h0,up);};
   sd(a,b,5.2f,5.2f,wall);sd(b,b2,4.86f,4.80f,WALK?wall:mt(0x867e7b,.7f,2,1,.3f,.6f,.5f));sd(b2,c,4.8f,4.8f,wall);sd(c,d,4.82f,4.82f,wall);face(a+Y*5.f,b+Y*5.f,c+Y*4.8f,d+Y*4.8f,wall);
   // 側面白框通風百葉：四道斜孔
   Local v(wallF(b,a-b));float L=len(a-b);M vf=mt(0xc9c8c2,.6f);float x0=L-1.06f+.0f,x1=L-.50f;bounds({x0,3.60f,0},{x1,4.02f,.03f},vf);for(int i=0;i<4;i++){float y=3.655f+i*.088f;face({x0+.05f,y+.018f,.0315f},{x1-.05f,y,.0315f},{x1-.05f,y+.046f,.0315f},{x0+.05f,y+.064f,.0315f},dark);}}}
 // ── 左側：通風百葉塔與矮牆 ──
 {M cc=mt(0x948c87,.85f,3,.75f,.55f,1.8f,.9f),cl=mt(0x828384,.85f,3,.8f,.5f,2.4f,1.2f),lite=mt(0xa89f92,.85f,3,.6f),metal=mt(0xb9bdbd,.45f,11,.35f,.05f),lou=mt(0x857b72,.55f,11,.35f,.10f),gap=mt(0x17120f,.9f),bolt=mt(0x4a4a48,.6f);F f=wallF({-12.21f,0,-48.73f},{2.68f,0,-.34f});{Local l(f);
   bounds({-1.2f,.4f,-1.0f},{-.32f,5.6f,-.02f},cc);holed(-.32f,1.84f,2.76f,5.76f,.5f,{{.12f,2.31f,2.40f,5.27f}},cc);bounds({-.32f,.4f,-.5f},{2.76f,1.84f,0},cl);bounds({-.32f,.4f,-7},{2.76f,5.75f,-1.2f},cc);bounds({-.34f,5.76f,-7},{2.69f,5.95f,-.02f},lite);bounds({-.34f,5.95f,-7},{2.70f,5.97f,.0f},mt(0x8f877b,.8f,4,.3f));bounds({-.32f,5.27f,-7},{2.76f,5.75f,-.4f},cc);
   // 鋼板框、螺栓、下檻板
   bounds({.0f,2.28f,0},{.12f,5.47f,.03f},metal);bounds({2.40f,1.84f,0},{2.62f,5.47f,.03f},metal);bounds({.0f,5.27f,0},{2.62f,5.47f,.035f},metal);bounds({.12f,5.25f,-.06f},{2.40f,5.28f,.05f},mt(0x8d9190,.5f));block({.03f,1.87f,.0f},{2.60f,2.31f,.07f},mt(0xb4b6b5,.5f,11,.3f,.03f),.01f);bounds({.0f,1.82f,.0f},{2.64f,1.87f,.05f},gap);
   {Seed sd(58);for(int i=0;i<7;i++)ball({.15f+i*.40f,5.44f,.036f},{.012f,.012f,.008f},bolt,6,3);for(int i=0;i<15;i++){float y=2.5f+i*.2f;ball({2.45f,y,.031f},{.010f,.010f,.006f},bolt,6,3);ball({.095f,y,.031f},{.010f,.010f,.006f},bolt,6,3);}for(float x:{.09f,2.58f})bounds({x,1.95f,.06f},{x+.03f,2.18f,.12f},bolt);for(float x:{.9f,1.75f})bounds({x,1.83f,.05f},{x+.12f,1.87f,.09f},metal);}
   bounds({.12f,2.28f,-1.1f},{2.40f,5.3f,-1.05f},gap);bounds({.12f,2.2f,-1.1f},{.13f,5.3f,-.4f},gap);
   // 直立葉片：每片是凸弧鋼板，左緣亮、往右後方彎進暗處，中間一道接縫；上下三段搭接
   for(int i=-1;i<6;i++){float x=.43f+i*.385f;for(int r=0;r<3;r++){float a=2.30f+r*.99f,b=a+.985f,tp=r<2?.018f:0;const float Q[7][2]={{-.02f,-.20f},{.0f,-.10f},{.035f,-.055f},{.105f,-.050f},{.165f,-.095f},{.215f,-.19f},{.245f,-.34f}};
     for(int k=0;k<6;k++){float x0=x+Q[k][0],x1=x+Q[k+1][0],z0=Q[k][1],z1=Q[k+1][1];if(x1<.12f||x0>2.40f)continue;x0=clamp(x0,.12f,2.40f);x1=clamp(x1,.12f,2.40f);face({x0,a,z0+tp},{x1,a,z1+tp},{x1,b,z1},{x0,b,z0},lou);}
     if(x+.115f>.12f&&x+.115f<2.40f)bounds({x+.112f,a,-.046f},{x+.119f,b,-.036f},gap);}}
   for(float y:{3.29f,4.28f})rod({.12f,y,-.055f},{2.40f,y,-.055f},.011f,gap,8);
   // 頂上投光燈、線盒
   box({1.85f,5.90f,-.3f},{.22f,.20f,.14f},mt(0x34363a,.5f),.01f);rod({1.85f,5.78f,-.3f},{1.85f,5.85f,-.3f},.03f,dark);box({2.76f,3.32f,-.05f},{.10f,.14f,.12f},mt(0xd8d9d4,.5f),.01f);wire({{2.76f,3.24f,0},{2.74f,3.05f,.04f},{2.55f,2.98f,.06f},{2.4f,2.99f,.06f}},.012f,dark,6,6);}
  // 矮牆：東面由 (-11,-39.4) 到塔，南面往西；上方再退縮一層
  auto wl=[&](V a,V b,float y0,float y1,float d,M m,float y1b=-1){if(y1b<0)y1b=y1;F q=wallF(a,b-a);Local l(q);float L=len(b-a);vector<float> t{0,1};auto P=[&](float x,float y,float z){return V{x,y,z};};face(P(0,y0,0),P(L,y0,0),P(L,y1b,0),P(0,y1,0),m);if(d<=0)d=-d,face(P(0,y1,0),P(L,y1b,0),P(L,y1b,-d),P(0,y1,-d),m),d=0;else face(P(0,y1,0),P(L,y1b,0),P(L,y1b,-d),P(0,y1,-d),m);if(d<=0)return;face(P(L,y0,0),P(L,y0,-d),P(L,y1b,-d),P(L,y1b,0),m);face(P(0,y0,-d),P(0,y0,0),P(0,y1,0),P(0,y1,-d),m);};
  const M cw=mt(0x9da0a5,.85f,3,.42f,.30f,40.f,2.5f),cw2=mt(0x9da0a5,.85f,3,.42f),cwE=mt(0x9c9c9d,.85f,3,.40f),cwL=mt(0x83878a,.85f,3,.35f),cap=mt(0xb4b1ac,.8f,3,.4f),tan_=mt(0xb0a698,.85f,3,.6f),wp=mt(0xfaf5ee,.7f,4,.25f);
  // 牆面汙痕：0 由上往下的水痕，1 白色粉化斑塊
  auto stain=[&](F q,float x0,float y0,float x1,float y1,int col,float op,int sd_,int mode){Local l(q);const int W=256,H=128;Canvas cv(W,H,0xff000000);float asp=(x1-x0)/(y1-y0);for(int j=0;j<H;j++)for(int i=0;i<W;i++){float u=(i+.5f)/W,v=(j+.5f)/H,X=u*(x1-x0),Y_=v*(y1-y0),A;float ed=smooth(0,.10f,u)*smooth(1,.90f,u);
    if(mode==0){float a=fbm({X*3.2f+sd_*5,Y_*.35f,1.3f},4),b=fbm({X*11.f+sd_*3,Y_*.8f,4.1f},3);A=(smooth(.34f,.60f,a)*.8f+.35f*smooth(.40f,.75f,b))*smooth(1.05f,.45f,v+.5f*(b-.5f))*ed;}else{float a=fbm({X*2.4f+sd_*5,Y_*2.4f,1.3f},4),b=fbm({X*13.f+sd_*3,Y_*13.f,4.1f},4);A=smooth(.42f,.66f,a)*smooth(.42f,.62f,b)*ed*smooth(0,.2f,v)*smooth(1,.8f,v);}
    cv.pix[j*W+i]=(u32(255-int(255*sat(A*op)))<<24)|u32(col);}(void)asp;M m=cv.material(.9f,0,0,0,15);Into g(DECAL);quadUV({x0,y0,.006f},{x1,y0,.006f},{x1,y1,.006f},{x0,y1,.006f},m);};
  {F s1=wallF({-14.92f,0,-38.85f},{4.03f,0,-.5f}),s2=wallF({-15.6f,0,-45.55f},{3.85f,0,.45f}),s3=wallF({-15.45f,0,-46.9f},{3.43f,0,-.35f}),e1=wallF({-10.89f,0,-39.35f},{-1.43f,0,-9.4f});stain(s2,1.0f,2.5f,2.75f,3.45f,0x4e3a34,.72f,1,0);stain(s2,.0f,2.5f,1.2f,3.45f,0x5a4a44,.45f,2,0);stain(s2,2.6f,2.5f,3.8f,3.45f,0x77706c,.35f,3,0);
   stain(s1,.2f,.3f,3.9f,2.05f,0xd2d0cb,.34f,4,1);stain(s1,.2f,2.0f,3.9f,2.55f,0x6d6a68,.35f,5,1);stain(s3,.1f,3.5f,3.3f,5.55f,0x6c6f72,.45f,6,0);stain(e1,.1f,.6f,9.f,1.8f,0xc4c6c6,.22f,7,1);
   F vf=wallF({-12.21f,0,-48.73f},{2.68f,0,-.34f});stain(vf,.0f,.5f,2.7f,1.8f,0xc0c0bd,.30f,8,1);stain(vf,-.1f,5.45f,2.7f,5.75f,0x5f5853,.5f,9,0);}
  // 四階：前牆頂 2.57、第二階 3.40、第三階 5.68、最後白色機房 7.2（740、780 兩格三角測量）
  wl({-10.89f,0,-39.35f},{-12.32f,0,-48.75f},1.79f,2.57f,-.5f,cwE,2.57f);wl({-10.89f,0,-39.35f},{-12.32f,0,-48.75f},.3f,1.80f,-.5f,cwL,1.80f);wl({-14.92f,0,-38.85f},{-10.89f,0,-39.35f},-1.6f,2.56f,9.f,cw);{Local q(wallF({-14.92f,0,-38.85f},{4.03f,0,-.5f}));bounds({0,2.55f,-.45f},{4.06f,2.585f,.012f},cap);}wl({-15.0f,0,-48.f},{-14.92f,0,-39.0f},-1.6f,2.56f,.4f,cw);
  wl({-15.6f,0,-45.55f},{-11.75f,0,-45.10f},2.0f,3.46f,.5f,cw2);wl({-11.75f,0,-45.10f},{-12.30f,0,-48.72f},2.4f,3.46f,-.4f,cw2);wl({-15.6f,0,-50},{-15.6f,0,-44.75f},-1.6f,3.40f,.4f,cw);{Local q(wallF({-15.6f,0,-45.55f},{3.85f,0,.45f}));bounds({0,3.45f,-.7f},{3.86f,3.48f,.015f},cap);}
  wl({-15.45f,0,-46.9f},{-12.02f,0,-47.25f},3.3f,5.60f,7.f,cw);wl({-15.45f,0,-53},{-15.45f,0,-46.9f},3.3f,5.60f,.4f,cw);wl({-12.02f,0,-47.25f},{-12.4f,0,-53.f},3.3f,5.60f,.4f,cw);{Local q(wallF({-15.45f,0,-46.9f},{3.43f,0,-.35f}));bounds({-.06f,5.58f,-7},{3.56f,5.74f,.06f},tan_);}
  wl({-15.46f,0,-48.0f},{-13.04f,0,-48.0f},5.6f,7.16f,6.f,wp);wl({-13.04f,0,-48.0f},{-14.0f,0,-53.7f},5.6f,7.16f,.3f,wp);bounds({-15.5f,7.14f,-54},{-13.0f,7.21f,-47.95f},mt(0x7a7b78,.7f));
  {M ps=mt(0xc7cacb,.45f,11,.15f);V o{-11.86f,3.42f,-44.75f};rod(o,o+Y*3.35f,.028f,ps,8);rod(o+Y*3.35f,o+Y*3.65f,.05f,mt(0xe9e6da,.4f),10);wire({o+V{-.12f,0,.0f},o+V{-.13f,.7f,0},o+V{0,.85f,0},o+V{.13f,.7f,0},o+V{.12f,0,0}},.014f,ps,6,6);rod({-13.4f,3.42f,-44.6f},{-13.35f,3.95f,-44.6f},.014f,ps,5);
   wire({{-14.98f,-1.5f,-38.92f},{-14.98f,2.3f,-38.92f},{-14.85f,2.62f,-38.85f},{-14.5f,2.78f,-38.7f}},.03f,ps,6,8);cushion({-14.35f,2.84f,-38.62f},{.20f,.035f,.07f},.6f,ps,16);}}
}
