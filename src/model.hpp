#pragma once
// 造型物件（assets/props/*.glb，無骨架）：依表面位置重新上色後烘成一張帶 mip 的貼圖（材質類型 25），再放成一般實例
#include "gltf.hpp"
struct Dab{V col;float h=.5f;};   // sRGB 顏色 0–1、凹凸高度 0–1
struct Model{SkinMesh::Prim g;M mat{0};bool ok=false;};
// paint(位置, 法線, 原貼圖顏色)：位置是模型座標（高度＝1）。ts 貼圖邊長（2 的次方）、size 放進場景的高度（公尺）、bump 高度 0→1 相當於幾公尺
template<class Fn>Model loadModel(const string&file,int ts,float size,float rough,float bump,float spec,Fn paint){
 Model o;SkinMesh m;try{m=loadGlb(file);}catch(const exception&e){cerr<<file<<"："<<e.what()<<"\n";return o;}if(!m.ok||m.prims[0].col.p.empty()){cerr<<"讀不了 "<<file<<"\n";return o;}
 o.g=move(m.prims[0]);o.ok=true;const auto&g=o.g;const Img&im=g.col;const size_t nt=g.i.size()/3;struct Tx{float r=0,g=0,b=0,h=0,w=0;};vector<Tx> px(size_t(ts)*ts);
 auto src=[&](float u,float v){float x=clamp(u*im.w-.5f,0.f,im.w-1.001f),y=clamp(v*im.h-.5f,0.f,im.h-1.001f);int i=x,j=y;x-=i;y-=j;auto P=[&](int a,int b){const unsigned char*q=&im.p[(size_t(j+b)*im.w+i+a)*3];return V{float(q[0]),float(q[1]),float(q[2])};};return ler(ler(P(0,0),P(1,0),x),ler(P(0,1),P(1,1),x),y)/255.f;};
 {vector<jthread> th;const int T=16;for(int k=0;k<T;k++)th.emplace_back([&,k]{for(size_t t=0;t<nt;t++){const auto&A=g.v[g.i[t*3]],&B=g.v[g.i[t*3+1]],&C=g.v[g.i[t*3+2]];float ax=A.u*ts,ay=A.v*ts,bx=B.u*ts,by=B.v*ts,cx=C.u*ts,cy=C.v*ts,D=(bx-ax)*(cy-ay)-(cx-ax)*(by-ay);if(fabsf(D)<1e-7f)continue;
   int x0=max(0,int(floorf(min({ax,bx,cx})-1.f))),x1=min(ts-1,int(ceilf(max({ax,bx,cx})+1.f))),y0=max(0,int(floorf(min({ay,by,cy})-1.f))),y1=min(ts-1,int(ceilf(max({ay,by,cy})+1.f)));float E=max({hypotf(bx-ax,by-ay),hypotf(cx-ax,cy-ay),hypotf(cx-bx,cy-by),1e-3f});
   for(int y=y0+((k-y0%T)+T)%T;y<=y1;y+=T)for(int x=x0;x<=x1;x++){float X=x+.5f-ax,Y_=y+.5f-ay,b=(X*(cy-ay)-Y_*(cx-ax))/D,c=(Y_*(bx-ax)-X*(by-ay))/D,a=1-b-c,lo=min({a,b,c});if(lo<0&&lo*fabsf(D)/E<-1.1f)continue;float w=lo>=0?1.f:.2f;Tx&q=px[size_t(y)*ts+x];if(q.w>=w)continue;
    a=max(0.f,a);b=max(0.f,b);c=max(0.f,c);float s=1/(a+b+c);Dab r=paint((A.p*a+B.p*b+C.p*c)*s,norm((A.n*a+B.n*b+C.n*c)*s),src((A.u*a+B.u*b+C.u*c)*s,(A.v*a+B.v*b+C.v*c)*s));q={powf(sat(r.col.x),2.2f),powf(sat(r.col.y),2.2f),powf(sat(r.col.z),2.2f),sat(r.h),w};}}});}
 vector<vector<Tx>> lv{move(px)};for(int n=ts/2;n>=8;n/=2){vector<Tx> d(size_t(n)*n);auto&s=lv.back();for(int y=0;y<n;y++)for(int x=0;x<n;x++){Tx a{};for(int j=0;j<2;j++)for(int i=0;i<2;i++){auto&q=s[size_t(y*2+j)*n*2+x*2+i];a.r+=q.r*q.w;a.g+=q.g*q.w;a.b+=q.b*q.w;a.h+=q.h*q.w;a.w+=q.w;}if(a.w>0){float k=1/a.w;a={a.r*k,a.g*k,a.b*k,a.h*k,a.w*.25f};}d[size_t(y)*n+x]=a;}lv.push_back(move(d));}   // 依有效面積加權，圖塊之間的空白不會混進來
 for(int l=int(lv.size())-2;l>=0;l--){int n=ts>>l;for(int y=0;y<n;y++)for(int x=0;x<n;x++){auto&q=lv[l][size_t(y)*n+x];if(q.w<=0){q=lv[l+1][size_t(y/2)*(n/2)+x/2];q.w=1e-6f;}}}
 const u32 at=atlas.size();for(auto&L:lv)for(auto&q:L){auto e=[](float v){return u32(255*powf(sat(v),1/2.2f)+.5f);};atlas.push_back(u32(255*sat(q.h)+.5f)<<24|e(q.r)<<16|e(q.g)<<8|e(q.b));}
 float S=0,U=0;for(size_t t=0;t<nt;t++){const auto&A=g.v[g.i[t*3]],&B=g.v[g.i[t*3+1]],&C=g.v[g.i[t*3+2]];S+=len(cross(B.p-A.p,C.p-A.p));U+=fabsf((B.u-A.u)*(C.v-A.v)-(C.u-A.u)*(B.v-A.v));}
 o.mat=M(0,rough,0,0,0,25,float(at&65535),float(at>>16),ts,lv.size());mats.back().col={size*sqrtf(S/max(U,1e-6f))/ts,bump,spec};return o;}
// 推進目前零件：warp 把模型座標變形並縮放到公尺；法線由變形的微分求得。keep 回傳 false 的三角形略過
void modelInto(const Model&m,const function<V(V)>&warp,const function<bool(V)>&keep=nullptr){if(!m.ok)return;auto&P=parts[cur];const auto&g=m.g;const size_t n=g.v.size();vector<V> q(n),nn(n);
 {vector<jthread> th;for(int k=0;k<12;k++)th.emplace_back([&,k]{for(size_t i=k;i<n;i+=12){V a=g.v[i].p,N=norm(g.v[i].n),t=norm(cross(N,fabsf(N.y)<.9f?Y:X)),b=cross(N,t);const float e=.002f;q[i]=warp(a);V u=warp(a+t*e)-warp(a-t*e),v=warp(a+b*e)-warp(a-b*e);nn[i]=norm(cross(u,v));if(!(dot(nn[i],nn[i])>.5f))nn[i]=N;}});}
 for(size_t t=0;t+2<g.i.size();t+=3){u32 a=g.i[t],b=g.i[t+1],c=g.i[t+2];if(keep&&!keep((g.v[a].p+g.v[b].p+g.v[c].p)/3.f))continue;if(dot(cross(q[b]-q[a],q[c]-q[a]),cross(q[b]-q[a],q[c]-q[a]))<1e-20f)continue;P.pos.push_back({q[a],q[b],q[c]});P.at.push_back({{octN(nn[a]),octN(nn[b]),octN(nn[c])},{g.v[a].u,g.v[a].v,g.v[b].u,g.v[b].v,g.v[c].u,g.v[c].v},m.mat.id});}}
// 三角形繞向不一致的模型：依位置焊接後重算法線（夾角小於約 70 度的面才一起平滑），以 scale 放進目前零件
void modelSmooth(const Model&m,float scale,const function<bool(V)>&keep=nullptr){if(!m.ok)return;auto&P=parts[cur];const auto&g=m.g;const size_t nt=g.i.size()/3;map<array<int,3>,int> id;vector<int> w(g.v.size());for(size_t i=0;i<w.size();i++){V p=g.v[i].p;w[i]=id.emplace(array<int,3>{int(roundf(p.x*20000)),int(roundf(p.y*20000)),int(roundf(p.z*20000))},int(id.size())).first->second;}
 vector<V> fn(nt);vector<vector<int>> ad(id.size());for(size_t t=0;t<nt;t++){V a=g.v[g.i[t*3]].p,b=g.v[g.i[t*3+1]].p,c=g.v[g.i[t*3+2]].p;fn[t]=cross(b-a,c-a);for(int k=0;k<3;k++)ad[w[g.i[t*3+k]]].push_back(t);}
 for(size_t t=0;t<nt;t++){float L=len(fn[t]);if(L<1e-10f)continue;if(keep&&!keep((g.v[g.i[t*3]].p+g.v[g.i[t*3+1]].p+g.v[g.i[t*3+2]].p)/3.f))continue;V f=fn[t]/L,n[3];array<V,3> q;for(int k=0;k<3;k++){int v=g.i[t*3+k];q[k]=g.v[v].p*scale;V s{0,0,0};for(int o:ad[w[v]]){float l=len(fn[o]);if(l<1e-10f)continue;float d=dot(fn[o],f)/l;if(fabsf(d)>.35f)s=s+fn[o]*(d<0?-1.f:1.f);}n[k]=norm(s);}
  P.pos.push_back({q[0],q[1],q[2]});const auto&A=g.v[g.i[t*3]],&B=g.v[g.i[t*3+1]],&C=g.v[g.i[t*3+2]];P.at.push_back({{octN(n[0]),octN(n[1]),octN(n[2])},{A.u,A.v,B.u,B.v,C.u,C.v},m.mat.id});}}
V cw(V a,V b){return {a.x*b.x,a.y*b.y,a.z*b.z};}
int modelPart(const Model&m,const function<V(V)>&warp,const function<bool(V)>&keep=nullptr){int p=newPart();Into i(p);modelInto(m,warp,keep);return p;}
void putModel(int part,V o,float yawd){insts.push_back({yaw(yawd,o),part,0});}
float segD3(V p,V a,V b){V d=b-a;return len(p-a-d*sat(dot(p-a,d)/max(1e-9f,dot(d,d))));}
// ── 充氣大象：鼻子依原片改彎法（前隻往外垂到草地邊、後隻往上翹）──
struct Spine{vector<P2> c;Spine(vector<P2> k){vector<V> v;for(auto&q:k)v.push_back({q[0],q[1],0});auto d=curve(v,24);float L=0;vector<float> s{0};for(size_t i=1;i<d.size();i++)s.push_back(L+=len(d[i]-d[i-1]));size_t j=0;for(int i=0;i<=120;i++){float t=L*i/120;while(j+2<s.size()&&s[j+1]<t)j++;V p=ler(d[j],d[j+1],sat((t-s[j])/max(1e-6f,s[j+1]-s[j])));c.push_back({p.x,p.y});}}
 P2 at(float f)const{f=clamp(f,0.f,119.999f);int i=f;f-=i;return {ler(c[i][0],c[i+1][0],f),ler(c[i][1],c[i+1][1],f)};}
 P2 tan(float f)const{P2 a=at(f-2),b=at(f+2);float L=hypotf(b[0]-a[0],b[1]-a[1])+1e-9f;return {(b[0]-a[0])/L,(b[1]-a[1])/L};}};
V bendTrunk(V p,const Spine&to){static const Spine from({{.42f,.55f},{.55f,.51f},{.635f,.40f},{.665f,.28f},{.64f,.15f},{.57f,.065f},{.50f,.055f}});if(fabsf(p.x)>.22f||!(p.z>.405f||(p.z>.30f&&p.y<.22f&&fabsf(p.x)<.115f)))return p;   // 中心線以 (z,y) 表示
 float best=1e9f,bf=0;for(int i=0;i<120;i++){P2 a=from.c[i],b=from.c[i+1];float dx=b[0]-a[0],dy=b[1]-a[1],t=sat(((p.z-a[0])*dx+(p.y-a[1])*dy)/(dx*dx+dy*dy)),d=hypotf(p.z-a[0]-dx*t,p.y-a[1]-dy*t);if(d<best){best=d;bf=i+t;}}
 float rad=ler(.20f,.17f,bf/120);if(bf<=0)return p;P2 a=from.at(bf),t0=from.tan(bf),b=to.at(bf),t1=to.tan(bf);float u=(p.z-a[0])*t0[0]+(p.y-a[1])*t0[1],v=-(p.z-a[0])*t0[1]+(p.y-a[1])*t0[0];V q{p.x,b[1]+t1[1]*u+t1[0]*v,b[0]+t1[0]*u-t1[1]*v};float w=smooth(0,30,bf)*(1-smooth(rad,rad*1.25f,best));return ler(p,q,w);}
// 原片的象是一顆球：身體依方向半徑表推成半徑 .475 的球，耳朵沿球面往後移、繞耳根往後撇，腿往外開
V roundBody(V p){static const float T[11][12]={{.44f,.44f,.44f,.44f,.45f,.45f,.45f,.45f,.45f,.45f,.45f,.45f},{.44f,.44f,.44f,.44f,.44f,.45f,.45f,.46f,.46f,.46f,.47f,.47f},{.47f,.46f,.45f,.44f,.44f,.45f,.45f,.46f,.47f,.48f,.49f,.49f},{.52f,.51f,.49f,.465f,.45f,.45f,.46f,.47f,.49f,.50f,.51f,.52f},{.55f,.53f,.51f,.485f,.47f,.47f,.47f,.49f,.50f,.52f,.54f,.55f},{.57f,.53f,.50f,.49f,.48f,.48f,.48f,.50f,.52f,.54f,.56f,.58f},{.52f,.49f,.48f,.47f,.47f,.47f,.48f,.49f,.52f,.54f,.56f,.58f},{.48f,.47f,.46f,.46f,.46f,.46f,.47f,.48f,.50f,.52f,.55f,.56f},{.46f,.46f,.46f,.45f,.45f,.45f,.46f,.47f,.48f,.52f,.53f,.53f},{.45f,.45f,.45f,.44f,.44f,.44f,.45f,.46f,.47f,.48f,.48f,.49f},{.44f,.44f,.44f,.44f,.44f,.44f,.45f,.45f,.45f,.45f,.46f,.46f}};
 const V c{0,.545f,-.045f};const float R=.475f;V q=p-c;float r=len(q)+1e-9f,az=atan2f(fabsf(q.x),q.z)/deg,el=asinf(clamp(q.y/r,-1.f,1.f))/deg,u=clamp(az/15-.5f,0.f,10.999f),v=clamp((75-el)/15,0.f,9.999f);int i=u,j=v;u-=i;v-=j;
 float rb=ler(ler(T[j][i],T[j][i+1],u),ler(T[j+1][i],T[j+1][i+1],u),v),ex=r-rb,f=ex<0?R*r/rb:R+ex*smooth(.045f,.115f,ex);float ear=p.y>.33f&&fabsf(p.x)>.13f&&p.z<.43f?smooth(20,36,az)*(1-smooth(94,112,az)):0;
 // 耳根由斜在頭頂改成身側的直線：仰角越高往後移越多；眼睛、眉毛、腮紅所在的前方不動
 float t=smooth(38,62,el),a0=ler(37.f,12.f,t),wd=8+10*t,sh=22+30*t,a2=az<a0?az:az<a0+wd?az+sh*smooth(0,1,(az-a0)/wd):az<100?az+sh:100+sh+(80-sh)*(az-100)/80;a2=ler(a2,az+sh,smooth(.012f,.05f,ex)*ear);
 a2=ler(az,a2,smooth(-22,-8,el))*deg;float e=el*deg,s=p.x<0?-1.f:1.f;V o{sinf(a2)*cosf(e)*f,c.y+sinf(e)*f,c.z+cosf(a2)*cosf(e)*f};
 if(float k=smooth(.025f,.10f,ex)*ear;k>0){float t=-38*deg*k,x=o.x-.36f,y=o.y-.84f;V n{.36f+x*cosf(t)-y*sinf(t),.84f+x*sinf(t)+y*cosf(t),o.z};t=52*deg*k;x=n.x-.45f;float z=n.z-.10f;o={.45f+x*cosf(t)-z*sinf(t),n.y,.10f+x*sinf(t)+z*cosf(t)};}
 if(p.y<.27f&&f>R+.004f){float k=smooth(.27f,.05f,p.y)*.08f;o.x*=1+k;o.z=c.z+(o.z-c.z)*(1+k);}return {o.x*s,o.y,o.z};}
int elephantPart(int kind){static int part[2]={-1,-1};if(part[kind]>=0)return part[kind];
 static const Model md=loadModel("assets/props/elephant.glb",2048,1.70f,.16f,.006f,.045f,[](V p,V n,V c)->Dab{
  const V b0=rgb(0x0f7de8);(void)c;V col=b0;float h=.5f;
  // 接縫：中線、兩道環縫、耳根與腿根由原貼圖的淺色線帶出；縫邊有細皺褶
  auto seam=[&](float d,float along){float a=fabsf(d);if(a>.030f)return;float line=1-smooth(.0012f,.0032f,a),puck=(1-smooth(.004f,.030f,a))*(.5f+.5f*sinf(along*150.f+4.f*vnoise({along*23.f,d*9.f,3.f})))*vnoise({along*31.f,1.f,7.f});h-=.42f*line;h+=.26f*puck;col=col*(1-.26f*line)*(1-.05f*puck);};
  float an=atan2f(p.y-.5f,p.x);if(p.z<.44f&&fabsf(p.x)<.4f)seam(p.x,p.z*1.f+p.y);seam(p.z+.10f,an*.42f);seam(p.z+.36f,an*.36f);seam(p.z-.235f+.10f*sq(p.x),an*.42f);
  h+=.06f*(fbm(p*5.f,2)-.5f);
  float s=p.x>0?1.f:-1.f;V q{p.x*s,p.y,p.z};n.x*=s;s=1;   // 左右對稱的五官
  {const V e{.196f,.700f,.452f};V d=q-e;if(len(d)<.16f&&n.z>.1f){V nn=norm(V{.50f,.32f,.80f}),r=norm(cross(Y,nn)),u=cross(nn,r);float x=dot(d,r),y=dot(d,u);auto el=[&](float a,float b,float ox=0,float oy=0){return sqrtf(sq((x-ox)/a)+sq((y-oy)/b));};float w=el(.035f,.043f);col=ler(col,rgb(0xf4f8fc),1-smooth(.93f,1.03f,w));col=ler(col,rgb(0x0b0e14),1-smooth(.95f,1.05f,el(.0275f,.0355f)));col=ler(col,rgb(0xf4f8fc),1-smooth(.8f,1.15f,el(.0068f,.0085f,.0075f*s,.0125f)));if(w<1.1f)h=.5f;
    float bx=(x+.004f)/.026f,by=y-.082f-.012f*(1-bx*bx);if(fabsf(bx)<1.15f)col=ler(col,rgb(0x0b1a3a),1-smooth(.0032f,.0062f,hypotf(by,max(0.f,fabsf(bx)-1.f)*.026f)));}}
  {const V k{.268f,.575f,.412f};V d=q-k;float r=len(d-n*dot(d,n));if(len(d)<.13f)col=ler(col,rgb(0xf08cb4),.84f*(1-smooth(.046f,.070f,r)));}
  if(p.y<.055f&&p.z<.36f&&fabsf(p.x)>.06f){float a=atan2f(p.z-(p.z>-.1f?.157f:-.363f),fabsf(p.x)-.21f);if(cosf(a-1.57f)>.25f){float t=fabsf(fmodf(a*3.1f+20.f,2.f)-1.f);col=ler(col,rgb(0xf2f5f7),(1-smooth(.030f,.040f,p.y+.022f*(1-t)))*.95f);}}   // 白色腳趾
  return {col,h};});
 static const Spine dn({{.42f,.55f},{.53f,.55f},{.625f,.46f},{.675f,.31f},{.70f,.16f},{.76f,.05f}}),up({{.42f,.55f},{.60f,.47f},{.76f,.50f},{.86f,.64f},{.89f,.80f},{.85f,.93f}});
 return part[kind]=modelPart(md,[kind](V p){return cw(roundBody(bendTrunk(p,kind?up:dn)),kind?V{1.56f,1.42f,1.56f}:V{1.90f,1.72f,2.02f});});}
