#pragma once
// 建築構件：公制貼圖座標的牆體、開窗立面
void quadUV(V a,V b,V c,V d,M m){V n=norm(cross(b-a,d-a));quad(vertex(a,n,0,1),vertex(b,n,1,1),vertex(c,n,1,0),vertex(d,n,0,0),m);}
void quadM(V a,V b,V c,V d,M m,float u0,float v0,float u1,float v1){V n=norm(cross(b-a,d-a));quad(vertex(a,n,u0,v0),vertex(b,n,u1,v0),vertex(c,n,u1,v1),vertex(d,n,u0,v1),m);}
void tb(V a,V b,M m){ // 公制 uv 的方塊（磁磚用）
 V p{min(a.x,b.x),min(a.y,b.y),min(a.z,b.z)},q{max(a.x,b.x),max(a.y,b.y),max(a.z,b.z)};
 quadM({p.x,p.y,q.z},{q.x,p.y,q.z},{q.x,q.y,q.z},{p.x,q.y,q.z},m,p.x,p.y,q.x,q.y);quadM({q.x,p.y,p.z},{p.x,p.y,p.z},{p.x,q.y,p.z},{q.x,q.y,p.z},m,-q.x,p.y,-p.x,q.y);
 quadM({q.x,p.y,q.z},{q.x,p.y,p.z},{q.x,q.y,p.z},{q.x,q.y,q.z},m,-q.z,p.y,-p.z,q.y);quadM({p.x,p.y,p.z},{p.x,p.y,q.z},{p.x,q.y,q.z},{p.x,q.y,p.z},m,p.z,p.y,q.z,q.y);
 quadM({p.x,q.y,q.z},{q.x,q.y,q.z},{q.x,q.y,p.z},{p.x,q.y,p.z},m,p.x,-q.z,q.x,-p.z);quadM({p.x,p.y,p.z},{q.x,p.y,p.z},{q.x,p.y,q.z},{p.x,p.y,q.z},m,p.x,p.z,q.x,q.z);}
F shiftF(V o){F f;f.o=o;return f;}
F wallF(V o,V r){r.y=0;r=norm(r);return {o,r,Y,cross(r,Y)};}   // x 往右（從外面看）、y 往上、z 朝外
struct Op{float x0,y0,x1,y1;};
// 挖洞牆：矩形開口之外以長方塊補滿，厚度 d（往內）
void holed(float x0,float y0,float x1,float y1,float d,vector<Op> op,M m){vector<float> ys{y0,y1};for(auto&o:op){for(float y:{o.y0,o.y1})if(y>y0&&y<y1)ys.push_back(y);}sort(ys.begin(),ys.end());for(size_t i=0;i+1<ys.size();i++){float a=ys[i],b=ys[i+1];if(b-a<1e-4f)continue;vector<P2> cut;for(auto&o:op)if(o.y0<b-1e-4f&&o.y1>a+1e-4f)cut.push_back({o.x0,o.x1});sort(cut.begin(),cut.end());float x=x0;for(auto&c:cut){if(c[0]>x+1e-4f)tb({x,a,-d},{c[0],b,0},m);x=max(x,c[1]);}if(x<x1-1e-4f)tb({x,a,-d},{x1,b,0},m);}}
void pane(float x0,float y0,float x1,float y1,float z,M gl,M fr,int nx=2,int ny=1,float w=.045f,float dep=.05f){ // 玻璃＋窗框
 {V a{x0,y0,z},b{x1,y0,z},c{x1,y1,z},d{x0,y1,z};quadUV(a,b,c,d,gl);}for(int i=0;i<=nx;i++){float x=ler(x0+w/2,x1-w/2,float(i)/nx);bounds({x-w/2,y0,z+.004f},{x+w/2,y1,z+dep},fr);}for(int i=0;i<=ny;i++){float y=ler(y0+w/2,y1-w/2,float(i)/ny);bounds({x0,y-w/2,z+.004f},{x1,y+w/2,z+dep*.9f},fr);}}
M glassM(float curtain=.3f,float refl=.10f){static int n=0;n++;return mt(0x20272c,.03f,7,fmodf(n*.6180339f,1),curtain,refl,0);}
