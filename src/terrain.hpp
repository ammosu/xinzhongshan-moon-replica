#pragma once
// 全程地形（只有走路版用）：data/route_ground_{s,n}.txt 的 0.5 公尺格網，加上台階等突變面。與既有場景在 z=ZS、ZN 相接
constexpr float ZS=46,ZN=-54;
struct RouteGrid{float x0=0,z0=0,s=1;int nx=0,nz=0;vector<float> h;
 RouteGrid(const char*n){ifstream f(n);if(!f)throw runtime_error(string("缺 ")+n);string l;getline(f,l);f>>x0>>z0>>s>>nx>>nz;h.resize(size_t(nx)*nz);for(auto&v:h){f>>v;v*=.01f;}if(!f)throw runtime_error(string("讀不完 ")+n);}
 float operator()(float x,float z)const{float u=clamp((x-x0)/s,0.f,nx-1.001f),v=clamp((z-z0)/s,0.f,nz-1.001f);int i=u,j=v;u-=i;v-=j;const float*p=&h[size_t(j)*nx+i];return ler(ler(p[0],p[1],u),ler(p[nx],p[nx+1],u),v);}};
const RouteGrid& rgS(){static RouteGrid g("data/route_ground_s.txt");return g;}
float pw1(float z,initializer_list<P2> k){auto a=k.begin();if(z>=(*a)[0])return (*a)[1];for(auto b=a+1;b!=k.end();a=b++)if(z>=(*b)[0])return ler((*a)[1],(*b)[1],(z-(*a)[0])/((*b)[0]-(*a)[0]));return (*a)[1];}
// R7 東側街道：比廣場低一公尺多（a_0284–a_0305 的店面底線與路樁交會），台階下緣 1.42，往東、往北再降
float stR7(float x,float z){float a=pw1(z,{{66,1.9f},{58,1.72f},{54,1.42f},{47.5f,1.38f},{43,.6f}}),e=pw1(z,{{68,1.62f},{64,1.58f},{60,1.35f},{56,1.02f},{52,.74f},{47,.64f},{42,.55f}});return ler(a,e,sat((x-15.2f)/5.5f));}
float gS(float x,float z){float y=rgS()(x,z);if(z>162&&z<190&&x<20){y=ler(y,min(y,3.25f),smooth(162,165,z)*smooth(190,186,z)*smooth(20,17,x));y=ler(y,3.12f+.14f*smooth(13.2f,17.5f,x)+.07f*smooth(175,181,z),smooth(10.2f,11.6f,x)*smooth(170,172,z)*smooth(184,180,z)*smooth(17.5f,15,x));}if(z>116&&z<131&&x<13)y=ler(y,min(y,ler(2.2f,2.08f,smooth(6,9,x))),smooth(116,118.5f,z)*smooth(131,128,z)*smooth(4,6.5f,x)*smooth(12.8f,12.3f,x));if(z<70&&x>13)y=ler(y,min(y,stR7(x,z)),smooth(70,63,z)*(z>48.4f&&z<53.5f?smooth(13.1f,13.4f,x):smooth(14.6f,15.2f,x)));return ler(y,3.46f,smooth(25,29,x)*smooth(192,199,z));}   // 階梯座位的點雲會把旁邊地面拉高，壓回平地；   // 南京西路人行道：影片開頭幾格的鏡頭高度跳動約 40 公分，直接給平
const RouteGrid& rgN(){static RouteGrid g("data/route_ground_n.txt");return g;}
// 北段補正：影片只量得到走過的那一面，兩側低一截的街道與坡道另外給斷面（位置、高度取自點雲與量尺圖）
float westEdge(float z){return pw1(z,{{-99,-16.6f},{-113,-17.8f},{-126,-18.9f},{-137,-20.2f},{-149,-22.0f},{-155,-23.4f},{-157,-24.2f},{-161.5f,-24.2f},{-163.2f,-24.2f},{-164,-24.5f}});}   // 拱廊廣場西緣擋土牆
float westSt(float z){return pw1(z,{{-95,-.2f},{-105,-.3f},{-115,-.5f},{-125,-1.1f},{-135,-1.75f},{-150,-1.95f},{-164,-2.0f}});}
float terG(float z){return pw1(z,{{-228,-3.0f},{-236,-2.86f},{-240,-2.80f},{-244,-2.78f},{-247,-2.86f},{-250,-3.10f},{-253,-3.42f},{-255.5f,-3.71f},{-259,-4.05f},{-263,-4.35f},{-267,-4.52f}});}   // 看台前步道
float terP(float z){return pw1(z,{{-230,-2.95f},{-236,-2.40f},{-244.2f,-1.72f},{-247,-1.79f},{-249,-1.99f},{-251,-2.21f},{-253.5f,-2.52f},{-256.5f,-2.85f},{-259.5f,-3.22f},{-262.5f,-3.47f}});}   // 看台平台：沿大牆往北緩降
float plW(float z){return pw1(z,{{-243.2f,-37.2f},{-244.5f,-37.75f},{-245.2f,-38.55f},{-246.2f,-39.35f},{-247.8f,-40.55f},{-249,-41.3f},{-252,-42.6f}});}   // 平台西緣路緣石（b_0247、b_0256 投影）
float terE(float z){return pw1(z,{{-243.6f,-32.3f},{-244.4f,-32.9f},{-246.0f,-32.9f},{-247.8f,-34.4f},{-250.6f,-35.6f},{-253.3f,-36.6f},{-257.3f,-37.4f},{-262.9f,-38.7f}});}   // 平台東緣
// o＞0：地面網格用，高低交界往高處退 o，另外補一條高處的邊
float gN(float x,float z,float o=0){float y=rgN()(x,z);
 if(z<-96&&z>-168){float a=smooth(-96,-101,z);   // 廣場本體：大階梯旁的坡道、拱廊、往北下坡
  if(x>-26&&x<-9.8f&&z>-117)y=ler(y,ler(-.2f,1.12f,smooth(-99.5f,-116,z)),smooth(-9.8f,-10.3f,x)*a);
  if(x<-9.4f)y=ler(y,pw1(z,{{-116,1.12f},{-121,1.35f},{-127,1.78f},{-134,1.9f},{-140,1.55f},{-147,1.05f},{-153,.95f},{-157,.62f},{-160,.12f},{-163,-.22f},{-166,-.5f},{-168,-.6f}}),(z>-140?smooth(-9.4f,-10.6f,x):smooth(-12,-14,x))*smooth(-114,-118,z)*(z<-160?smooth(-168,-163,z)*ler(1.f,smooth(-27.3f,-24.5f,x),smooth(-163,-164,z)):1));}
 if(z<-97&&z>-164&&x<westEdge(z)+o){float s=ler(westSt(z),rgN()(x,z),smooth(-154.5f,-159.f,z)*smooth(-25.2f,-26.6f,x)*smooth(-36.5f,-34.5f,x));y=z>-103?ler(y,s,smooth(-97,-103,z)):s;}
 if(x>-6.95f&&x<30&&z<-99&&z>-126){float k=smooth(-6.9f,-6.3f,x)*smooth(-100,-104.5f,z)*smooth(-126,-119,z)*smooth(30,26,x);if(z>-111.8f||x>-5.9f)y=ler(y,1.10f,k);}   // R10 出入口平台
 if(z<-150&&z>-167&&x>-19.3f&&x<2){   // R10 前的平台：中央矮牆以東到 z=-160 都維持 1.02（點雲），再由階梯下到街道
  const float xw=pw1(z,{{-152.6f,-17.3f},{-155.5f,-17.92f},{-160.6f,-18.6f},{-164.3f,-19.02f}}),e=-160.42f+(x+14.2f)*-.19f,hb=smooth(-6.6f,-5.4f,x),s=x<-13.6f?1.02f-1.52f*sat((e-.12f-z)/3.55f):ler(1.02f,-.5f,smooth(ler(-162.3f,-157.5f,hb),ler(-163.1f,-166.f,hb),z));
  y=ler(y,s,smooth(xw-.03f+(z>-160?o:0),xw+.06f+(z>-160?o:0),x)*smooth(2,-3,x)*smooth(-150,-153,z)*smooth(-167,-164.6f,z));}
 if(z<=-164&&z>-172&&x<-34.5f)y=ler(y,-2.02f,smooth(-34.5f,-36.5f,x)*smooth(-172,-169,z));   // 25 巷口馬路：實測範圍外不跟著廣場外插的高度走
 if(z<-163.2f&&z>-172&&x<-26.4f&&x>-30)y=ler(y,-1.70f,smooth(-29.2f,-27.5f,x)*smooth(-172,-169.6f,z)*smooth(-163.2f,-164.4f,z));   // 25 巷口台階腳：點雲 -1.67～-1.7
 if(z<-163.4f&&z>-170.6f&&x<-23.4f&&x>-27.8f){float e=pw1(z,{{-163.4f,-23.62f},{-165.6f,-23.95f},{-167.1f,-24.22f},{-170.6f,-24.85f}});y=ler(y,-1.66f,smooth(e+.02f,e-.10f,x)*smooth(-170.5f,-170.0f,z)*smooth(-163.5f,-163.9f,z));}   // 25 巷口台階底下：地形壓到最低一階以下，免得坡面從踏面穿出來
 if(z<-164&&z>-192&&x>-24&&x<-15.5f)y=ler(y,pw1(z,{{-164,-.35f},{-168,-.6f},{-174,-.95f},{-181,-1.45f},{-188,-1.93f},{-192,-1.98f}}),smooth(-24,-23,x)*smooth(-15.5f,-16.5f,x)*smooth(-164,-167,z)*smooth(-192,-189,z));   // 花台東側往北的緩坡
 if(x>-10.35f&&x<-5.2f&&z<-100.2f&&z>-108.5f){float zl=-102.85f-(x+9.95f)*.243f;y=min(y,z>zl-.12f?ler(y,-.255f,smooth(-100.2f,-101.6f,z)):z>zl-1.9f?ler(-.255f,.93f,sat((zl-.12f-z)/1.75f)):9);if(z<zl-2.05f)y=ler(y,.992f,smooth(-108.5f,-106.8f,z));}   // 拱廊南端大階梯下方
 if(z<-226&&z>-270){   // 看台前的下坡步道、平台往南的坡
  y=ler(y,terG(z),smooth(-19,-23,x)*smooth(-37,-35.5f,x)*smooth(-228,-234,z)*smooth(-270,-267,z));
  if(x<terE(z)&&z>-263){float e=terE(z);y=ler(y,terP(z),smooth(e,e-.8f,x)*(z>-252?smooth(plW(z)-2.4f,plW(z)-.05f,x):smooth(-.3f,.3f,x-pw1(z,{{-254.4f,-46.2f},{-263,-42.9f}})))*smooth(-228,-231,z));}}
 return y;}
const Poly& routePath(){static Poly p;if(p.empty()){ifstream f("data/route_path.txt");string l;while(getline(f,l)){if(l.empty()||l[0]=='#')continue;stringstream q(l);P2 a;q>>a[0]>>a[1];p.push_back(a);}if(p.size()<9)throw runtime_error("缺 data/route_path.txt");}return p;}
// 台階、平台：多邊形內固定高度，後面的蓋過前面的
struct Lift{Poly p;float y,a,b,c,d;bool soft;float sx,sz,dip;float at(float x,float z)const{return y+sx*x+sz*z;}};vector<Lift> lifts;vector<int> liftBin[600];   // 依 z 每公尺分格
// soft：中間各階，比原地形低就不算（坡地會把下面幾階埋住）；g：斜面的梯度；dip：底下地形壓低多少
void lift(const Poly&p,float y,bool soft=false,P2 g={0,0},float dip=.32f){Lift l{p,y,1e9f,1e9f,-1e9f,-1e9f,soft,g[0],g[1],dip};for(auto&q:p){l.a=min(l.a,q[0]);l.b=min(l.b,q[1]);l.c=max(l.c,q[0]);l.d=max(l.d,q[1]);}for(int k=clamp(int(floorf(l.b))+340,0,599);k<=clamp(int(floorf(l.d))+340,0,599);k++)liftBin[k].push_back(lifts.size());lifts.push_back(l);}
const vector<int>& liftsAt(float z){return liftBin[clamp(int(floorf(z))+340,0,599)];}
bool inside(const Poly&p,float x,float z);
float routeBase(float x,float z){return z>0?ler(gy0(x,ZS),gS(x,z),smooth(ZS,ZS+5,z)):ler(gy0(x,ZN),gN(x,z),smooth(ZN,ZN-5,z));}
float routeY(float x,float z){float b=routeBase(x,z),y=b;for(int i:liftsAt(z)){auto&l=lifts[i];if(x>l.a&&x<l.c&&z>l.b&&z<l.d&&!(l.soft&&l.at(x,z)<b)&&inside(l.p,x,z))y=l.at(x,z);}return y;}
