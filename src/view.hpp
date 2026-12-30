#pragma once
// 鏡頭、曝光、成像參數：全部讀 data/ 的文字檔
struct Cam{F f;float cx=0,cy=0;};float FOC=1160;
string CAMFILE="data/camera.txt"; // render --cams 可換成別的鏡位檔（量測南側用）
vector<Cam>& cams(){static vector<Cam> c;if(c.empty()){ifstream f(CAMFILE);if(!f)throw runtime_error("缺 data/camera.txt");string l;getline(f,l);{stringstream s(l.substr(1));string a;s>>a>>FOC;}
 while(getline(f,l)){if(l.empty()||l[0]=='#')continue;stringstream s(l);int n;Cam q;float w,x,y,z;s>>n>>q.f.o.x>>q.f.o.y>>q.f.o.z>>w>>x>>y>>z>>q.cx>>q.cy;float k=1/sqrtf(w*w+x*x+y*y+z*z);w*=k;x*=k;y*=k;z*=k;
  q.f.x={1-2*(y*y+z*z),2*(x*y+w*z),2*(x*z-w*y)};q.f.y={2*(x*y-w*z),1-2*(x*x+z*z),2*(y*z+w*x)};q.f.z={2*(x*z+w*y),2*(y*z-w*x),1-2*(x*x+y*y)};c.push_back(q);}}return c;}
struct Expo{V gain{1,1,1};V sun{1,0,1};float white=0;}; // 增益 rgb；太陽強度倍率、光源加寬、天空光倍率；薄雲使天光變白的比例
Expo expoAt(int n){static vector<pair<int,Expo>> k;if(k.empty()){ifstream f("data/gain.txt");string l;while(getline(f,l)){if(l.empty()||l[0]=='#')continue;stringstream s(l);int i;Expo e;s>>i>>e.gain.x>>e.gain.y>>e.gain.z;float a,b,c;if(s>>a>>b>>c)e.sun={a,b,c};s>>e.white;k.push_back({i,e});}if(k.empty())k={{0,{}}};}
 if(n<=k[0].first)return k[0].second;for(size_t i=1;i<k.size();i++)if(n<=k[i].first){float t=(n-k[i-1].first)/float(k[i].first-k[i-1].first);auto&A=k[i-1].second;auto&B=k[i].second;return {ler(A.gain,B.gain,t),ler(A.sun,B.sun,t),A.white+(B.white-A.white)*t};}return k.back().second;}
vector<V4> look(){ // data/look.txt：每列「編號 x y z w」
 vector<V4> c(64);ifstream f("data/look.txt");if(!f)throw runtime_error("缺 data/look.txt");string l;while(getline(f,l)){if(l.empty()||l[0]=='#')continue;stringstream s(l);int i;V4 v{};s>>i>>v.v.x>>v.v.y>>v.v.z>>v.w;if(i>=0&&i<64)c[i]=v;}
 V s=c[0].v;float el=s.x*deg,az=s.y*deg;c[0].v={cosf(el)*sinf(az),sinf(el),-cosf(el)*cosf(az)};return c;}   // 太陽：仰角、方位（世界座標，-z＝0 度、+x＝90 度）

// data/blur.txt：每列「格 dx dy 降噪倍率」。手震造成、與鏡位路徑無關的殘留模糊（電子防手震只校正位置，曝光中的晃動仍留在畫面上）
V4 blurAt(int n){static vector<pair<int,V4>> k;if(k.empty()){ifstream f("data/blur.txt");string l;while(getline(f,l)){if(l.empty()||l[0]=='#')continue;stringstream s(l);int i;V4 b{};s>>i>>b.v.x>>b.v.y>>b.v.z;k.push_back({i,b});}if(k.empty())k={{0,V4{{0,0,1},0}}};}
 if(n<=k[0].first)return k[0].second;for(size_t i=1;i<k.size();i++)if(n<=k[i].first){float t=(n-k[i-1].first)/float(k[i].first-k[i-1].first);return {ler(k[i-1].second.v,k[i].second.v,t),0};}return k.back().second;}
