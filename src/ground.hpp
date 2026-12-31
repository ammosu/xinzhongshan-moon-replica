#pragma once
// 地面：高度來自 data/ground.txt（B 樣條控制點），深淺色塊、切縫、截水溝來自 data/paving.txt
using P2=array<float,2>;using Poly=vector<P2>;
float lut(const vector<P2>&t,float x){if(x<=t[0][0])return t[0][1];for(size_t i=1;i<t.size();i++)if(x<=t[i][0])return ler(t[i-1][1],t[i][1],(x-t[i-1][0])/max(1e-6f,t[i][0]-t[i-1][0]));return t.back()[1];}
struct Spline{float u0=0,v0=0,s=1;int nu=0,nv=0;vector<float> a,b;
 Spline(){ifstream f("data/ground.txt");if(!f)throw runtime_error("缺 data/ground.txt");string l;vector<float> v;while(getline(f,l)){if(l.empty()||l[0]=='#')continue;stringstream q(l);float x;while(q>>x)v.push_back(x);}u0=v[0];v0=v[1];s=v[2];nu=v[3];nv=v[4];a.assign(v.begin()+5,v.begin()+5+nu*nv);b.assign(v.begin()+5+nu*nv,v.begin()+5+2*nu*nv);}
 float ev(const vector<float>&c,float x,float z)const{float u=clamp((x-u0)/s,0.f,nu-4.001f),v=clamp((z-v0)/s,0.f,nv-4.001f);int i=u,j=v;auto w=[](float f,float*o){o[0]=(1-f)*(1-f)*(1-f)/6;o[1]=(3*f*f*f-6*f*f+4)/6;o[2]=(-3*f*f*f+3*f*f+3*f+1)/6;o[3]=f*f*f/6;};float p[4],q[4],r=0;w(u-i,p);w(v-j,q);for(int k=0;k<4;k++)for(int m=0;m<4;m++)r+=q[k]*p[m]*c[(j+k)*nu+i+m];return r*.01f;}
};
const Spline& spl(){static Spline s;return s;}
// ── 南側（片段開始前走過的一段）──走路版才用；高程由 a_0316–a_0399 的鏡頭高與地面點量得
bool WALK=false;
const V SD{.16347f,0,.98655f},SV{.98655f,0,-.16347f};   // 兩旁樓房共同的方向：SD 沿街往南、SV 垂直街道往東
V sc(float d,float e,float y=0){return SD*d+SV*e+Y*y;}
#ifdef ROUTE   // 走路版：z 24–46 依全程鏡頭眼高（1.55–1.6）抬高 10–20 公分；坡道盡頭的走道一直寬到水泥塊前的長椅（x=.72），後面是同高的花台
float sR(float z){return lut({{10,.17f},{12,.31f},{14,.48f},{16,.66f},{18,.83f},{20,.97f},{22,1.11f},{24,1.30f},{25,1.41f},{26,1.53f},{27,1.63f},{28,1.73f},{29,1.80f},{30,1.85f},{31,1.93f},{32,1.97f},{34,2.02f},{36,2.07f},{40,2.10f},{46,2.12f},{60,2.13f}},z);}
float sW(float z){return lut({{10,3.3f},{19.4f,3.0f},{20.4f,.35f},{22,.75f},{24,1.2f},{26.5f,2.0f},{29,3.0f},{31.5f,3.3f},{41.5f,4.17f},{41.6f,-1.5f},{60,-1.5f}},z);}
#else
float sR(float z){return lut({{10,.17f},{12,.31f},{14,.48f},{16,.66f},{18,.83f},{20,.97f},{22,1.10f},{24,1.28f},{26,1.47f},{28,1.57f},{30,1.68f},{32,1.78f},{34,1.85f},{38,1.89f},{60,1.95f}},z);}  // 中央走道
float sW(float z){return lut({{10,3.3f},{19.4f,3.0f},{20.4f,.35f},{22,.75f},{24,1.2f},{26.5f,2.0f},{29,3.0f},{31.5f,3.3f},{43,4.3f},{60,5}},z);}   // 走道西緣、東緣
#endif
float sE(float z){return lut({{10,6.6f},{11,6.75f},{14,7.2f},{19,7.75f},{23,8.05f},{27,9.3f},{31,10.7f},{35,12.1f},{39,13.4f},{44,14.0f},{60,14.2f}},z);}
float sLE(float z){return lut({{10,.22f},{14,.36f},{24,.45f},{30,.5f},{60,.6f}},z);}float sLW(float z){return lut({{10,.20f},{14,.33f},{20,.42f},{30,.6f},{60,.9f}},z);}
float sMix(float x,float z,float h){float t=smooth(7.5f,10.5f,z);return ler(spl().ev(spl().a,x,min(z,9.9f)),h,t);}
float gA(float x,float z){if(!WALK||z<7.5f)return spl().ev(spl().a,x,z);return sMix(x,z,x<sW(z)?sLW(z):x>sE(z)?sLE(z):sR(z));}
// 坡道左緣（路緣內側線）；線的左側是較低的廣場
const Poly CURB={{-4.30f,-14.93f},{-5.62f,-16.13f},{-6.42f,-16.85f},{-7.2f,-17.57f},{-7.95f,-18.24f},{-8.74f,-18.95f},{-9.36f,-19.50f},{-10.02f,-20.12f},{-10.68f,-20.80f},{-11.10f,-21.55f},{-11.28f,-22.65f},{-11.14f,-23.7f},{-10.92f,-24.8f},{-10.70f,-25.84f},{-10.48f,-26.93f},{-10.27f,-27.9f},{-10.2f,-28.9f},{-10.18f,-29.9f},{-10.25f,-30.88f},{-10.40f,-31.8f},{-10.56f,-33.61f},{-10.79f,-35.55f},{-11.01f,-37.45f},{-11.1f,-39.3f},{-11.4f,-43.3f},{-12,-60}};
float curbX(float z){for(size_t i=1;i<CURB.size();i++)if(z>=CURB[i][1])return ler(CURB[i-1][0],CURB[i][0],sat((CURB[i-1][1]-z)/(CURB[i-1][1]-CURB[i][1])));return -12;}
float gB(float x,float z){float w=smooth(-14.8f,-16.3f,z);w=sat((-14.8f-z)/1.5f);w=w*w*(3-2*w);return ler(gA(x,z),spl().ev(spl().b,x,z),w);}
bool low(float x,float z){return z<-14.8f&&x<curbX(z);}
#ifdef ROUTE   // 走路版另編一支程式；影片版的編譯單元完全不含新路段，浮點結果才會逐位元不變
#define RT(film,route) route
float gy0(float x,float z){return low(x,z)?gB(x,z):gA(x,z);}
#include "terrain.hpp"
float gy(float x,float z){return z>ZS||z<ZN?routeY(x,z):gy0(x,z);}
#else
#define RT(film,route) film
float gy(float x,float z){return low(x,z)?gB(x,z):gA(x,z);}
#endif
bool inside(const Poly&p,float x,float z){bool in=false;for(size_t i=0,j=p.size()-1;i<p.size();j=i++)if((p[i][1]>z)!=(p[j][1]>z)&&x<(p[j][0]-p[i][0])*(z-p[i][1])/(p[j][1]-p[i][1])+p[i][0])in=!in;return in;}
float segD(float x,float z,P2 a,P2 b){float dx=b[0]-a[0],dz=b[1]-a[1],t=sat(((x-a[0])*dx+(z-a[1])*dz)/(dx*dx+dz*dz+1e-9f));return hypotf(x-a[0]-dx*t,z-a[1]-dz*t);}
Poly smoothPoly(const Poly&p,int sub,bool closed){vector<V> v;for(auto&q:p)v.push_back({q[0],0,q[1]});if(closed)v.push_back(v[0]);Poly o;for(auto&q:curve(v,sub))o.push_back({q.x,q.z});return o;}
struct Paving{struct Area{int cls;float tone;Poly p;};vector<Area> area;vector<Poly> joint;vector<float> jt; /* 切縫色調：1 米色填縫、-1 深色開縫、-2 深溝、2 細裂縫、0 隨機 */vector<array<float,5>> drain;};
const Paving& paving(){static Paving P;static bool ok=false;if(!ok){ok=true;ifstream f("data/paving.txt");string l;auto more=[&]{if(getline(f,l))return true;if(!WALK||!f.is_open())return false;f.close();f.clear();static bool once=false;if(once)return false;once=true;f.open("data/paving_south.txt");return bool(getline(f,l));};while(more()){if(l.empty()||l[0]=='#')continue;stringstream q(l);string k,n;q>>k;if(k=="drain"){array<float,5> d;for(float&x:d)q>>x;P.drain.push_back(d);continue;}
 Paving::Area A{0,1,{}};if(k=="area")q>>n>>A.cls>>A.tone;P2 a;while(q>>a[0]>>a[1])A.p.push_back(a);if(k=="area"){if(!WALK||n!="west")P.area.push_back(A);}else if(k.rfind("joint",0)==0){P.joint.push_back(A.p);P.jt.push_back(k=="jointp"?1.f:k=="jointd"?-1.f:k=="jointg"?-2.f:k=="jointc"?2.f:0.f);}}}return P;}
vector<u32> groundMap;
// 每格 2 公分：到最近石料分界的有號距離（10 位元，±10 公分）、兩側石料編號（各 3 位元）、最近切縫線段編號（10 位元）、色調（6 位元）
void buildGroundMap(){
 const float x0=-14.5f,z0=-57,c=.02f;const int nx=WALK?1500:1300,nz=WALK?RT(5100,5160):3350;groundMap.assign(4+size_t(nx)*nz,0);memcpy(&groundMap[0],&x0,4);memcpy(&groundMap[1],&z0,4);groundMap[2]=nx;groundMap[3]=nz;auto&P=paving();
 struct Box{float a,b,c,d;};auto bb=[](const Poly&p){Box q{1e9,1e9,-1e9,-1e9};for(auto&v:p){q.a=min(q.a,v[0]);q.b=min(q.b,v[1]);q.c=max(q.c,v[0]);q.d=max(q.d,v[1]);}return q;};
 vector<Box> bd,bj;for(auto&p:P.area)bd.push_back(bb(p.p));for(auto&p:P.joint)bj.push_back(bb(p));
 auto own=[&](float x,float z,float&tn){int k=0;tn=1;for(size_t q=0;q<P.area.size();q++){auto&b=bd[q];if(x<b.a||x>b.c||z<b.b||z>b.d)continue;if(inside(P.area[q].p,x,z)){k=P.area[q].cls;tn=P.area[q].tone;}}return k;};
 // 切縫線段接在格網後面，格子只存最近線段的編號（1 起算），著色器算精確距離
 vector<int> jbase;vector<u32> js;{int n=0,qj=0;for(auto&p:P.joint){float tn=P.jt[qj++];jbase.push_back(n);for(size_t a=1;a<p.size();a++){float v[5]={p[a-1][0],p[a-1][1],p[a][0],p[a][1],tn};for(float f:v){u32 u;memcpy(&u,&f,4);js.push_back(u);}n++;}}if(n>1023)throw runtime_error("切縫線段超過 1023");}
 {vector<jthread> t;const int T=10;for(int k=0;k<T;k++)t.emplace_back([&,k]{for(int j=k;j<nz;j+=T){float z=z0+(j+.5f)*c;for(int i=0;i<nx;i++){float x=x0+(i+.5f)*c,d=.1f,e=.1f,tn;int me=own(x,z,tn),ot=me;
  auto near=[&](const Box&b,float m){return x>b.a-m&&x<b.c+m&&z>b.b-m&&z<b.d+m;};
  for(size_t q=0;q<P.area.size();q++)if(near(bd[q],.1f)){auto&p=P.area[q].p;for(size_t a=0,b=p.size()-1;a<p.size();b=a++){float D=segD(x,z,p[a],p[b]);if(D>=d)continue;float dx=p[b][0]-p[a][0],dz=p[b][1]-p[a][1],u=sat(((x-p[a][0])*dx+(z-p[a][1])*dz)/(dx*dx+dz*dz+1e-9f)),fx=p[a][0]+dx*u,fz=p[a][1]+dz*u,L=max(1e-6f,hypotf(dx,dz)),tt;
    int o1=own(fx-dz/L*.012f,fz+dx/L*.012f,tt),o2=own(fx+dz/L*.012f,fz-dx/L*.012f,tt);if(o1==o2)continue;if(o1!=me&&o2!=me)continue;d=D;ot=o1==me?o2:o1;}}
  int ji=0;for(size_t q=0;q<P.joint.size();q++)if(near(bj[q],.06f)){auto&p=P.joint[q];for(size_t a=1;a<p.size();a++){float D=segD(x,z,p[a-1],p[a]);if(D<min(e,.06f)){e=D;ji=jbase[q]+int(a);}}}
  int lo=min(me,ot),hi=max(me,ot);float s=me==lo?d:-d;u32 A=u32(sat(s/.2f+.5f)*1023+.5f),B=u32(ji),C=u32(sat((tn-.5f)/1.4f)*63+.5f);groundMap[4+size_t(j)*nx+i]=A|u32(lo)<<10|u32(hi)<<13|B<<16|C<<26;}}});}
 groundMap.insert(groundMap.end(),js.begin(),js.end());
}
template<class Fn>void sheet(float z0,float z1,int nz,int nx,M m,const Fn&f,function<float(float)> xa,function<float(float)> xb){ // 高度場網格，法線取解析差分
 grid(nx,nz,m,[&](float u,float v){float z=ler(z0,z1,v),x=ler(xa(z),xb(z),u),e=.04f;V n=norm({f(x-e,z)-f(x+e,z),2*e,f(x,z-e)-f(x,z+e)});return vertex({x,f(x,z),z},n,x,z);});
}
float roadL(float z){if(WALK&&z>-6)return lut({{-6,-10.0f},{0,-9.0f},{6,-7.2f},{10,-6.2f},{14,-5.2f},{60,-4.8f}},z);const Poly r={{-9.6f,10},{-9.8f,-4},{-11.2f,-14},{-12.45f,-18.6f},{-12.5f,-21.5f},{-12.9f,-30},{-14.2f,-39},{-15,-62}};for(size_t i=1;i<r.size();i++)if(z>=r[i][1])return ler(r[i-1][0],r[i][0],sat((r[i-1][1]-z)/(r[i-1][1]-r[i][1])));return -15;}
// 右緣：R9 東側開口外以欄杆為界，再往南為廣場
float railX(float z){return ler(2.02f,4.55f,(z+54.12f)/9.15f);}
float roadR(float z){if(WALK&&z>-9)return ler(7.5f,13.75f+.1657f*z,smooth(-9.f,-3.5f,z));return z<-41.5f?railX(z)+.06f:z<-38?ler(railX(-41.5f)+.06f,9.f,(z+41.5f)/3.5f):9.0f-1.5f*smooth(-19.f,-11.f,z);}
// 走路版的街道與遠處地面：路面高度取平滑後的值（樣條在沒有量測的外圍會起伏）
float calm(float x,float z){float s=0,w=0;for(int i=-3;i<=3;i++){float k=1-abs(i)*.22f,X=clamp(x,-17.f,13.f),q=clamp(z+i*2.f,-60.f,60.f);if(WALK&&q>14)X=x>5?max(X,sE(q)+1.f):min(X,sW(q)-1.f);s+=k*gy(X,q);w+=k;}   /* 街面取兩側低處的高度，不取中央坡道 */return s/w;}
// 走路版東街高程：北端店前 -0.95 m，往南緩升接上廣場
float eastY(float x,float z){if(z<-26){float r=roadR(z),d=z>-38?x-9.f:segD(x,z,{9.f,-38.f},{roadR(-41.5f),-41.5f}),e=max(0.f,11.8f-x);d=max(0.f,z<-38&&x<r?0.f:min(d,z>-38?d:1e9f));float t=d/max(1e-4f,d+e),a=ler(gA(min(x,r),z)-.03f,-.95f,ler(t,t*t*(3-2*t),.35f)),w=smooth(-26.f,-34.f,z);if(w>=1)return a;float q=smooth(9.0f,11.5f,x)*(1-smooth(-28.f,-12.f,z));return ler(ler(ler(gA(min(x,14.9f),z),calm(x,z),smooth(0,2.5f,x-r))-.03f,-.95f,q),a,w);}   /* 坡道東側：落差攤成一道緩坡 */ float k=smooth(0,2.5f,x-roadR(z)),s=smooth(9.0f,11.5f,x)*(1-smooth(-28.f,-12.f,z));return ler(ler(gA(WALK&&z>14?max(min(x,14.9f),sE(z)+.6f):min(x,14.9f),z),calm(x,z),k)-.03f,-.95f,s);}
#ifdef ROUTE
void routeGround(M pave,M road,M asp,const function<float(float,float)>&rw,const function<float(float,float)>&re);
#endif
void southGround(M pave,M road,M asp){
 auto R_=[](float x,float z){return sMix(x,z,sR(z));};auto W_=[](float x,float z){return sMix(x,z,sLW(z));};auto E_=[](float x,float z){return sMix(x,z,sLE(z));};
 sheet(10,RT(60,ZS),RT(130,100),24,pave,R_,sW,sE);sheet(10,RT(60,ZS),RT(130,100),20,pave,W_,[](float z){return roadL(z);},sW);sheet(10,RT(60,ZS),RT(130,100),20,pave,E_,sE,[](float z){return roadR(z);});
 auto rw=[](float x,float z){float k=smooth(0,2.5f,roadL(z)-x);return ler(gy(x,z),calm(x,z),k)-.05f*k-.02f*(1-k);};sheet(RT(-62,ZN),RT(60,ZS),RT(240,200),24,road,rw,[](float){return -23.f;},[](float z){return roadL(z)+.02f;});
 auto re=eastY;sheet(-41.5f,RT(60,ZS),RT(200,180),30,asp,re,[](float z){return roadR(z)-.02f;},[](float){return 30.f;});
 auto tw=[&](float x){float m=-9;for(float q=x;q<15.6f;q+=.25f)m=max(m,re(q,-41.4f));return m;};   /* 牆頂只降不升，免得跟著路面起伏 */
 for(float x=roadR(-41.5f)-.1f;x<15.2f;x+=.25f){float a=tw(x),b=tw(x+.25f);M rw_(0x8d8b86,.85f,0,0,0,3,.4f);V n{0,0,-1};quad(vertex({x,a+.10f,-41.62f},n,x,a),vertex({x+.25f,b+.10f,-41.62f},n,x+.25f,b),vertex({x+.25f,-1.75f,-41.62f},n,x+.25f,-1.75f),vertex({x,-1.75f,-41.62f},n,x,-1.75f),rw_);quad(vertex({x,a+.10f,-41.62f},Y,x,0),vertex({x+.25f,b+.10f,-41.62f},Y,x+.25f,0),vertex({x+.25f,b+.10f,-41.40f},Y,x+.25f,.22f),vertex({x,a+.10f,-41.40f},Y,x,.22f),rw_);n=Z;quad(vertex({x,a+.10f,-41.40f},n,x,a),vertex({x+.25f,b+.10f,-41.40f},n,x+.25f,b),vertex({x+.25f,b-.9f,-41.40f},n,x+.25f,b-.9f),vertex({x,a-.9f,-41.40f},n,x,a-.9f),rw_);}   // 坡道與下層街道之間的擋土牆
 auto fw=[](float,float z){return calm(-17,z)-.05f;};sheet(RT(-62,ZN),RT(60,ZS),RT(60,50),2,road,fw,[](float){return -160.f;},[](float){return -23.f;});auto fe=[](float,float z){return ler(calm(13,z)-.03f,-.95f,1-smooth(-28.f,-12.f,z));};sheet(-40,RT(60,ZS),RT(60,50),2,asp,fe,[](float){return 30.f;},[](float){return 160.f;});
#ifdef ROUTE
 routeGround(pave,road,asp,rw,re);
#else
 M far(0x74777a,.9f,0,0,0,13);auto E=[](float x,float z){return gy(clamp(x,-22.9f,14.9f),clamp(z,-61.9f,9.9f))-.03f;};sheet(-300,-62,2,40,far,E,[](float){return -160.f;},[](float){return 2.4f;});sheet(-300,-40,4,2,far,[](float,float){return -5.2f;},[](float z){return z<-60?2.4f:3.6f;},[](float){return 320.f;});sheet(60,160,2,30,far,[](float x,float z){return x<0?.9f:.6f;},[](float){return -160.f;},[](float){return 160.f;});
#endif
}
void ground(){
 // 低頻明暗與色偏表：13×34 格、每格 2 公尺，值除以 2 存成 sRGB
 Canvas pt(13,34,0xffffff);{ifstream f("data/pavetone.txt");string l;int j=0;while(getline(f,l)){if(l.empty()||l[0]=='#')continue;stringstream q(l);for(int i=0;i<13&&j<34;i++){V v{1,1,1};q>>v.x>>v.y>>v.z;if(WALK&&j>30){float k=(j-30)/3.f;v.x*=ler(1.f,.80f,k);v.y*=ler(1.f,.84f,k);v.z*=ler(1.f,.92f,k);}auto e=[](float a){return powf(clamp(a*.5f,0.f,1.f),1/2.2f);};pt.pix[j*13+i]=u32(color({e(v.x),e(v.y),e(v.z)}));}j++;}if(j!=34)throw runtime_error("缺 data/pavetone.txt");}
 M pave=pt.material(.62f,0,0,0,1,0x9a9a98);M road(0x6a6c6d,.9f,0,0,0,13),far(0x74777a,.9f,0,0,0,13),asp(0x4f5254,.9f,0,0,0,13);
 sheet(-14.8f,10,100,70,pave,gA,[](float z){return roadL(z);},[](float z){return roadR(z);});sheet(RT(-62,ZN),-14.8f,190,70,pave,gA,[](float z){return curbX(z);},[](float z){return roadR(z);});
 sheet(RT(-62,ZN),-14.8f,150,16,pave,gB,[](float z){return roadL(z);},[](float z){return curbX(z);});
 if(WALK)southGround(pave,road,M(0x68696a,.9f,0,0,0,13));else{
 sheet(-62,10,120,10,road,[](float x,float z){return gy(x,z)-.02f;},[](float z){return -23.f;},[](float z){return roadL(z)+.02f;});auto D=[](float x,float z){float k=smooth(9.0f,11.5f,x)*(1-smooth(-28.f,-23.f,z));return ler(gA(min(x,14.9f),z)-.03f,-.95f,k);};sheet(-41.5f,10,90,20,asp,D,[](float z){return roadR(z)-.02f;},[](float){return 15.f;});
 // 遠處：樣條外沿延伸
 auto E=[](float x,float z){return gy(clamp(x,-22.9f,14.9f),clamp(z,-61.9f,9.9f))-.03f;};
 sheet(-62,10,20,2,far,E,[](float){return -160.f;},[](float){return -23.f;});sheet(-40,10,60,2,far,[](float,float z){float k=1-smooth(-28.f,-23.f,z);return ler(gA(14.9f,z)-.03f,-.95f,k);},[](float){return 15.f;},[](float){return 160.f;});sheet(-300,-62,2,40,far,E,[](float){return -160.f;},[](float){return 2.4f;});sheet(-300,-40,4,2,far,[](float,float){return -5.2f;},[](float z){return z<-60?2.4f:3.6f;},[](float){return 320.f;});sheet(10,120,2,40,far,E,[](float){return -160.f;},[](float){return 160.f;});
 }
 // 截水溝蓋：每片 1 公尺
 M gd(0x5d646b,.55f,.0f,0,0,17,.0155f,0,0,0),gl(0x727d82,.55f,.0f,0,0,17,.0155f,0,0,0),gk(0x0c0c0d,.9f),gn=WALK?M(0x30343a,.6f,.0f,0,0,17,.0155f,0,0,0):gl;for(auto&d:paving().drain){M gr=d[2]>9?gn:d[2]>-20?gl:gd;float L=hypotf(d[3]-d[1],d[4]-d[2]);int n=max(1,int(L+.5f)),m=8;V r=norm({d[3]-d[1],0,d[4]-d[2]}),s=V{-r.z,0,r.x}*(d[0]*.5f);for(int i=0;i<n;i++)for(int j=0;j<m;j++){auto P=[&](float t,float k){t=min(1.f,t);V q=ler(V{d[1],0,d[2]},V{d[3],0,d[4]},t)+s*k;q.y=gA(q.x,q.z)+.0035f;return Vertex{q,t*L,Y,k*.5f+.5f};};auto K=[&](float t,float k){Vertex v=P(t,k*1.03f);v.p.y-=.0018f;return v;};quad(K((i+j/float(m))/n,-1),K((i+(j+1.f)/m)/n,-1),K((i+(j+1.f)/m)/n,1),K((i+j/float(m))/n,1),gk);float a=(i+(j+(j==0)*.03f)/m)/n,b=(i+(j+1-(j==m-1)*.03f)/m)/n;quad(P(a,-1),P(b,-1),P(b,1),P(a,1),gr);}}
}
