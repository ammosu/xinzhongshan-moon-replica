#pragma once
// 植物：葉片為折面四角形，枝葉做成原型後以實例擺放；每株有自己的亂數編號
void leaf(V o,V d,V up,float l,float w,M m,float droop=.15f){d=norm(d);V s=cross(d,up);if(dot(s,s)<1e-6f)s=cross(d,X);s=norm(s);up=cross(s,d);V p1=o+d*(l*.42f)+up*(l*.05f),p2=o+d*l-up*(l*droop);V a=p1+s*(w*.5f)+up*(w*.10f),b=p1-s*(w*.5f)+up*(w*.10f);V n1=norm(cross(p1-o,a-o)),n2=norm(cross(b-o,p1-o));if(dot(n1,up)<0)n1=-n1;if(dot(n2,up)<0)n2=-n2;
 triangle({o,0,n1,0},{a,1,n1,.45f},{p2,0,n1,1},m);triangle({o,0,n2,0},{p2,0,n2,1},{b,-1,n2,.45f},m);}
// 細緻葉：三段彎垂、葉寬依橢圓輪廓變化、沿中肋微折。curl 為葉尖下垂量
void leafE(V o,V d,V up,float l,float w,M m,float curl=.3f,float fold=.18f,float peak=.42f){d=norm(d);V s=cross(d,up);if(dot(s,s)<1e-6f)s=cross(d,X);s=norm(s);up=cross(s,d);const float T[4]={0,.30f,.68f,1};V c[4],L[4],R[4];for(int i=0;i<4;i++){float t=T[i],q=t<peak?t/peak:(1-t)/(1-peak),hw=(i==0||i==3)?0:w*.5f*powf(max(0.f,q),.55f)*1.02f;c[i]=o+d*(l*(t-.18f*curl*t*t))-up*(l*curl*t*t*.75f);L[i]=c[i]-s*hw+up*(hw*fold*2);R[i]=c[i]+s*hw+up*(hw*fold*2);}
 for(int k=0;k<2;k++){V*E=k?R:L;float sx=k?1:-1;V n[4];for(int i=0;i<4;i++){V a=c[min(3,i+1)]-c[max(0,i-1)],b=(k?s:-s)+up*(fold*2);n[i]=norm(k?cross(b,a):cross(a,b));if(dot(n[i],up)<0&&i<2)n[i]=-n[i];if(i&&dot(n[i],n[i-1])<0)n[i]=-n[i];}
  auto A=[&](int i){return Vertex{c[i],0,n[i],T[i]};};auto B=[&](int i){return Vertex{E[i],sx,n[i],T[i]};};triangle(A(0),B(1),A(1),m);triangle(A(1),B(1),B(2),m);triangle(A(1),B(2),A(2),m);triangle(A(2),B(2),A(3),m);}}
M lf(int c,float vary=.5f,float trans=.35f,float rough=.42f,float yel=0){return mt(c,.45f,8,vary,trans,rough,yel);}
int leafPart(const function<void()>&f){int p=newPart();parts[p].leaf=true;Into i(p);Local l{F{}};F keep=frame;frame=F{};f();frame=keep;return p;}
extern Poly LPOLY;bool SOUTH=false;   // SOUTH：正在擺南側植物，不做左花台範圍檢查
void put(int part,V o,V up,float s,float turn,u32 seed){if(WALK&&!SOUTH&&o.y<1.3f&&o.x<-2&&o.x>-10&&(o.z>-4.5f||(o.z>-7.3f&&o.x<-4.6f))&&o.z<9&&!inside(LPOLY,o.x,o.z))return;up=norm(up);V x=norm(cross(up,fabsf(up.y)<.95f?Y:X)),z=cross(x,up);float c=cosf(turn),q=sinf(turn);V a=x*c+z*q,b=z*c-x*q;F f{o,a*s,up*s,b*s};insts.push_back({f,part,seed});}
void putL(int part,V o,V up,float s,float turn,u32 seed){F f=frame;put(part,f.o+f.x*o.x+f.y*o.y+f.z*o.z,f.x*up.x+f.y*up.y+f.z*up.z,s,turn,seed);}   // 局部座標框內擺葉簇
struct Tip{V p,d;float r;};
// 遞迴分枝，回傳末梢
void branch(V o,V d,float L,float r,int depth,int kids,float spread,float up,float wob,M bk,vector<Tip>&tips,float shrink=.68f){V a=o,k=d;vector<V> p{o};int n=4;for(int i=0;i<n;i++){k=norm(k+rndDir()*wob+Y*up);a=a+k*(L/n);p.push_back(a);}float e=r*(depth?.62f:.45f);wire(p,r,bk,3,r>.03f?10:r>.012f?7:4,e);if(!depth){tips.push_back({a,k,e});return;}for(int i=0;i<kids;i++){V q=norm(k+rndDir()*spread);float t=i==0?1:rnd(.45f,1);V s=t>=.999f?a:p[1+int(rnd(1,n-.01f))];branch(s,i==0?norm(k+rndDir()*spread*.4f):q,L*shrink*rnd(.8f,1.2f),e*(i==0?1.f:.75f),depth-1,kids,spread,up,wob,bk,tips,shrink);}}
#include "trees.hpp"
