#pragma once
// 走路版南段細部：大榕樹、撐傘人偶、紅葉花台、電梯前平台與圓角管欄、東側雙層欄杆、標誌牌。位置量自 a_0322–a_0358。
// 東側南段欄杆（a_0326、a_0342、a_0346）：立柱往外傾，兩道橫桿離柱腳 (外 .26, 高 .50)、(外 .48, 高 .85)，柱距約 1 m
void railPair(vector<V> p){
 M st=mt(0xc7c9cb,.22f,10,.12f,0,0,0,1),po=mt(0x3d352f,.55f);auto c=curve(p,10);int n=c.size();vector<V> lo,hi,ex;
 for(int i=0;i<n;i++){V t=c[min(i+1,n-1)]-c[max(i-1,0)];t.y=0;t=norm(t);V e{-t.z,0,t.x};if(e.x<0)e=-e;V b=c[i];b.y=sR(b.z)+.03f;c[i]=b;ex.push_back(e);float m=smooth(22.6f,25.6f,b.z);V h=b+e*ler(-.17f,.48f,m)+Y*ler(.89f,.85f,m);hi.push_back(h);lo.push_back(b+(h-b)*.57f);}

#ifdef ROUTE
 {vector<V> g;for(auto&q:hi)g.push_back(q+Y*.0225f);grindAdd(g,GR_RAIL,true);}
#endif
 // 南端上下桿以 U 形彎相接；北端上桿平順接到單桿欄杆，下桿從第二支立柱起
 V t1=norm(c[n-1]-c[n-2]);vector<V> loop;for(int i=0;i<n;i++)if(c[i].z>23.55f)loop.push_back(lo[i]);ball(loop[0],{.0225f,.0225f,.0225f},st,14,8);for(int i=1;i<12;i++){float a=i/12.f*PI;loop.push_back(ler(lo[n-1],hi[n-1],.5f-.5f*cosf(a))+t1*(.19f*sinf(a)));}for(int i=n-1;i>=0;i--)loop.push_back(hi[i]);
 V s0=RAIL_END;auto g=curve({hi[2],hi[0],s0-RAIL_DIR*.02f,s0-RAIL_DIR*.3f},8);for(size_t i=9;i<=16;i++)loop.push_back(g[i]);tube(loop,.0225f,st,14);
 float acc=.8f;for(int i=1;i<n;i++){acc+=len(c[i]-c[i-1]);if(acc<1.0f)continue;acc=0;V t=norm(c[i]-c[i-1]);for(float s:{-.016f,.016f})beam(c[i]+t*s-Y*.05f,hi[i]+t*s-Y*.01f,.045f,.010f,po,.001f,ex[i]);}
}
// 圓角管欄一片：a→b 為底邊兩端，h 高
void loopPanel(V a,V b,float h,M st){V t=norm(b-a);const float r=.12f;vector<V> p{a-Y*.05f};for(int i=0;i<=6;i++){float q=i/6.f*PI/2;p.push_back(a+t*(r*(1-cosf(q)))+Y*(h-r+r*sinf(q)));}for(int i=0;i<=6;i++){float q=i/6.f*PI/2;p.push_back(b-t*(r*(1-sinf(q)))+Y*(h-r+r*cosf(q)));}p.push_back(b-Y*.05f);tube(p,.024f,st,12);rod(a+Y*(h*.52f),b+Y*(h*.52f),.017f,st,10,-1,false);}
#ifndef ROUTE
// 紅葉花台與電梯前平台
void redBed(M gran,M soil){
 auto topE=[](float z){return lut({{20.f,1.34f},{20.4f,1.36f},{21.6f,1.62f},{23.2f,1.95f},{25,2.15f},{26.8f,2.25f},{28.8f,2.3f}},z);};auto deck=[](float z){return lut({{20.4f,1.36f},{23,1.54f},{25,1.60f},{28,1.62f},{30,1.67f},{33,1.80f}},z);};
 M wl(0x777b80,.75f,0,0,0,2,1,.30f,.6f,.15f),cp(0x93979b,.72f,0,0,0,2,1,.2f,.6f,.1f),jt=mt(0x2a2c2e,.9f),st=mt(0xc7c9cb,.22f,10,.12f,0,0,0,1),po=mt(0x3d352f,.55f);
 Poly o=smoothPoly({{2.95f,28.8f},{2.15f,26.8f},{1.50f,25.0f},{1.05f,23.2f},{.66f,21.6f},{.34f,20.72f},{-.08f,20.26f},{-.58f,20.20f},{-.98f,20.50f},{-1.12f,21.2f},{-.95f,23.0f},{-.52f,24.8f},{.0f,26.4f},{.7f,28.0f},{1.3f,29.2f}},8,true);
 int n=o.size();while(n>2&&hypotf(o[n-1][0]-o[0][0],o[n-1][1]-o[0][1])<.01f)n--;float A=0;for(int i=0;i<n;i++){auto&a=o[i];auto&b=o[(i+1)%n];A+=a[0]*b[1]-b[0]*a[1];}float sg=A>0?1.f:-1.f;
 auto west=[&](int i){return i>n*8/15;};vector<V> p(n),e(n);for(int i=0;i<n;i++){auto&a=o[(i+n-1)%n];auto&b=o[(i+1)%n];V t=norm(V{b[0]-a[0],0,b[1]-a[1]});e[i]=V{t.z*sg,0,-t.x*sg};float z=o[i][1],y=topE(z);float w=sat((float(i)/n-.50f)/.10f)*sat((1.f-float(i)/n)/.04f);p[i]={o[i][0],ler(y,min(y,1.78f),w),z};}
 const float prof[][2]={{.030f,0},{.0f,-.10f},{.0f,-.022f},{-.007f,-.007f},{-.022f,.0f},{-.13f,.0f},{-.13f,-.16f}};
 float run=0;for(int i=0;i<n;i++){int j=(i+1)%n;auto P=[&](int k,int q){V b=p[k]+e[k]*prof[q][0];if(q==0)b.y=west(k)?1.2f:.25f;else b.y+=prof[q][1];return b;};for(int q=0;q<6;q++){V a=P(i,q),b=P(j,q),c=P(j,q+1),d=P(i,q+1);if(len(a-b)<1e-4f)continue;V nn=norm(cross(b-a,d-a)),want=q<4?e[i]+Y*(q>1?.8f:0):q==4?Y:-e[i];if(dot(nn,want)<0)face(b,a,d,c,q?cp:wl);else face(a,b,c,d,q?cp:wl);}run+=len(p[j]-p[i]);if(run>1.55f&&!west(i)){run=0;beam(P(i,0)+e[i]*.002f,P(i,1)+e[i]*.002f,.008f,.006f,jt,.0005f,e[i]);beam(P(i,2)+e[i]*.001f,P(i,5)+Y*.001f,.006f,.004f,jt,.0005f,Y);}}
 Poly in;Heights h;for(int i=0;i<n;i++){V q=p[i]-e[i]*.12f;in.push_back({q.x,q.z});if(i%4==0)h.k.push_back({q.x,q.y-.09f,q.z});}fillPoly(in,h,.10f,soil);
 // 一株株疏植的紅葉灌木：細莖、葉叢在梢頭，株間看得到土
 {Seed sd(207);vector<int> rp;for(int i=0;i<5;i++)rp.push_back(hedgeSprig(i==4?vector<int>{0x5a5a34,0x7a5a34,0x8a4a30}:vector<int>{0x8a3f2e,0x9c4a34,0x6a3428,0x54302a},.046f,34,.17f,1700+i,.6f));M tw=mt(0x4a3428,.9f);Poly q;for(int i=0;i<n;i++){V v=p[i]-e[i]*.24f;q.push_back({v.x,v.z});}
  for(float z=20.4f;z<29;z+=.33f)for(float x=-1.2f;x<3;x+=.36f){V g{x+rnd(-.12f,.12f),0,z+rnd(-.12f,.12f)};if(!inside(q,g.x,g.z)||rnd()<.10f)continue;g.y=h(g.x,g.z);int m=3+rng()%4;float H=rnd(.75f,1.2f);for(int k=0;k<m;k++){float a=k*TAU/m+rnd(-.5f,.5f),s=rnd(.05f,.15f);V t=g+V{cosf(a)*s,rnd(.16f,.36f)*H,sinf(a)*s};wire({g,ler(g,t,.5f)+Y*.02f,t},.0045f,tw,3,5,.0025f);put(rp[rng()%5],t,norm(V{cosf(a)*.5f,1,sinf(a)*.5f}),rnd(.75f,1.15f)*H,rnd(0,TAU),rng());}}}
 // 平台：洗石子面、深色塊、切縫、邊牆
 {M pv(0xa6a8ab,.74f,0,0,0,2,1,.12f,.5f,.0f),dk(0x74787d,.74f,0,0,0,2,1,.12f,.5f,.2f);auto xe=[](float z){return lut({{20.4f,-.9f},{21.2f,-1.02f},{23,-.85f},{24.8f,-.42f},{26.4f,.1f},{28,.8f},{29,2.2f},{29.6f,3.05f},{31.5f,3.2f},{33.2f,3.45f}},z);};const float xw=-3.12f;for(float z=20.55f;z<33.f;z+=.35f){float a=z,b=min(z+.35f,33.2f);face({xw,deck(b),b},{xe(b),deck(b),b},{xe(a),deck(a),a},{xw,deck(a),a},pv);face({xw-.02f,.2f,a},{xw-.02f,.2f,b},{xw-.02f,deck(b)+.06f,b},{xw-.02f,deck(a)+.06f,a},wl);face({xw-.02f,deck(a)+.06f,a},{xw-.02f,deck(b)+.06f,b},{xw+.16f,deck(b)+.06f,b},{xw+.16f,deck(a)+.06f,a},cp);face({xw+.16f,deck(a)+.06f,a},{xw+.16f,deck(b)+.06f,b},{xw+.16f,deck(b)-.02f,b},{xw+.16f,deck(a)-.02f,a},cp);}
  float y=deck(20.55f);face({xe(20.55f)+.2f,.2f,20.53f},{xw-.02f,.2f,20.53f},{xw-.02f,y+.06f,20.53f},{xe(20.55f)+.2f,y+.06f,20.53f},wl);face({xw-.02f,y+.06f,20.53f},{xw-.02f,y+.06f,20.71f},{xe(20.55f)+.2f,y+.06f,20.71f},{xe(20.55f)+.2f,y+.06f,20.53f},cp);face({xw,y+.06f,20.71f},{xw,y-.02f,20.71f},{xe(20.55f)+.2f,y-.02f,20.71f},{xe(20.55f)+.2f,y+.06f,20.71f},cp);
  fillPoly(smoothPoly({{-2.95f,23.0f},{-2.2f,24.2f},{-1.35f,23.7f},{-1.7f,22.6f},{-2.3f,22.1f}},3,true),[&](float,float z){return deck(z)+.004f;},.12f,dk);for(float z:{21.9f,24.9f,26.4f})face({xw+.16f,deck(z)+.003f,z+.005f},{xe(z),deck(z)+.003f,z+.005f},{xe(z),deck(z)+.003f,z-.005f},{xw+.16f,deck(z)+.003f,z-.005f},jt);
  for(int i=0;i<7;i++){float a=20.85f+i*1.6f;loopPanel({xw+.07f,deck(a)+.06f,a},{xw+.07f,deck(a+1.5f)+.06f,a+1.5f},.93f,st);}loopPanel({xw+.2f,y+.06f,20.62f},{xe(20.55f)-.35f,y+.06f,20.62f},.93f,st);
  vector<V> r;for(float z=20.95f;z<27.3f;z+=.35f)r.push_back({xe(z)-.24f,max(2.20f,deck(z)+.62f),z});V a=r[0],b=r.back();r.insert(r.begin(),{V{a.x-.02f,a.y-.35f,a.z-.13f},V{a.x-.01f,a.y-.10f,a.z-.12f},V{a.x,a.y-.02f,a.z-.06f}});r.push_back(b+V{.02f,-.03f,.06f});tube(r,.0225f,st,14);for(float z=21.1f;z<27.2f;z+=1.1f){V f{xe(z)-.12f,deck(z)-.02f,z-.08f},t{xe(z)-.24f,max(2.20f,deck(z)+.62f)-.01f,z+.06f};for(float s:{-.016f,.016f})beam(f+Z*s,t+Z*s,.045f,.010f,po,.001f,X);}}
 (void)gran;
}
#else   // 走路版見 elev.hpp
void redBed(M,M){}
#endif
#ifdef ROUTE
#include "banyan.hpp"
#else
// 大榕樹（a_0322–a_0346）：基部 (14.6,25.1)，冠寬約 8.8 m、頂高約 10 m；枝條外張、下緣鬆散看得到枝骨，氣根成束
void banyan(){
 V o{14.6f,sLE(25),25.1f};M b1=mt(0x43362e,.95f,9,.3f,.45f),b2=mt(0x594539,.95f,9,.2f,.6f),b3=mt(0x6c5e50,.9f,9,.2f,.3f);Seed sd(231);vector<int> bg;for(int i=0;i<5;i++)bg.push_back(sprigBroad(i==3?0x587c33:i==4?0x40662a:0x28491f,i==3?0x748f3c:0x3c5f2a,.064f,.034f,30,.36f,1500+i));
 // 樹幹：多股貼合，約 1.6 m 起分岔
 for(int i=0;i<11;i++){float a=i*TAU/11+rnd(-.25f,.25f),r=i<4?.16f:.44f;V d{cosf(a),0,sinf(a)};wire({o+d*(r+.28f)-Y*.12f,o+d*(r+.08f)+Y*.35f,o+d*r+Y*1.0f+rndDir()*.05f,o+d*(r+.10f)+Y*1.9f},rnd(.16f,.25f),i&1?b1:b2,7,10,.13f);}
 for(int i=0;i<130;i++){float a=rnd(0,TAU),r=rnd(.42f,.80f),y1=rnd(.9f,2.5f),q=rnd(.35f,1.2f);V d{cosf(a),0,sinf(a)};wire({o+d*r+Y*y1,o+d*(r*.92f)+Y*(y1*.5f)+rndDir()*.05f,o+d*(.62f+.2f*q)+Y*.25f,o+d*(.7f+q)-Y*.04f},rnd(.012f,.045f),i%3?b2:b1,5,6);}
 // 主枝：低的往外平伸、高的往上散開；葉叢中心平均鋪滿冠形，再從最近的主枝接細枝過去
 const V cc=o+V{.5f,5.75f,0};const V cr{4.5f,4.0f,4.4f};vector<V> lb;auto col=[&](float t){return t<.5f?b1:b2;};
 for(int i=0;i<21;i++){float a=i*2.39996f+rnd(-.2f,.2f);V d{cosf(a),0,sinf(a)};int kd=i%3;float out=kd==0?rnd(3.2f,4.0f):kd==1?rnd(2.0f,3.2f):rnd(.3f,1.7f);float yE=kd==0?rnd(3.4f,5.4f):cc.y-o.y+cr.y*.80f*sqrtf(max(.1f,1-sq(out/4.5f)));V s=o+d*.42f+Y*rnd(1.1f,1.9f),e=o+d*out+Y*yE+V{.5f*out/4,0,0};
  vector<V> k{s,ler(s,e,.30f)+d*(kd<2?.25f:.05f)-Y*(kd==0?.12f:0)+rndDir()*.12f,ler(s,e,.65f)-Y*(kd<2?.16f:0)+rndDir()*.22f,e};wire(k,rnd(.075f,.135f),col(rnd()),8,10,.022f);auto c=curve(k,8);for(size_t q=c.size()/4;q<c.size();q++)lb.push_back(c[q]);}
 vector<V> cl;for(int tr=0;tr<9000&&cl.size()<118;tr++){V d=rndDir();float q=powf(rnd(),.30f);V p=cc+V{d.x*cr.x*q,d.y*cr.y*q,d.z*cr.z*q};float h=hypotf(p.x-o.x-.4f,p.z-o.z);if(p.y<o.y+2.7f||(p.y<o.y+4.4f&&h<(o.y+4.9f-p.y)*1.5f))continue;bool ok=true;for(auto&x:cl)if(len(x-p)<.92f)ok=false;if(ok)cl.push_back(p);}
 for(auto&g:cl){V p=lb[0];float best=1e9f;for(auto&x:lb){float d=len(x-g)+max(0.f,x.y-g.y)*.8f;if(d<best){best=d;p=x;}}V u=norm(norm(g-(cc-Y*2.f))+Y*.55f+rndDir()*.25f);wire({p,ler(p,g,.5f)+rndDir()*.10f-Y*.05f,g,g+u*.45f},rnd(.014f,.028f),b3,5,6,.005f);
  for(int j=0;j<5;j++){V m=g+norm(u+rndDir()*1.0f)*rnd(.45f,1.0f);wire({ler(p,g,rnd(.7f,1)),ler(g,m,.4f)+rndDir()*.05f,m},.0065f,b3,4,4,.003f);for(int l=0;l<19;l++){float f=rnd();V x=ler(g,m,f)+rndDir()*rnd(.05f,.40f);put(bg[rng()%5],x,norm(u*.7f+(x-g)*.5f+Y*.5f+rndDir()*.5f),rnd(.85f,1.35f),rnd(0,TAU),rng());}}
  if(g.y<o.y+6&&rnd()<.6f){V f=ler(p,g,rnd(.1f,.6f));float z=rnd(.5f,1.8f);for(int j=0;j<4;j++)wire({f+rndDir()*.05f,f-Y*(z*.5f)+rndDir()*.06f,f-Y*(z*rnd(.7f,1.f))+rndDir()*.08f},rnd(.0035f,.008f),b2,4,4);}}
 // 主幹旁垂到地面的氣根束
 for(int b=0;b<4;b++){float a=b*1.7f+.6f,r=rnd(.7f,1.3f);V f=o+V{cosf(a)*r,rnd(4.0f,5.0f),sinf(a)*r};for(int j=0;j<9;j++)wire({f+rndDir()*.07f,V{f.x,2.6f,f.z}+rndDir()*.07f,V{ler(f.x,o.x,.35f),1.2f,ler(f.z,o.z,.35f)}+rndDir()*.06f},rnd(.007f,.016f),b2,5,5);}
}
#endif
// 撐傘人偶（a_0332）：腳底 (6.67,37.68)，總高 2.07 m，面向走道
void mascot(){
#ifdef ROUTE
 const V fw=norm(V{1,0,-.02f}),rt=norm(V{-.02f,0,-1}),f=Z,r=X;
#else
 const V fw=norm(V{.99f,0,-.15f}),rt=norm(V{-.15f,0,-.99f}),f=Z,r=X;
#endif
 auto W=[](float x,float y,float z){return V{x,y,z};};   // 以下座標：x 觀者右、y 上、z 朝走道
 {Local l(F{V{RT(6.67f,6.63f),sR(37.7f)+RT(.05f,.085f),RT(37.68f,38.30f)},RT(rt,rt*1.07f),RT(Y,Y*1.07f),RT(fw,fw*1.07f)});
 M wh=mt(0xeceae2,.45f),sk=mt(0xe8cdb0,.5f),ye=mt(0xe2b01e,.5f),te=mt(0x1c5468,.5f),gn=mt(0x2f8a58,.5f),bk=mt(0x17181a,.4f),um=RT(mt(0xc4d2e4,.38f),mt(0xa9bbd4,.42f)),ui=mt(0x8fa0b6,.6f),pk=mt(0xe3a89a,.6f),bs=mt(0xb9b6ac,.8f,3,.4f),cr=mt(0xefe3b0,.35f);
 auto b=[&](float x,float y,float z,V s,M m,int a=28,int c=16){ball(W(x,y,z),s,m,a*5/2,c*5/2);};
 bounds(W(-.30f,-.03f,-.24f),W(.30f,.0f,.26f),bs);
 for(float s:{-.11f,.11f}){b(s,.09f,.02f,{.115f,.085f,.13f},ye);b(s,.17f,-.01f,{.085f,.10f,.085f},ye);b(s,.30f,-.01f,{.085f,.12f,.085f},wh);}
 b(.02f,.46f,0,{.19f,.21f,.16f},wh);b(.02f,.40f,.0f,{.185f,.17f,.165f},wh);
 b(.03f,.95f,0,{.355f,.325f,.32f},wh,40,24);b(.055f,.905f,.075f,{.265f,.235f,.262f},sk,36,22);   // 頭套與臉
 for(float s:{-.20f,.31f})b(s,.83f,.245f,{.045f,.03f,.03f},pk,14,8);b(.055f,.875f,.332f,{.033f,.028f,.022f},bk,16,10);
 for(float s:{-1.f,1.f}){wire({W(.055f+s*.075f,.945f,.325f),W(.055f+s*.125f,.938f,.315f),W(.055f+s*.175f,.945f,.292f)},.0075f,bk,4,6);wire({W(.055f+s*.08f,1.02f,.312f),W(.055f+s*.135f,1.045f,.292f)},.0085f,bk,2,6);wire({W(.055f,.805f,.332f),W(.055f+s*.035f,.79f,.327f)},.006f,bk,2,6);}
#ifndef ROUTE
 for(int i=0;i<9;i++){float t=i/8.f;b(ler(-.24f,-.50f,t),ler(1.12f,1.33f,t)-.05f*sinf(t*PI),-.02f,{.11f*(1-.86f*t)+.012f,.115f*(1-.75f*t)+.012f,.045f*(1-.5f*t)},te,18,10);}   // 左耳
#else
 {auto loft=[&](vector<V> c,function<P2(float)> r,V flat,M mm){c=curve(c,6);int n=c.size();const int N=28;auto S=[&](int i,int k){V t=norm(c[min(n-1,i+1)]-c[max(0,i-1)]),a_=norm(flat-t*dot(flat,t)),w=cross(t,a_);P2 q=r(i/(n-1.f));float g=k*TAU/N;return c[i]+w*(cosf(g)*q[0])+a_*(sinf(g)*q[1]);};auto Nn=[&](int i,int k){V d=norm(cross(S(i,k+1)-S(i,k-1),S(min(n-1,i+1),k)-S(max(0,i-1),k)));return dot(d,S(i,k)-c[i])<0?-d:d;};for(int i=0;i+1<n;i++)for(int k=0;k<N;k++)quad(vertex(S(i,k),Nn(i,k),0,0),vertex(S(i,k+1),Nn(i,k+1),1,0),vertex(S(i+1,k+1),Nn(i+1,k+1),1,1),vertex(S(i+1,k),Nn(i+1,k),0,1),mm);};
  // 葉形大耳：根部窄、中段寬、尖端收；中間一道淺脊
  loft({W(-.20f,1.08f,-.02f),W(-.36f,1.13f,-.03f),W(-.48f,1.24f,-.03f),W(-.52f,1.40f,-.02f)},[](float t){float w=.030f+.108f*powf(sinf(PI*min(1.f,.10f+.90f*t)),.75f);return P2{max(.004f,w*(t>.97f?.3f:1.f)),max(.004f,.034f*(1-.75f*t))};},f,te);
  loft({W(-.24f,1.10f,.012f),W(-.36f,1.13f,.004f),W(-.47f,1.24f,-.004f),W(-.51f,1.37f,-.01f)},[](float t){return P2{.012f*(1-t)+.003f,.006f};},f,mt(0x143f52,.5f));}
#endif
 b(.27f,1.20f,-.01f,{.075f,.11f,.04f},gn,18,10);b(.03f,1.285f,.0f,{.03f,.05f,.03f},wh,12,8);
 {V c=W(.17f,1.335f,.06f);V p[10];for(int i=0;i<10;i++){float a=PI/2+i*PI/5+.12f,R=i&1?.062f:.125f;p[i]=r*(cosf(a)*R)+Y*(sinf(a)*R);}for(int i=0;i<10;i++){V u=p[i],v=p[(i+1)%10];auto T=[&](V x,V y,V z){V n=norm(cross(y-x,z-x));triangle(vertex(c+x,n,0,0),vertex(c+y,n,0,0),vertex(c+z,n,0,0),ye);};T(f*.05f,u,v);T(-f*.05f,v,u);}}
 for(float s:{-1.f,1.f})b(.03f+s*.07f,.655f,.13f,{.075f,.032f,.045f},te,16,8);RT(b(.035f,.60f,.165f,{.038f,.038f,.02f},ye,12,8),(void)0);
#ifdef ROUTE
 {V c=W(.035f,.585f,.182f);V p[10];for(int i=0;i<10;i++){float a=PI/2+i*PI/5,R=i&1?.030f:.066f;p[i]=r*(cosf(a)*R)+Y*(sinf(a)*R)-f*(.10f*R*R*20);}for(int i=0;i<10;i++){V u=p[i],v=p[(i+1)%10],n=norm(cross(u-f*.02f,v-f*.02f));if(dot(n,f)<0)n=-n;triangle(vertex(c+f*.018f,n,0,0),vertex(c+u,n,0,0),vertex(c+v,n,0,0),ye);}}
#endif

#ifndef ROUTE
 for(int i=0;i<6;i++){float t=i/5.f;b(ler(.17f,.36f,t),ler(.55f,.47f,t),ler(.0f,.16f,t),V{.065f,.065f,.065f}*(1-.1f*t),wh,16,10);b(ler(-.13f,.02f,t),ler(.55f,.43f,t),ler(.02f,.21f,t),V{.062f,.062f,.062f},wh,16,10);}
#else
 for(int s=0;s<2;s++){vector<V> c=s?vector<V>{W(-.13f,.56f,.01f),W(-.17f,.48f,.09f),W(-.09f,.43f,.20f),W(.02f,.425f,.235f)}:vector<V>{W(.16f,.56f,.0f),W(.26f,.50f,.05f),W(.33f,.45f,.12f),W(.40f,.435f,.17f)};wire(c,.062f,wh,8,20,.052f);ball(c[0],{.066f,.066f,.066f},wh,20,14);V e=c.back();ball(e,{.056f,.052f,.056f},wh,24,16);
  for(int k=0;k<3;k++){float a=(k-1)*.55f;if(s)ball(e+V{.012f+.012f*(k-1),.028f*(k-1.f),.045f},{.030f,.017f,.020f},wh,12,8);else ball(e+r*(.045f*sinf(a+.5f))+f*(.05f*cosf(a))+Y*.012f,{.018f,.015f,.024f},wh,12,8);}}
#endif
 b(.41f,.52f,.17f,{.085f,.085f,.085f},cr,24,14);b(.035f,.41f,.23f,{.05f,.05f,.045f},bk,14,8);
 // 傘：八瓣、下緣內凹成弧，整體往左傾
 {V ax=norm(r*-.20f+Y*1.f+f*.06f),c=RT(W(-.21f,1.50f,.06f),W(-.20f,1.60f,.42f)),u=norm(cross(ax,f)),v=cross(u,ax);const int N=64,K=12;auto S=[&](int i,int k,float th){float a=i*TAU/N,t=k/float(K),lb=fabsf(sinf(a*4)),R=RT(.72f,.655f)-th,el=t*PI/2;float rr=R*cosf(el)*(1-.018f*lb*(1-t)),y=(.57f-th)*sinf(el)+(1-t)*(1-t)*(1-t)*lb*.055f+.012f*t*(1-t)*lb;return c+u*(cosf(a)*rr)+v*(sinf(a)*rr)+ax*y;};
  for(int s=0;s<2;s++){float th=s?.014f:0;for(int i=0;i<N;i++)for(int k=0;k<K;k++){V a=S(i,k,th),b2=S(i+1,k,th),d=S(i+1,k+1,th),e=S(i,k+1,th);auto nm=[&](int i,int k){V q=norm(cross(S(i+1,k,th)-S(i-1,k,th),S(i,min(k+1,K),th)-S(i,max(k-1,0),th)));if(k==K)q=ax;if(dot(q,S(i,k,th)-c)<0)q=-q;return s?-q:q;};Vertex A=vertex(a,nm(i,k),0,0),B=vertex(b2,nm(i+1,k),0,0),C=vertex(d,nm(i+1,k+1),0,0),D=vertex(e,nm(i,k+1),0,0);M m=s?ui:um;if(s){triangle(A,C,B,m);triangle(C,A,D,m);}else{triangle(A,B,C,m);triangle(C,D,A,m);}}}
  for(int i=0;i<8;i++){vector<V> q;for(int k=0;k<=K;k+=2)q.push_back(S(i*8,k,.016f));wire(q,.004f,bk,2,5);}rod(RT(W(.05f,.36f,.25f),W(.045f,.36f,.27f)),c+ax*.55f,.013f,bk,10);rod(c+ax*.55f,c+ax*.63f,.012f,bk,8,.005f);}
 }
 // 站牌與木牌
 {Local k(F{V{RT(6.17f,6.02f),sR(36.2f)+RT(.05f,.075f),RT(36.15f,36.78f)},rt,Y,fw});const V p{0,0,0};M fr=mt(0x26282a,.5f),wh=mt(0xeceae2,.45f);bounds({-.17f,0,-.12f},{.17f,.05f,.12f},mt(0x9a9a96,.85f,3,.4f));rod(p,p+Y*1.22f,.016f,fr,8);bounds({-.165f,.62f,-.03f},{.165f,1.16f,.03f},fr);Canvas c(300,500,0xf0f1ee);c.fx.bold=.03f;c.text(80,90,46,"雙連站",0x222426,4);c.text(38,170,32,"帶著微笑一起搭",0x222426,4);c.fill(60,205,180,3,0x222426);c.dot2(150,206,12,0x222426);c.text(98,300,34,"下一站",0x222426,4);c.fx.bold=.05f;c.text(70,400,78,"回家",0x222426,4);c.art("nightbus",.95f);quadUV({-.145f,.64f,.032f},{.145f,.64f,.032f},{.145f,1.14f,.032f},{-.145f,1.14f,.032f},c.material(.5f));
  V q=p+Y*1.34f;rod(q-f*.03f,q+f*.03f,.145f,fr,36);rod(q-f*.032f,q+f*.034f,.128f,mt(0xd2323a,.45f),36);wire({q+r*.07f+Y*.05f+f*.037f,q-r*.03f+Y*.055f+f*.037f,q-r*.05f+Y*.01f+f*.037f,q+r*.05f-Y*.01f+f*.037f,q+r*.03f-Y*.055f+f*.037f,q-r*.07f-Y*.05f+f*.037f},.013f,wh,5,6);}
 {Local k(F{V{RT(6.39f,6.50f),sR(36.6f)+RT(.05f,.055f),RT(36.61f,37.32f)},rt,Y,fw});M wd=RT(mt(0xb08a55,.8f,9),mt(0xc8a066,.65f));bounds({-.015f,0,-.01f},{.015f,.34f,.01f},wd);bounds({-.14f,.30f,-.012f},{.14f,.42f,.012f},wd);
#ifdef ROUTE
  box({0,.375f,.004f},{.36f,.125f,.022f},wd,.004f);rod({-.135f,.375f,.014f},{-.135f,.375f,.0165f},.024f,mt(0xc2492e,.6f),16);for(int k=0;k<5;k++)bounds({-.095f+k*.048f,.350f,.0150f},{-.062f+k*.048f,.396f,.0158f},mt(0xc2492e,.6f));
#endif
 }
}
// 榕樹花圃：泥土、細路緣、紅葉、禁止進入與橘色方向牌
void banyanBed(M soil){
 auto h=[](float,float z){return sLE(z)+.045f;};Poly b=smoothPoly({{10.85f,18.0f},{11.12f,20.0f},{11.42f,22.0f},{11.68f,24.2f},{11.88f,25.6f},{12.22f,27.6f},{12.9f,29.2f},{13.5f,30.05f},{14.15f,30.1f},{14.9f,29.2f},{15.7f,27.0f},{15.9f,24.0f},{15.4f,21.0f},{14.6f,18.0f}},5,true);fillPoly(b,h,.16f,soil);vector<V> rm;for(auto&q:b)rm.push_back({q[0],sLE(q[1])+.035f,q[1]});M kb(0xa4a5a4,.75f,0,0,0,2,1,.2f,.6f,.0f);for(size_t i=0;i+1<rm.size();i++)if(len(rm[i+1]-rm[i])>1e-3f)beam(rm[i]-Y*.05f,rm[i+1]-Y*.05f,.20f,.16f,kb,.012f,Y);
 {Seed sd(236);vector<int> dl;for(int i=0;i<2;i++)dl.push_back(leafPart([&]{for(int k=0;k<14;k++)leaf(V{rnd(-.25f,.25f),rnd(.004f,.014f),rnd(-.25f,.25f)},norm(V{rnd(-1,1),rnd(-.1f,.15f),rnd(-1,1)}),Y,rnd(.04f,.07f),rnd(.02f,.035f),lf(rnd()<.5f?0x8a6a34:0x9a8a44,.1f,.5f,.5f));}));for(int i=0;i<170;i++){V p{rnd(11,16),0,rnd(18,30)};if(!inside(b,p.x,p.z))continue;p.y=h(p.x,p.z)+.01f;put(dl[i&1],p,Y,rnd(.8f,1.2f),rnd(0,TAU),rng());}}
 shrub({{12.95f,0,25.7f},{13.2f,0,27.1f},{13.65f,0,28.1f},{14.2f,0,28.7f}},1.0f,.42f,{0x57303a,0x6b3a44,0x43262c},.046f,.85f,.4f,232,h);
 M pl=mt(0xa7abad,.5f,11,.2f),bk=mt(0x9a9d9e,.6f);{V p{14.5f,sLE(27.5f),27.5f};rod(p,p+Y*2.38f,.028f,pl,10);V c=p+Y*2.10f+Z*.034f;rod(c-Z*.004f,c+Z*.004f,.15f,bk,36);Canvas s(200,200,0);s.ellipse(100,100,98,98,0xc93438);s.ellipse(100,100,72,72,0xf0f0ec);s.line(48,48,152,152,22,0xc93438);Into g(GLASS);quadUV(c+V{-.15f,-.15f,.006f},c+V{.15f,-.15f,.006f},c+V{.15f,.15f,.006f},c+V{-.15f,.15f,.006f},s.material(.5f,0,0,0,15));}
 {V p{14.5f,sLE(27.5f),27.5f};bounds(p+V{-.11f,1.28f,.030f},p+V{.11f,1.62f,.036f},bk);bounds(p+V{-.105f,1.285f,.036f},p+V{.105f,1.615f,.038f},mt(0xcf5a34,.6f));bounds(p+V{-.12f,.98f,.030f},p+V{.12f,1.18f,.038f},mt(0xd96a34,.6f));}
 {V p{14.5f,sLE(28.5f),29.35f};rod(p,p+Y*1.42f,.018f,pl,8);Canvas s(340,200,0xdc6432);s.fx.bold=.04f;s.text(26,120,64,"咖啡",0xfaf4ec,4);s.line(200,100,300,100,14,0xfaf4ec);s.line(300,100,262,66,14,0xfaf4ec);s.line(300,100,262,134,14,0xfaf4ec);bounds(p+V{-.18f,1.12f,.019f},p+V{.18f,1.33f,.023f},bk);quadUV(p+V{-.18f,1.12f,.025f},p+V{.18f,1.12f,.025f},p+V{.18f,1.33f,.025f},p+V{-.18f,1.33f,.025f},s.material(.55f));}
}
