#pragma once
// 天空：藍天漸層＋雲。雲的大形由 data/clouds.txt 的橢圓控制（方位、仰角、大小、濃度），絲狀細節由雜訊產生；存成等距圓柱圖（顯示端線性色）
constexpr int SW=8192,SH=3072;
float hsh(int x,int y,int z){u32 s=u32(x)*73856093u^u32(y)*19349663u^u32(z)*83492791u;s^=s>>16;s*=0x7feb352du;s^=s>>15;s*=0x846ca68bu;s^=s>>16;return (s>>8)/16777216.f;}
float vnoise(V p){int x=floorf(p.x),y=floorf(p.y),z=floorf(p.z);V f{p.x-x,p.y-y,p.z-z};for(int i=0;i<3;i++)f[i]=f[i]*f[i]*(3-2*f[i]);auto L=[&](int j,int k){return ler(hsh(x,y+j,z+k),hsh(x+1,y+j,z+k),f.x);};return ler(ler(L(0,0),L(1,0),f.y),ler(L(0,1),L(1,1),f.y),f.z);}
float fbm(V p,int o,float g=.53f){float s=0,a=.5,n=0;for(int i=0;i<o;i++){s+=a*vnoise(p);n+=a;p=V{p.y*1.62f-p.x*1.18f+3.1f,p.x*1.62f+p.y*1.18f+7.7f,p.z*2.02f+1.3f};a*=g;}return s/n;}
float smooth(float a,float b,float x){x=sat((x-a)/(b-a));return x*x*(3-2*x);}
struct Cloud{float az,el,ra,re,rot,k,hard,w=0;};
u32 packSky(V c){auto f=[](float v){return u32(sqrtf(sat(v))*1023+.5f);};return f(c.x)|f(c.y)<<10|f(c.z)<<20;}
vector<u32> skymap;
V srgb(float r,float g,float b){return {powf(r/255,2.2f),powf(g/255,2.2f),powf(b/255,2.2f)};}
bool rejected(float az,float el){return vnoise({az*.045f+3,el*.07f,2.5f})<.50f;}
void buildSky(){
 vector<Cloud> cl;vector<array<float,4>> blue; // 仰角 → 藍天 sRGB
 {ifstream f("data/clouds.txt");string l;while(getline(f,l)){if(l.empty()||l[0]=='#')continue;stringstream s(l);string t;s>>t;if(t=="cloud"){Cloud c;s>>c.az>>c.el>>c.ra>>c.re>>c.rot>>c.k>>c.hard;if(!(s>>c.w))c.w=0;cl.push_back(c);}else if(t=="blue"){array<float,4> b;s>>b[0]>>b[1]>>b[2]>>b[3];blue.push_back(b);}}}
 if(blue.empty())blue={{0,190,214,238},{10,150,196,240},{25,92,160,236},{45,58,128,222},{90,40,96,190}};
 // 量測範圍（方位 -48～57、仰角 8～46）以外：同樣疏密的隨機雲
 {u32 h=77;auto r=[&](float a,float b){h=h*1664525u+1013904223u;return a+(b-a)*((h>>8)/16777216.f);};for(int i=0;i<520;i++){float az=r(-180,180),el=r(4,88);bool in=(az>-50&&az<60&&el>7&&el<47)||(az>60&&az<96&&el<36);if(in||rejected(az,el))continue;float s=r(1.5f,6.5f)*(el<25?.8f:1.2f);cl.push_back({az,el,s*r(1.f,2.2f),s*r(.45f,.9f),r(-25,25),r(.2f,1.f),1});}}
// 量測範圍以外（正後方、天頂附近）改用平面雲層：把視線投到固定高度的雲底，雲的大小隨距離自然縮小，方位一圈連續、沒有接縫
 auto dens=[](float x,float y){float L=fbm({x*.42f+11,y*.42f+5,4.3f},4),D=fbm({x*1.25f+3,y*1.25f+8,9.1f},7,.56f);return .58f*L+.62f*D;};
 skymap.resize(size_t(SW)*SH);vector<jthread> t;const int T=10;
 for(int i=0;i<T;i++)t.emplace_back([&,i]{vector<const Cloud*> row;for(int y=i;y<SH;y+=T){float e=90-(y+.5f)/SH*105;row.clear();for(auto&c:cl)if(fabsf(e-c.el)<max(c.ra,c.re)*2.6f+3)row.push_back(&c);
  V bl{};{size_t k=1;while(k+1<blue.size()&&e>blue[k][0])k++;float q=sat((e-blue[k-1][0])/(blue[k][0]-blue[k-1][0]));auto A=blue[k-1],B=blue[k];bl=ler(srgb(A[1],A[2],A[3]),srgb(B[1],B[2],B[3]),q);}
  V hi=srgb(254,247,246),lo=srgb(205,206,221);
  for(int x=0;x<SW;x++){float a=(x+.5f)/SW*360-180;if(e<-1){skymap[size_t(y)*SW+x]=packSky({.16f,.16f,.16f});continue;}
   float W=max(max(smooth(-64,-82,a),smooth(100,122,a)),smooth(52,66,e));   // 0＝影片拍到的天空，1＝平面雲層
   V C0{},C1{};
   if(W<1){float ca=cosf(max(e,0.f)*deg);V q2{a*1.1f*ca,e*1.5f,5.1f};float wx=(fbm(q2,6,.58f)-.5f)*2.0f,wy=(fbm(q2+V{31,7,2},6,.58f)-.5f)*1.0f;float S=0,Wh=0,aw=a+wx/max(.35f,ca),ew=e+wy;
   for(auto c:row){float X=aw-c->az;if(X>180)X-=360;if(X<-180)X+=360;X*=ca;float Y=ew-c->el,cr=cosf(c->rot*deg),sr=sinf(c->rot*deg),u=(X*cr+Y*sr)/c->ra,v=(-X*sr+Y*cr)/c->re,r=u*u+v*v;if(r<7){float e_=expf(-powf(r,c->hard));S+=c->k*e_;Wh+=c->w*e_;}}
   float n=fbm(V{a*.42f*ca,e*.62f,8.1f},6,.50f)-.5f,n2=fbm(V{a*.23f*ca+4,e*.35f,15.1f},5)-.5f,n3=fbm(V{a*1.9f*ca+9,e*3.2f,21.f},5,.6f)-.5f;float tau=max(0.f,S*(1+.75f*n+.26f*n3)+(.42f*n+.20f*n3)*sat(S*2.5f)),al=1-expf(-1.5f*tau*tau*(1.f/(.35f+tau)));
   float sh=sat(.72f+.55f*n2+.55f*n+.20f*n3-.10f*S+Wh);C0=ler(bl,ler(lo,hi,sh),sat(al));}
   if(W>0){float r=e*deg,k=cosf(r)/(sinf(max(r,0.f))+.16f),px=sinf(a*deg)*k*2.6f,py=-cosf(a*deg)*k*2.6f,far=smooth(9.f,3.f,e);float d=dens(px,py),d2=dens(px-.10f,py+.25f);   // 第二次取樣往太陽方向（南偏西），算受光與背光面
    float al=smooth(.575f,.715f,d+.02f*far),core=smooth(.62f,.80f,d),sh=sat(.92f-.55f*core+(d-d2)*3.2f);C1=ler(bl,ler(lo,hi,sh),al*(1-.35f*far));}
   skymap[size_t(y)*SW+x]=packSky(ler(C0,C1,W));}}});
}
