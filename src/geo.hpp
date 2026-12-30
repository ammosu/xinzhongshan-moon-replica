#pragma once
#include <algorithm>
#include <cmath>
#include <vector>
#include <string>
#include <cstdlib>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <iostream>
#include <array>
#include <chrono>
#include <filesystem>
#include <random>
#include <cstring>
#include <thread>
#include <functional>
using namespace std;
using u32=uint32_t;
const float PI=3.14159265359f,TAU=2*PI,deg=PI/180;
struct V{
 float x=0,y=0,z=0;
 V operator+(V a) const{return {x+a.x,y+a.y,z+a.z};}
 V operator-(V a) const{return {x-a.x,y-a.y,z-a.z};}
 V operator-() const{return {-x,-y,-z};}
 V operator*(float a)const{return {x*a,y*a,z*a};}
 V operator/(float a)const{return *this*(1/a);}
 float& operator[](int i){return (&x)[i];}
};
V operator*(float a,V b){return b*a;}
const V X{1,0,0},Y{0,1,0},Z{0,0,1},O{};
float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
float len(V v){return sqrtf(dot(v,v));}
V norm(V v){return v/max(1e-10f,len(v));}
template<class T>T ler(T a,T b,float t){return a+(b-a)*t;}
float sat(float a){return clamp(a,0.f,1.f);}
float sq(float a){return a*a;}
// 亂數：splitmix 型，Seed 區塊內用自己的種子，離開後還原（每株植物、每塊石頭各自編號，互不影響）
struct Rng{uint64_t s=75519;u32 operator()(){uint64_t z=(s+=0x9e3779b97f4a7c15ull);z=(z^(z>>30))*0xbf58476d1ce4e5b9ull;z=(z^(z>>27))*0x94d049bb133111ebull;return u32((z^(z>>31))>>16);}}rng;
struct Seed{Rng old;Seed(uint64_t k):old(rng){rng.s=k*0x2545F4914F6CDD1Dull+0x1234567;rng();}~Seed(){rng=old;}};
float rnd(float a=0,float b=1){return ler(a,b,(rng()>>8)*5.960464478e-8f);}
V rndDir(){for(;;){V d{rnd(-1,1),rnd(-1,1),rnd(-1,1)};float q=dot(d,d);if(q<1&&q>.01f)return d/sqrtf(q);}}
template<class T>T pick(initializer_list<T> x){return x.begin()[rng()%x.size()];}
struct F{
 V o{},x=X,y=Y,z=Z;
 V vec(V p)const{return x*p.x+y*p.y+z*p.z;}
 V operator()(V p)const{return o+vec(p);}
 F operator*(F b)const{return {(*this)(b.o),vec(b.x),vec(b.y),vec(b.z)};}
};
F yaw(float a,V p={}){a*=deg;return {p,{cosf(a),0,sinf(a)},Y,{-sinf(a),0,cosf(a)}};}
F tilt(float a,V p={}){a*=deg;return {p,X,{0,cosf(a),sinf(a)},{0,-sinf(a),cosf(a)}};}
F roll(float a,V p={}){a*=deg;return {p,{cosf(a),sinf(a),0},{-sinf(a),cosf(a),0},Z};}
F frame;
struct Local{
 F old;
 Local(F f):old(frame){frame=frame*f;}
 ~Local(){frame=old;}
};
struct V4{V v;float w;};
struct Vertex{V p;float u;V n;float v;};
struct Tri{Vertex a,b,c;};
struct Material{V col;float rough;float metal,emit,glass,tex;float p,q,s,t;};
vector<Material> mats;
vector<u32> atlas(1);
// 幾何分件：第 0 件是靜態場景，其餘是可重複擺放的原型（樹、草叢…）
u32 octN(V n){float s=fabsf(n.x)+fabsf(n.y)+fabsf(n.z)+1e-20f;float x=n.x/s,y=n.y/s;if(n.z<0){float a=(1-fabsf(y))*(x<0?-1:1),b=(1-fabsf(x))*(y<0?-1:1);x=a;y=b;}auto q=[](float v){return u32(int(clamp(v,-1.f,1.f)*32767.f))&0xffffu;};return q(x)|q(y)<<16;}
struct Attr{u32 n[3];float uv[6];u32 mat;};
struct Part{vector<array<V,3>> pos;vector<Attr> at;bool glass=false,leaf=false,decal=false;};
vector<Part> parts(1);int cur=0;
struct Inst{F f;int part;u32 seed;};vector<Inst> insts;
struct Into{int old;Into(int p):old(cur){cur=p;}~Into(){cur=old;}};
int newPart(){parts.emplace_back();return int(parts.size())-1;}
V rgb(int c){return V{float((c>>16)&255),float((c>>8)&255),float(c&255)}/255;}
struct M{
 u32 id;
 M(int col,float r=.62,float metal=0,float emit=0,float glass=0,float tex=0,float p=0,float q=0,float s=0,float t=0){
  id=mats.size();mats.push_back({rgb(col),r,metal,emit,glass,tex,p,q,s,t});
 }
};
void triangle(Vertex a,Vertex b,Vertex c,M m){
 V gn=cross(b.p-a.p,c.p-a.p);
 if(dot(gn,gn)<1e-23f)return;
 V n=norm(gn);
 if(dot(a.n,a.n)<.1f)a.n=n;
 if(dot(b.n,b.n)<.1f)b.n=n;
 if(dot(c.n,c.n)<.1f)c.n=n;
 if(dot(gn,a.n)<0)swap(b,c);
 auto&P=parts[cur];P.pos.push_back({a.p,b.p,c.p});P.at.push_back({{octN(a.n),octN(b.n),octN(c.n)},{a.u,a.v,b.u,b.v,c.u,c.v},m.id});
}
void face(V a,V b,V c,V d,M m){
 a=frame(a);b=frame(b);c=frame(c);d=frame(d);
 V n=norm(cross(b-a,d-a));
 Vertex A{a,0,n,1},B{b,1,n,1},C{c,1,n,0},D{d,0,n,0};
 triangle(A,B,C,m);triangle(C,D,A,m);
}
void rect(V o,V w,V h,M m){
 w=w*.5;h=h*.5;face(o-w-h,o+w-h,o+w+h,o-w+h,m);
}
void cube(V o,V size,M m){
 for(int a=0;a<3;a++){
  V n{},w{},h{};n[a]=size[a]*.5;w[(a+1)%3]=size[(a+1)%3];h[(a+2)%3]=size[(a+2)%3];
  rect(o+n,w,h,m);rect(o-n,-w,h,m);
 }
}
void bounds(V a,V b,M m){cube((a+b)*.5,{fabsf(b.x-a.x),fabsf(b.y-a.y),fabsf(b.z-a.z)},m);}

// Smooth parametric surfaces, with a texture coordinate in each vertex.
// The caller supplies the outward normal, so the same builders work for glass shells.
Vertex vertex(V p,V n,float u,float v){
 return {frame(p),u,norm(frame.vec(n)),v};
}
void quad(Vertex a,Vertex b,Vertex c,Vertex d,M m){
 triangle(a,b,c,m);triangle(a,c,d,m);
}
template<typename Fn>void grid(int cols,int rows,M m,const Fn& fn){
 vector<Vertex> last(cols+1);
 for(int j=0;j<=rows;j++){
  Vertex a{},d{};
  for(int i=0;i<=cols;i++){
   Vertex c=fn(float(i)/cols,float(j)/rows),b=last[i];
   if(i&&j)quad(a,b,c,d,m);
   a=b;d=c;last[i]=c;
  }
 }
}
template<typename Fn>void surface(int cols,int rows,M m,const Fn& fn,bool flip=false){
 grid(cols,rows,m,[&](float u,float v){
  float e=.00025f;
  V a=fn(min(1.f,u+e),v)-fn(max(0.f,u-e),v),b=fn(u,min(1.f,v+e))-fn(u,max(0.f,v-e));
  return vertex(fn(u,v),norm(flip?cross(b,a):cross(a,b)),u,1-v);
 });
}
float spow(float v,float e){return copysignf(powf(abs(v),e),v);}
void ball(V o,V r,M m,int seg=24,int rings=12){
 grid(seg,rings,m,[&](float u,float v){
  float a=(u-.5f)*TAU,b=(v-.5f)*PI;
  V q{sinf(a)*cosf(b),sinf(b),cosf(a)*cosf(b)};
  return vertex(o+V{q.x*r.x,q.y*r.y,q.z*r.z},{q.x/r.x,q.y/r.y,q.z/r.z},u,1-v);
 });
}
void sphere(V o,float r,M m,int n=20){ball(o,{r,r,r},m,n,n/2);}
void cushion(V o,V r,float e,M m,int n=32,float e2=0){
 if(!e2)e2=e;
 surface(n,n/2,m,[&](float u,float v){
  float a=(u-.5f)*TAU,b=(v-.5f)*PI,c=spow(cosf(b),e);
  return o+V{r.x*c*spow(sinf(a),e2),r.y*spow(sinf(b),e),r.z*c*spow(cosf(a),e2)};
 });
}
// A cube Minkowski-summed with a sphere. Long, flat faces only need two triangles.
void box(V o,V size,M m,float r=.002,int steps=1){
 r=min(r,.495f*min({size.x,size.y,size.z}));
 if(r<.000015f){cube(o,size,m);return;}
 V ext=size*.5f,base=ext-V{r,r,r};
 for(int a=0;a<3;a++)for(float sign:{1.f,-1.f}){
  int b=(a+1)%3,c=(a+2)%3,s=steps*2+1;
  auto ax=[&](int k,int i){return i<=steps?-ext[k]+i*r/steps:ext[k]-(s-i)*r/steps;};
  grid(s,s,m,[&](float u,float v){
   V p{};p[a]=sign*ext[a];p[b]=ax(b,int(u*s+.5f));p[c]=ax(c,int(v*s+.5f));
   V q=p;for(int j=0;j<3;j++)q[j]=clamp(q[j],-base[j],base[j]);
   V n=norm(p-q);return vertex(o+q+n*r,n,.5f+sign*p[b]/size[b],.5f-p[c]/size[c]);
  });
 }
}
void block(V a,V b,M m,float r=.002,int steps=1){box((a+b)*.5,{abs(b.x-a.x),abs(b.y-a.y),abs(b.z-a.z)},m,r,steps);}
F along(V a,V b,V ref=X){
 V y=norm(b-a);if(abs(dot(y,ref))>.96)ref=abs(y.z)<.9?Z:Y;
 V z=norm(cross(ref,y));return {(a+b)*.5f,cross(y,z),y,z};
}
F basis(V o,V x,V y){V z=norm(cross(x,y));x=norm(x);return {o,x,cross(z,x),z};}
void beam(V a,V b,float w,float depth,M m,float r=.001,V ref=X){
 Local tr(along(a,b,ref));box(O,{w,len(b-a),depth},m,r);
}
void rod(V a,V b,float r,M m,int n=12,float r2=-1,bool caps=true){
 if(r2<0)r2=r;
 V y=b-a;if(len(y)<.000001f)return;
 F f=along(a,b);
 auto at=[&](float u){return f.x*sinf(TAU*u)+f.z*cosf(TAU*u);};
 grid(n,1,m,[&](float u,float v){V t=at(u);return vertex(ler(a,b,v)+t*ler(r,r2,v),t+f.y*((r-r2)/len(y)),u,1-v);});
 if(caps)for(int i=0;i<n;i++){
  V d=at(float(i)/n),e=at(float(i+1)/n);
  auto cap=[&](V o,V t,float s,V normal){
   return vertex(o+t*s,normal,.5f+.5f*dot(t,f.x),.5f+.5f*dot(t,f.z));
  };
  if(r>0)triangle(cap(a,O,r,-f.y),cap(a,d,r,-f.y),cap(a,e,r,-f.y),m);
  if(r2>0)triangle(cap(b,O,r2,f.y),cap(b,d,r2,f.y),cap(b,e,r2,f.y),m);
 }
}
// Radius/height pairs in order around the cross section, beginning at the underside.
using Profile=vector<pair<float,float>>;
void revolve(V o,Profile path,M m,int n=40,float zscale=1){
 for(size_t j=1;j<path.size();j++){
  auto [r0,y0]=path[j-1];auto [r1,y1]=path[j];
  grid(n,1,m,[&](float u,float v){
   float a=(u-.5f)*TAU,r=ler(r0,r1,v);
   return vertex(o+V{r*sinf(a),ler(y0,y1,v),r*zscale*cosf(a)},
     {sinf(a)*(y1-y0),r0-r1,cosf(a)*(y1-y0)/zscale},u,1-v);
  });
 }
}
void ring(V o,float R,float r,M m,int n=40,int sides=8,float zscale=1){
 grid(n,sides,m,[&](float u,float v){
  float a=TAU*u,b=TAU*v;
  V d{sinf(a),0,cosf(a)*zscale},k=d*cosf(b)+Y*sinf(b);
  return vertex(o+d*R+k*r,k,u,v);
 });
}
V cat(V a,V b,V c,V d,float t){
 return b+((c-a)+((a*2-b*5+c*4-d)+(b*3-a-c*3+d)*t)*t)*(.5f*t);
}
vector<V> curve(const vector<V>& pts,int sub){
 vector<V> p;int n=int(pts.size())-1;
 for(int i=0;i<n;i++)for(int j=0;j<sub;j++)p.push_back(cat(pts[max(0,i-1)],pts[i],pts[i+1],pts[min(n,i+2)],float(j)/sub));
 p.push_back(pts.back());return p;
}
void tube(const vector<V>& p,float r,M m,int sides=8,float end=-1){
 int n=p.size();if(n<2)return;if(end<0)end=r;
 V z=along(p[0],p[1]).z;
 vector<V> x(n),y(n);
 for(int i=0;i<n;i++){
  V t=norm(p[min(n-1,i+1)]-p[max(0,i-1)]);
  x[i]=norm(cross(t,z));z=y[i]=norm(cross(x[i],t));
 }
 grid(sides,n-1,m,[&](float u,float v){
  int j=int(v*(n-1)+.5f);V d=x[j]*cosf(TAU*u)+y[j]*sinf(TAU*u);
  return vertex(p[j]+d*ler(r,end,v),d,u,v);
 });
}
void wire(const vector<V>& p,float r,M m,int sub=6,int sides=8,float end=-1){tube(curve(p,sub),r,m,sides,end);}
void cable(initializer_list<V> p,float r=.002,M m=0x16151b){wire(p,r,m,7,8);}
vector<V> rounded(float w,float d,float corner,int steps=6){
 vector<V> path;
 for(int i=0;i<4;i++){
  float a=i*PI*.5f;
  V c{(i==0||i==3?1.f:-1.f)*(w*.5f-corner),0,(i<2?1.f:-1.f)*(d*.5f-corner)};
  for(int j=0;j<=steps;j++){float t=a+PI*.5f*j/steps;path.push_back(c+V{cosf(t),0,sinf(t)}*corner);}
 }
 return path;
}
// Rounded planform with a rolled top and bottom edge, in the XZ plane.
void slab(V o,V size,float corner,float bevel,M m,int steps=6){
 float h=size.y*.5f,w=size.x,d=size.z;
 corner=min(corner,min(w,d)*.499f);bevel=min(bevel,min(corner*.95f,h*.99f));
 vector<V> pts=rounded(w,d,corner,steps);int n=pts.size();
 auto side=[&](int i,float sign,float angle){
  float a=PI*.5f*((i/(steps+1))+float(i%(steps+1))/steps);
  V k{cosf(a),0,sinf(a)},normal=k*cosf(angle)+Y*(sign*sinf(angle));
  V p=pts[i]-k*bevel+normal*bevel+Y*(sign*(h-bevel));
  return vertex(o+p,normal,.5f+p.x/w,.5f+p.z/d);
 };
 for(int i=0;i<n;i++){
  int j=(i+1)%n;
  quad(side(i,-1,0),side(i,1,0),side(j,1,0),side(j,-1,0),m);
  for(float s:{-1.f,1.f}){
   if(bevel>0)for(int k=0;k<2;k++){
    float a=k*PI/4,b=a+PI/4;quad(side(i,s,a),side(j,s,a),side(j,s,b),side(i,s,b),m);
   }
   triangle(vertex(o+Y*(s*h),Y*s,.5,.5),side(i,s,PI*.5),side(j,s,PI*.5),m);
  }
 }
}
void panel(V o,V size,float rad,float bevel,M m,int steps=6){
 Local l(tilt(90,o));slab(O,{size.x,size.z,size.y},rad,bevel,m,steps);
}
