#pragma once
// 汽水瓶花台上的大型擺飾（b_0136–b_0161）：條紋提袋、彈珠汽水瓶、糖果、橘黃包裝袋、歡迎牌燈泡
struct Gift{
 static V hsh(int x,int y){u32 h=u32(x)*73856093u^u32(y)*19349663u;h^=h>>13;h*=0x5bd1e995u;h^=h>>15;return {(h&255)/255.f,(h>>8&255)/255.f,(h>>16&255)/255.f};}
 static u32 tone(int c,float k){auto f=[&](int s){return u32(clamp((c>>s&255)*k,0.f,255.f));};return f(16)<<16|f(8)<<8|f(0);}
 static void frameRods(const vector<pair<V,V>>&l,float r=.012f){const M w=mt(0xe2e5e6,.35f,11,.25f);for(auto&q:l)rod(q.first,q.second,r,w,8);}
 static void wireOn(const vector<V>&k){wire(k,.006f,mt(0x1c1d20,.6f),6,6);}
 // ── 條紋提袋：圓角布袋、直橫紋與縫線畫在一整圈貼圖上，拱形提把一圈圈色帶 ──
 static void bag(V o){World w(yaw(-94,o));const float W=1.95f,D=.30f,H=1.65f,rc=.055f;const int cw=2000,ch=800;
  struct St{float h;int c;};const St st[]={{.035f,0xeceae4},{.295f,0xee5f5e},{.035f,0xeceae4},{.285f,0x138a35},{.035f,0xeceae4},{.28f,0x1a50b0},{.035f,0xeceae4},{.265f,0xee5f5e},{.035f,0xeceae4},{.25f,0x138a35},{.03f,0xeceae4},{.115f,0x163a7c}};float sum=0;for(auto&s:st)sum+=s.h;
  const float per=2*(W-2*rc)+2*(D-2*rc)+TAU*rc;Canvas c(cw,ch,0);for(int y=0;y<ch;y++){float t=(y+.5f)/ch*sum;int k=0;while(k<11&&t>st[k].h){t-=st[k].h;k++;}for(int x=0;x<cw;x++){float s=(x+.5f)/cw*per,g=1+(((x>>1)+(y>>1))&1?.030f:-.030f)+(x&1?.012f:-.012f)+.05f*(fbm({s*2.6f,y*.004f,3},3)-.5f)*2;float yy=float(y)/ch;g*=1-.16f*smooth(.90f,1.f,yy)*(.5f+vnoise({s*6,yy*9,1}))-.05f*smooth(.12f,0.f,yy);
    // 邊角車縫線
    for(float e:{.012f,W-2*rc-.012f,per*.5f+.012f,per*.5f+W-2*rc-.012f})if(fabsf(s-e)<.0028f&&int(yy*H/.012f)%3)g*=1.22f;c.pix[size_t(y)*cw+x]=tone(st[k].c,g);}}
  const M m=c.material(.62f);auto P=[&](float u,float v){float s=u*per,hx=W/2-rc,hz=D/2-rc,fl=1+.035f*(v-.5f),x,z,L=W-2*rc,S=D-2*rc,q=TAU*rc/4;auto arc=[&](float cx,float cz,float a0,float t){x=cx+sinf(a0+t/rc)*rc;z=cz+cosf(a0+t/rc)*rc;};
    if(s<L){x=-hx+s;z=D/2;}else if((s-=L)<q)arc(hx,hz,0,s);else if((s-=q)<S){x=W/2;z=hz-s;}else if((s-=S)<q)arc(hx,-hz,PI/2,s);else if((s-=q)<L){x=hx-s;z=-D/2;}else if((s-=L)<q)arc(-hx,-hz,PI,s);else if((s-=q)<S){x=-W/2;z=-hz+s;}else{s-=S;arc(-hx,hz,PI*1.5f,min(s,q));}
    // 上下緣收圓，布面微微鼓起
    float y=v*H,e=min(y,H-y),in=e<.045f?.045f-sqrtf(max(0.f,.045f*.045f-sq(.045f-e))):0,bul=sinf(v*PI)*(1-sq(clamp(x/(W/2),-1.f,1.f)))*.012f;z+=(z>0?bul:-bul);x-=copysignf(in,x)*min(1.f,fabsf(x)/(W/2-.06f));z-=copysignf(in,z)*min(1.f,fabsf(z)/(D/2-.06f));return V{x*fl,y,z};};
  surface(220,48,m,P);for(float v:{0.f,1.f}){Poly p;for(int i=0;i<96;i++){V q=P(i/96.f,v);p.push_back({q.x,q.z});}capPoly(p,tc(v*H),mt(v>0?0xe4e2dc:0x163a7c,.6f));}
  // 提把：平板拱，正反面一圈圈色帶
  const struct{float a,b;int c;}bd[]={{0,.022f,0xf0efea},{.022f,.078f,0xee5f5e},{.078f,.088f,0xf0efea},{.088f,.106f,0x1a50b0},{.106f,.116f,0xf0efea},{.116f,.176f,0x138a35},{.176f,.205f,0xf0efea}};auto A=[&](float t,float d,float z){float a=t*PI;return V{cosf(a)*(.565f-d),H-.03f+powf(max(0.f,sinf(a)),.93f)*(.84f-d*.95f),z};};
  for(auto&b:bd){M mm=mt(b.c,.42f,11,.05f);for(float z:{-.032f,.032f})surface(56,1,mm,[&](float u,float v){return A(u,ler(b.a,b.b,v),z);});}const M wh=mt(0xeceae4,.45f);for(float d:{0.f,.205f})surface(56,2,wh,[&](float u,float v){return A(u,d+(d>0?-1:1)*.0f,ler(-.032f,.032f,v));});
  // 白色鐵架底座
  frameRods({{{-.75f,-.045f,.20f},{.75f,-.045f,.20f}},{{-.75f,-.045f,-.20f},{.75f,-.045f,-.20f}},{{-.75f,-.045f,-.20f},{-.75f,-.045f,.20f}},{{.75f,-.045f,-.20f},{.75f,-.045f,.20f}},{{-.45f,-.045f,-.20f},{-.45f,-.045f,.20f}},{{.45f,-.045f,-.20f},{.45f,-.045f,.20f}},{{-.45f,-.04f,0},{-.45f,.02f,0}},{{.45f,-.04f,0},{.45f,.02f,0}}});wireOn({{.45f,-.02f,.02f},{.3f,-.05f,.26f},{-.1f,-.055f,.30f},{-.62f,-.05f,.27f},{-.95f,-.055f,.10f}});box({-.62f,-.045f,.33f},{.42f,.02f,.07f},mt(0xb0906a,.8f,3,.3f),.003f);}
 // ── 標籤上的原創小水獺（影片是商業吉祥物）──
 static Canvas otter(){Toon t(620,640);t.fill({{-20,-20},{1020,-20},{1020,1060},{-20,1060}},0xf0ecac);const int k=0x9a6a45,d=0x7d5335,c=0xf6e6cd;
  t.blob({{300,1100},{310,860},{370,740},{500,710},{640,740},{700,860},{720,1100}},k,d,-14,-10);
  t.blob({{330,830},{230,790},{150,690},{185,640},{250,690},{370,760}},k,d,-6,-12);t.blob({{690,800},{800,850},{880,940},{850,990},{760,960},{680,890}},k,d,-6,-12);
  {t.blob({{118,560},{190,540},{214,690},{146,712}},0x2f9a56,0x1f7a40,-8,-6,11);t.blob({{132,480},{168,470},{190,545},{118,565}},0x5cc48a,0x3aa468,-5,-5,11);t.blob({{128,452},{164,442},{170,474},{134,484}},0x5a9fe0,-1,0,0,10);t.blob({{120,640},{170,600},{226,632},{214,700},{150,716}},c,0xdcc6a6,-6,-8,11);}
  Toon::Q ov=t.blob({{318,1100},{322,930},{370,880},{500,900},{640,880},{690,930},{706,1100}},0x3a7eb4,0x2a6496,-12,-12);(void)ov;t.blob({{400,800},{610,800},{622,950},{390,950}},0x3a7eb4,0x2a6496,-10,-10);t.curveL({{400,810},{362,730}},34,Toon::INK);t.curveL({{400,810},{362,730}},14,0x3a7eb4);t.curveL({{610,810},{648,730}},34,Toon::INK);t.curveL({{610,810},{648,730}},14,0x3a7eb4);for(float x:{415.f,595.f})t.oval(x,822,20,20,0xf2c94a,-1,9);t.blob({{450,870},{560,870},{550,940},{505,958},{460,940}},0x5a9ccc,-1,0,0,9);
  for(float s:{-1.f,1.f}){t.oval(500+s*250,250,62,58,k,d);t.fill(Toon::ell(500+s*250,254,32,30),0xd9a58a);}
  t.blob({{215,430},{240,290},{350,190},{500,165},{650,190},{760,290},{785,430},{730,590},{620,680},{500,700},{380,680},{270,590}},k,d,-18,-22);t.blob({{330,560},{390,470},{500,452},{610,470},{670,560},{620,650},{500,682},{380,650}},c,0xdcc6a6,-10,-14,0);
  for(float s:{-1.f,1.f}){t.eye(500+s*140,410,46,0x3a2a22,-s);t.fill(Toon::ell(500+s*214,520,46,30),0xf28f80);t.curveL({{500+s*100,322},{500+s*142,306},{500+s*186,330}},11);for(int i=0;i<3;i++)t.curveL({{500+s*120,548+i*24.f},{500+s*230,532+i*38.f}},5);}
  t.blob({{446,488},{500,470},{554,488},{526,530},{474,530}},0x2b2426,-1,0,0,0);t.fill(Toon::ell(484,490,14,8),0xffffff);t.curveL({{500,530},{500,560}},9);t.curveL({{420,556},{456,590},{500,562},{544,590},{580,556}},11);t.blob({{474,586},{500,578},{526,586},{520,622},{500,634},{480,622}},0xe8625a,-1,0,0,9);return t.canvas();}
 // ── 彈珠汽水瓶：玻璃纖維亮面，深腰、鼓肚、藍色瓶蓋；標籤繞瓶身一圈 ──
 static void soda(V o){World w(yaw(-107,o));auto prof=[](const vector<array<float,2>>&k,int n){vector<V> c;for(auto&q:k)c.push_back({q[0],q[1],0});return curve(c,n);};
  auto lathe=[&](const vector<V>&c,M m,int seg=64){int n=c.size();vector<float> L(n);for(int i=1;i<n;i++)L[i]=L[i-1]+len(c[i]-c[i-1]);grid(seg,n-1,m,[&](float u,float v){int i=min(n-1,int(v*(n-1)+.5f));V t=norm(c[min(n-1,i+1)]-c[max(0,i-1)]);float a=(u-.5f)*TAU;return vertex({sinf(a)*c[i].x,c[i].y,cosf(a)*c[i].x},{sinf(a)*t.y,-t.x,cosf(a)*t.y},u,1-L[i]/L[n-1]);});};
  const M gn=mt(0x5fd0a4,.13f),ln=mt(0x2fae86,.15f),bl=mt(0x78b2ea,.14f);
  lathe(prof({{.03f,.012f},{.19f,.012f},{.222f,.03f},{.246f,.08f},{.2575f,.13f}},4),gn);
  Canvas c(1860,820,0xf0ecac);{Canvas a=otter();for(int y=0;y<a.h;y++)for(int x=0;x<a.w;x++){int X=930-300+x,Y_=210+y;if(Y_<c.h)c.pix[size_t(Y_)*c.w+X]=a.pix[size_t(y)*a.w+x];}Canvas t(420,150,0xf0ecac);t.fx.bold=.03f;t.text(10,118,104,"彈珠汽水",0x3f93d0,4);t.fx={};t.art("soda_label",.95f);const int tw=470,th=168;for(int y=0;y<th;y++)for(int x=0;x<tw;x++)c.pix[size_t(y+52)*c.w+x+930-250]=t.pix[size_t(y*t.h/th)*t.w+x*t.w/tw];
   for(float s:{-1.f,1.f}){int X=930+int(s*520);for(int i=0;i<5;i++){float a=i*1.3f;c.dot2(X+cosf(a)*90,430+sinf(a)*150,22-i*2,0xbfe3d0);c.dot2(X+cosf(a)*90-5,424+sinf(a)*150,8,0xffffff);}}for(int y=0;y<14;y++)for(int x=0;x<c.w;x++)c.pix[size_t(y)*c.w+x]=0x2fae86;}
  lathe(prof({{.2575f,.13f},{.292f,.30f},{.309f,.52f},{.302f,.74f},{.268f,.93f}},8),c.material(.15f),72);
  lathe(prof({{.268f,.93f},{.244f,1.01f},{.224f,1.052f},{.2145f,1.064f},{.2165f,1.078f},{.230f,1.16f},{.2365f,1.29f},{.226f,1.42f},{.196f,1.525f},{.165f,1.580f},{.157f,1.592f},{.159f,1.606f}},6),gn);
  lathe(prof({{.159f,1.606f},{.176f,1.628f},{.186f,1.655f},{.187f,1.675f}},4),ln);lathe(prof({{.187f,1.675f},{.188f,1.76f},{.179f,1.88f},{.164f,1.965f},{.157f,1.978f},{.158f,1.988f},{.169f,2.002f},{.172f,2.024f},{.165f,2.048f},{.145f,2.060f},{.02f,2.062f}},5),bl);
  frameRods({{{-.31f,-.045f,.27f},{.31f,-.045f,.27f}},{{-.31f,-.045f,-.27f},{.31f,-.045f,-.27f}},{{-.31f,-.045f,-.27f},{-.31f,-.045f,.27f}},{{.31f,-.045f,-.27f},{.31f,-.045f,.27f}},{{0,-.045f,-.27f},{0,-.045f,.27f}},{{-.31f,-.045f,0},{.31f,-.045f,0}}},.011f);box({0,-.028f,0},{.16f,.03f,.16f},mt(0xd8dcdd,.4f),.003f);rod({0,-.03f,0},{0,.02f,0},.05f,mt(0xd8dcdd,.4f),14);}
 // ── 糖果：圓角六面桶身、收口皺褶、扇形包裝紙；噴繪的花點與筆觸畫在展開貼圖上 ──
 static void candy(V c){V d=norm(V{-.30f,0,1}),r=norm(cross(d,Y));const float ph=PI-.253f;auto hex=[&](float a){float s=0;for(int k=0;k<3;k++)s+=powf(fabsf(cosf(a-ph-k*PI/3)),22);return .278f/powf(s,1/22.f);};
  auto P=[&](float s,float a){float x=fabsf(s),R,sh=0,sg=s<0?1.7f:0.f;if(x<.41f)R=hex(a);else if(x<.54f){float t=(x-.41f)/.13f;R=ler(hex(a),.052f,powf(t,1.25f)*(1.f-.10f*sinf(t*PI)))*(1+.09f*cosf(17*a+sg)*sinf(t*PI)+.03f*cosf(29*a)*t);}else if(x<.575f)R=.052f*(1+.04f*cosf(13*a));else{float t=(x-.575f)/.335f,pl=cosf(9*a+sg+.5f*sinf(2*a))*.8f+.2f*cosf(18*a+1);R=.052f+.285f*powf(t,.82f);R*=1+.23f*pl*smooth(0,.55f,t);sh=(.045f*pl+.012f*sinf(5*a+sg))*t*t;}
   return c+d*(s+copysignf(sh,s))+r*(cosf(a)*R)+Y*(sinf(a)*R);};
  const int N=1200;const float SP=1.94f;Canvas k(N,N,0);struct Dt{float s,a,R;};vector<Dt> dt;{Seed q(7621);for(int f=0;f<6;f++)for(int g=0;g<3;g++){float s=.28f-g*.28f;dt.push_back({s+rnd(-.05f,.05f),ph+f*PI/3+rnd(-.22f,.22f),rnd(.026f,.037f)});if((f+g)%2)dt.push_back({s+rnd(-.09f,.09f),ph+f*PI/3+(rnd()<.5f?-.38f:.38f),rnd(.018f,.028f)});}for(int i=0;i<26;i++){float s=rnd(.68f,.86f)*(i&1?1:-1);dt.push_back({s,rnd(0,TAU),rnd(.022f,.034f)});}}
  auto mx=[](V a,V b,float t){return ler(a,b,sat(t));};auto rgb=[](int h){return V{float(h>>16&255),float(h>>8&255),float(h&255)};};
  {vector<jthread> th;for(int T=0;T<8;T++)th.emplace_back([&,T]{for(int y=T;y<N;y+=8)for(int x=0;x<N;x++){float s=((x+.5f)/N-.5f)*SP,a=(1-(y+.5f)/N)*TAU,ax=fabsf(s);const V gr=rgb(0x1c8c34),og=rgb(0xf3b35e),co=rgb(0xef4b46);V col;const V en=s>0?gr:co;float br=fbm({s*9,a*2.2f,4},4),st=fbm({a*13,s*3.f,s>0?2.f:7.f},3);
     if(ax<.405f){col=s>.135f?gr:s>-.135f?og:co;if(s>.135f)col=mx(col,rgb(0x0f6a26),(br-.42f)*3.2f);else col=mx(col,rgb(s>-.135f?0xe59a45:0xe23a3a),(br-.45f)*1.8f);col=mx(col,rgb(0xffe9a8),.22f*smooth(.02f,.0f,fabsf(fabsf(s)-.135f)));}
     else if(ax<.54f)col=mx(mx(og,rgb(0xf6cf7c),st*1.2f-.3f),en,smooth(.55f,.68f,st)*.85f);
     else if(ax<.575f)col=a>PI?gr:co;
     else{float pl=cosf(9*a+(s<0?1.7f:0.f)+.5f*sinf(2*a));col=mx(rgb(0xeaa49e),rgb(0xf3d27c),.75f*smooth(.1f,-.9f,pl));col=mx(col,s>0?rgb(0x86b832):rgb(0xf0583a),smooth(.56f,.70f,st)*(s>0?.85f:.8f));col=mx(col,rgb(0xfbe3da),.45f*smooth(.6f,1.f,pl));}
     const float Ra=ax<.41f?.29f:ax<.575f?.1f:.10f+.7f*(ax-.575f);for(auto&q:dt){float e=hypotf(s-q.s,remainderf(a-q.a,TAU)*Ra)/q.R;if(e<2.1f){float n=.85f+.3f*vnoise({s*160,a*50,1});col=mx(col,rgb(0xf3e078),.72f*smooth(2.0f*n,.75f,e));col=mx(col,rgb(0xfff8d2),smooth(1.0f*n,.2f,e));}}
     float g=1+(hsh(x,y).x-.5f)*.03f;k.pix[size_t(y)*N+x]=u32(clamp(col.x*g,0.f,255.f))<<16|u32(clamp(col.y*g,0.f,255.f))<<8|u32(clamp(col.z*g,0.f,255.f));}});}
  const M m=k.material(.13f);vector<float> S;for(float s:{.94f,.90f,.86f,.82f,.78f,.74f,.70f,.67f,.64f,.61f,.59f,.575f,.56f,.54f,.525f,.505f,.485f,.465f,.445f,.428f,.416f,.408f,.39f,.20f})S.push_back(s==.94f?.91f:s);vector<float> f=S;for(int i=int(S.size())-1;i>=0;i--)f.push_back(-S[i]);const int n=f.size(),A=162;
  for(int ly=0;ly<2;ly++)grid(A,n-1,m,[&](float u,float v){int i=min(n-1,int(v*(n-1)+.5f));float s=f[i],a=u*TAU,e=.0015f;V p=P(s,a),t1=P(s,a+e)-P(s,a-e),t2=P(clamp(s+e,-.91f,.91f),a)-P(clamp(s-e,-.91f,.91f),a),nn=norm(cross(t2,t1)),o_=norm(p-(c+d*s));if(dot(nn,o_)<0)nn=-nn;return vertex(p-(ly?nn*(fabsf(s)>.60f?.007f:.0f):V{}),ly?-nn:nn,s/SP+.5f,1-u);});
  for(float s:{-.557f,.557f})for(int q=0;q<2;q++)rod(c+d*(s-.011f+q*.013f),c+d*(s+.0f+q*.013f),.057f,mt(q?0xef4b46:0x1c8c34,.2f),20);
  {World w(F{c-Y*.40f,-r,Y,d});frameRods({{{-.17f,.035f,-.36f},{-.17f,.035f,.36f}},{{.17f,.035f,-.36f},{.17f,.035f,.36f}},{{-.17f,.035f,-.36f},{.17f,.035f,-.36f}},{{-.17f,.035f,.36f},{.17f,.035f,.36f}},{{-.17f,.035f,-.12f},{.17f,.035f,-.12f}},{{-.17f,.035f,.12f},{.17f,.035f,.12f}},{{0,.035f,-.12f},{0,.15f,-.12f}},{{0,.035f,.12f},{0,.15f,.12f}}});wireOn({{.02f,.12f,.10f},{.12f,.05f,.22f},{.26f,.02f,.30f},{.30f,.015f,.05f},{.24f,.015f,-.30f},{.05f,.015f,-.62f}});}}
 // ── 橘黃包裝袋：兩包直立疊起的鼓鼓夾鏈袋，封邊、皺褶、紅色印刷 ──
 static void pouch(V o,float yw){World w(yaw(yw,o));Canvas c(420,1080,0xf0a616);for(int y=0;y<c.h;y++)for(int x=0;x<c.w;x++){float n=fbm({x*.012f,y*.009f,2},4);c.pix[size_t(y)*c.w+x]=tone(0xf0a616,.90f+.24f*n+(hsh(x,y).x-.5f)*.02f);}
  for(int k=0;k<2;k++){int y=k*540;const int r=0xcf3a22;c.fill(0,y,420,y+20,0xf6bc3c);for(int x=0;x<420;x+=8)c.line(x,y+3,x,y+17,1.2f,0xdc9410);c.fx.bold=.03f;c.text(120,y+66,38,k?"原味":"濃郁",r,4);c.text(52,y+430,30,"淨重 300g",0xb85a1a,4);c.fx={};c.text(60,y+230,24,"SNACK",0xb85a1a,LATO);
   c.ellipse(310,y+190,40,40,r);c.ellipse(310,y+190,30,30,0xf4c24a);c.ellipse(310,y+190,20,20,r);for(int s:{-1,1})c.poly({{310.f+s*6,y+222.f},{310.f+s*26,y+222.f},{310.f+s*34,y+390.f},{310.f+s*20,y+372.f},{310.f+s*8,y+390.f}},r);c.line(40,y+110,380,y+110,3,r);c.line(40,y+118,380,y+118,1.5f,r);c.fill(300,y+440,372,y+496,0xf6f2e6);for(int x=0;x<22;x++)c.line(306+x*2.9f,y+446,306+x*2.9f,y+490,(x*7%3)*.7f+.6f,0x26282c);}
  c.art("snack_pouch",.95f);const M m=c.material(.30f);for(int k=0;k<2;k++){float y0=.02f+(1-k)*.535f,H=.565f;for(float s:{-1.f,1.f}){auto P=[&](float u,float v){float x=(u-.5f)*2,y=v,b=powf(max(0.f,1-powf(fabsf(x),3.2f)),.6f)*powf(max(0.f,sinf(clamp((y-.035f)/.93f,0.f,1.f)*PI)),.55f);float wr=.030f*(fbm({x*2.2f+s,y*7+k*5,s*3},3)-.5f)*b+.010f*sinf(x*13+y*4+k)*smooth(.75f,1.f,fabsf(y*2-1))*(1-smooth(.96f,1.f,fabsf(y*2-1)));float ww=.17f*(1-.09f*b*(1-fabsf(x))-.05f*powf(sinf(y*PI),2));return V{x*ww*s,y0+y*H,s*(.004f+b*.092f+wr)};};
    grid(22,34,m,[&](float u,float v){const float e=.004f;V a=P(min(1.f,u+e),v)-P(max(0.f,u-e),v),b=P(u,min(1.f,v+e))-P(u,max(0.f,v-e));return vertex(P(u,v),norm(cross(a,b)),u,(k+1-v)*.5f);});}}

  // 背後兩根木棍撐住
  rod({-.06f,-.25f,-.10f},{-.06f,.95f,-.095f},.012f,mt(0xa07a4e,.8f,3,.3f),8);rod({.06f,-.25f,-.10f},{.06f,.95f,-.095f},.012f,mt(0xa07a4e,.8f,3,.3f),8);}
 // ── 歡迎牌燈泡：白瓷燈座、乳白玻璃泡 ──
 static void bulb(V p){static M so=mt(0xd9d6cc,.35f),gl=M(0xfff3dc,.10f,0,.32f,0,0);rod(p-Z*.004f,p+Z*.010f,.030f,so,16,.026f);rod(p+Z*.010f,p+Z*.018f,.0205f,so,14);ball(p+Z*.036f,{.0265f,.0265f,.0255f},gl,16,10);}
};
