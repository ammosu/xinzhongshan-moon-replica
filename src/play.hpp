#pragma once
// 滑板版才有的東西：可攜道具（影片裡沒有，按 T 收起）、街道小物的反應、被帶起的葉子
#include "react.hpp"
enum{PR_BAR,PR_KICK,PR_BOX};
struct PlaceP{int kind;float x,z,yaw;};
// 只放寬敞的廣場，離主要路線 1 公尺以上（walk --tricks prop 會檢查）
vector<PlaceP> PLACES={{PR_BAR,12.4f,201.2f,90},{PR_KICK,16.6f,201.1f,90},{PR_BOX,20.9f,201.1f,90},{PR_BOX,21.8f,161.8f,0},{PR_KICK,-3.6f,-79.8f,90},{PR_BAR,-1.1f,-79.4f,0},{PR_BOX,-13.2f,-80.6f,8},{PR_BAR,-31.4f,-168.0f,0},{PR_KICK,-37.8f,-228.2f,0},{PR_BAR,-36.6f,-245.7f,90}};
const int NPLACE=10,NLEAF=18;
const float BAR_L=2.4f,BAR_H=.30f,KICK_L=1.40f,KICK_W=1.15f,KICK_H=.36f,BOX_L=2.0f,BOX_W=.72f,BOX_H=.28f;
float kickY(float t){return KICK_H*(.45f*t+.55f*t*t);}   // t 0..1：弧面，出口約 21 度
// 道具網格：原點在地面中心，-z 是前方
int propPart(int kind){int p=newPart();Into i(p);World l(F{});
 M steel(0x8d9296,.34f,1),dark(0x25282b,.5f,1),ply(0xb58750,.58f),side(0x94703f,.72f),edge(0xaab0b4,.30f,1),screw(0x6d7276,.4f,1),grip(0x2a2b2e,.93f);
 if(kind==PR_BAR){box({0,BAR_H-.025f,0},{.05f,.05f,BAR_L},steel,.006f);for(float z:{-.92f,.92f}){box({0,(BAR_H-.05f)*.5f,z},{.045f,BAR_H-.05f,.045f},dark,.004f);box({0,.012f,z},{.52f,.024f,.06f},dark,.005f);for(float x:{-.2f,.2f})rod({x,.024f,z},{x,.030f,z},.010f,screw,8);for(float s:{-1.f,1.f})beam({s*.17f,.03f,z},{s*.02f,.19f,z},.022f,.022f,dark);}}
 if(kind==PR_BOX){float W=BOX_W*.5f,L=BOX_L*.5f;bounds({-W+.012f,.0f,-L+.012f},{W-.012f,BOX_H-.02f,L-.012f},side);bounds({-W+.03f,BOX_H-.02f,-L+.03f},{W-.03f,BOX_H-.002f,L-.03f},ply);for(float s:{-1.f,1.f}){box({s*(W-.02f),BOX_H-.02f,0},{.04f,.04f,BOX_L},edge,.004f);box({0,BOX_H-.02f,s*(L-.02f)},{BOX_W-.08f,.04f,.04f},edge,.004f);for(int k=0;k<5;k++)rod({s*(W-.02f),BOX_H-.001f,-L+.2f+k*(BOX_L-.4f)/4},{s*(W-.02f),BOX_H+.0012f,-L+.2f+k*(BOX_L-.4f)/4},.007f,screw,8);for(int k=0;k<2;k++){float z=(k*2-1)*.62f;rod({s*(W-.014f),.07f,z},{s*(W-.0095f),.07f,z},.008f,screw,8);rod({s*(W-.014f),BOX_H-.08f,z},{s*(W-.0095f),BOX_H-.08f,z},.008f,screw,8);}box({s*(W-.0115f),.15f,0},{.004f,.035f,.12f},dark,.001f);}for(int k=0;k<4;k++)for(float x:{-.22f,0.f,.22f})rod({x,BOX_H-.003f,-.8f+k*.533f},{x,BOX_H-.0012f,-.8f+k*.533f},.006f,screw,8);}
 if(kind==PR_KICK){const int N=14;float W=KICK_W*.5f;auto zt=[&](float t){return KICK_L*(.5f-t);};for(int k=0;k<N;k++){float a=k/float(N),b=(k+1)/float(N);V p{-W,kickY(a)+.002f,zt(a)},q{-W,kickY(b)+.002f,zt(b)},d=norm(q-p),n=norm(cross(X,d));if(n.y<0)n=-n;V r=X*KICK_W;quad(vertex(p,n,0,a*KICK_L),vertex(p+r,n,KICK_W,a*KICK_L),vertex(q+r,n,KICK_W,b*KICK_L),vertex(q,n,0,b*KICK_L),k==0?steel:ply);
   for(float s:{-1.f,1.f}){V o=X*(s*(W-.004f));V A{0,0,zt(a)},B{0,0,zt(b)},C{0,kickY(b),zt(b)},D{0,kickY(a),zt(a)};V nn=X*s;quad(vertex(A+o,nn,A.z,A.y),vertex(B+o,nn,B.z,B.y),vertex(C+o,nn,C.z,C.y),vertex(D+o,nn,D.z,D.y),side);}}
  bounds({-W,0,zt(1)-.004f},{W,KICK_H-.018f,zt(1)+.014f},side);box({0,KICK_H-.006f,zt(1)+.006f},{KICK_W,.018f,.024f},edge,.004f);bounds({-W,.0005f,zt(0)-.26f},{W,.0065f,zt(0)+.02f},steel);for(int k=1;k<4;k++)for(float x:{-.45f,0.f,.45f}){float t=k/4.f;rod({x,kickY(t)-.002f,zt(t)},{x,kickY(t)+.0035f,zt(t)},.007f,screw,8);}}
 return p;}
int leafPart(int col,u32 seed){int p=newPart();Into i(p);World l(F{});flatLeaf({0,0,0},Z,Y,.052f,.030f,mt(col,.55f),seed);return p;}
struct Play{
 struct Cell{size_t k;float H;unsigned char b,t,td;};
 struct Item{int kind;F f;V fw,rt;vector<Cell> in,out;vector<int> lines;};   // in：放上去之後的格子、out：原本的
 vector<Item> it;bool shown=false;int base=0,nReact=0;   // base：第一件道具在會動實例裡的編號
 struct Rs{F f;int kind;float r,h;V a{},va{};float sq=0,vsq=0;bool act=false;};vector<Rs> rs;
 struct Lf{V p{},v{},ax{Y};float a=0,w=0,t=9,life=0;bool on=false;};Lf lf[NLEAF];float leafD=0;u32 rng_=77;float rnd1(){rng_^=rng_<<13;rng_^=rng_>>17;rng_^=rng_<<5;return (rng_&0xffffff)/16777216.f;}
 vector<P2> litter;float brush=0,knock=0,crunch=0;   // 給聲音用：擦過圓球燈、撞到東西、葉子
 // 建實例。先把街道小物移到 insts 最後，再加道具與葉子；要在滑板與角色之後呼叫
 void scenePick(vector<Inst>&mv){for(auto&r:reacts){auto&q=insts[r.inst];rs.push_back({q.f,r.kind,r.r,r.h});mv.push_back(q);}vector<char> dead(insts.size(),0);for(auto&r:reacts)dead[r.inst]=1;size_t j=0;for(size_t i=0;i<insts.size();i++)if(!dead[i])insts[j++]=insts[i];insts.resize(j,Inst{F{},0,0});nReact=rs.size();}
 void addInsts(const vector<Inst>&mv){for(auto&q:mv)insts.push_back(q);int pp[3];for(int k=0;k<3;k++)pp[k]=propPart(k);for(auto&p:PLACES)insts.push_back({F{{0,-50,0}},pp[p.kind],0});const int col[]={0xb98a3a,0x8a5a30,0xc4622a,0x6f8a3c,0x4f7a38,0xb99a4a};int lp[6];for(int k=0;k<6;k++)lp[k]=leafPart(col[k],9200+k);for(int k=0;k<NLEAF;k++)insts.push_back({F{{0,-50,0}},lp[k%6],0});}
 int count()const{return nReact+NPLACE+NLEAF;}
 // 道具的碰撞：預先算好每件佔的格子，顯示時蓋上去、收起來時還原
 void bake(Walkable&g){for(auto&P:PLACES){Item I;I.kind=P.kind;float a=P.yaw*deg;V f{sinf(a),0,-cosf(a)},r{cosf(a),0,sinf(a)};float hl=P.kind==PR_BAR?BAR_L*.5f:P.kind==PR_KICK?KICK_L*.5f:BOX_L*.5f,hw=P.kind==PR_BAR?.025f:P.kind==PR_KICK?KICK_W*.5f:BOX_W*.5f;
   auto G=[&](float u,float v){return g.height(P.x+f.x*u+r.x*v,P.z+f.z*u+r.z*v);};float w=max(hw,.25f),y1=(G(hl,-w)+G(hl,w))*.5f,y0=(G(-hl,-w)+G(-hl,w))*.5f,x1=(G(-hl,w)+G(hl,w))*.5f,x0=(G(-hl,-w)+G(hl,-w))*.5f;V F1=norm(f*(2*hl)+Y*(y1-y0)),R1=norm(r*(2*w)+Y*(x1-x0));V U=norm(cross(R1,F1));if(U.y<0)U=-U;R1=norm(cross(F1,U));V o{P.x,(y0+y1)*.5f,P.z};I.f=F{o,R1,U,-F1};I.fw=f;I.rt=r;
   float R=hypotf(hl,max(hw,.26f))+.5f;int i0=int((P.x-R-g.X0)/g.C),i1=int((P.x+R-g.X0)/g.C),j0=int((P.z-R-g.Z0)/g.C),j1=int((P.z+R-g.Z0)/g.C);
   for(int j=j0;j<=j1;j++)for(int i=i0;i<=i1;i++){size_t k=size_t(j)*g.nx+i;float x=g.X0+(i+.5f)*g.C-P.x,z=g.Z0+(j+.5f)*g.C-P.z,u=x*f.x+z*f.z,v=x*r.x+z*r.z;Cell c{k,g.H[k],g.block[k],g.T[k],g.TD[k]},n=c;float du=max(0.f,fabsf(u)-hl),dv=max(0.f,fabsf(v)-hw),d=hypotf(du,dv);
     if(P.kind==PR_KICK){if(d>0)continue;n.H=max(c.H,o.y+(y1-y0)*(u/(2*hl))+kickY(sat(u/(2*hl)+.5f)));}
     else{int h=int((P.kind==PR_BAR?BAR_H:BOX_H)*100+.5f);if(d<=.03f&&P.kind==PR_BAR||d<=0)n.t=max<int>(n.t,h);if(d<=.10f)n.td=max<int>(n.td,h);if(d<=.24f)n.b|=1;if(n.t==c.t&&n.td==c.td&&n.b==c.b)continue;}
     I.out.push_back(c);I.in.push_back(n);}
   auto W=[&](float u,float v,float y){return I.f(V{v,y,-u});};
   auto line=[&](float v,V out){Walkable::GLine l;l.kind=GR_PROP;l.h=P.kind==PR_BAR?BAR_H:BOX_H;l.out=out;l.on=false;for(int k=0;k<=int(hl*2/.2f+.5f);k++)l.p.push_back(W(-hl+k*.2f,v,l.h));g.addLine(l);I.lines.push_back(g.lines.size()-1);};
   if(P.kind==PR_BAR)line(0,{});if(P.kind==PR_BOX){line(-hw+.012f,-r);line(hw-.012f,r);}it.push_back(move(I));}}
 void show(Walkable&g,bool on){if(on==shown)return;shown=on;for(auto&I:it){for(auto&c:on?I.in:I.out){g.H[c.k]=c.H;g.block[c.k]=c.b;g.T[c.k]=c.t;g.TD[c.k]=c.td;}for(int l:I.lines)g.lines[l].on=on;}}
 // 位置檢查：原本就空、夠平、離主要路線夠遠
 bool checkPlaces(const Walkable&g,const vector<P2>&way){bool ok=true;const char*nm[]={"矮平桿","跳台","木箱"};for(size_t i=0;i<it.size();i++){auto&I=it[i];auto&P=PLACES[i];float dr=1e9f,mis=0,fr=1e9f;int bad=0;for(auto&c:I.out){bad+=c.b!=0;float x=g.X0+(c.k%g.nx+.5f)*g.C,z=g.Z0+(c.k/g.nx+.5f)*g.C;V q=V{x,0,z}-I.f.o;float yp=I.f.o.y-(I.f.y.x*q.x+I.f.y.z*q.z)/I.f.y.y;mis=max(mis,fabsf(c.H-yp));for(auto&w:way)dr=min(dr,hypotf(w[0]-x,w[1]-z));}float need=I.kind==PR_KICK?4.f:2.4f;for(float s:{-1.f,1.f}){float d=1.2f;for(;d<8;d+=.1f){V w=I.f.o+I.fw*(s*d);bool f=true;for(float e:{-.3f,.3f}){V q=w+I.rt*e;f&=g.free(q.x,q.z);}if(!f)break;}if(I.kind!=PR_KICK||s<0)fr=min(fr,d);}(void)need;bool k=!bad&&mis<.045f&&dr>1.f&&fr>2.6f;ok&=k;fprintf(stderr,"  %s %s (%.1f, %.1f) 起伏 %.1f 公分、離主要路線 %.1f 公尺、助跑 %.1f 公尺%s\n",k?"✓":"✗",nm[I.kind],P.x,P.z,mis*100,dr,fr,bad?"、原本有東西":"");}return ok;}
 void leaf(V p,V v,int from){for(int n=0;n<NLEAF;n++){int k=from<0?n:(n/3)*6+from+n%3;if(k>=NLEAF)continue;auto&l=lf[k];if(l.on&&l.t<l.life)continue;l.on=true;l.t=0;l.life=1.4f+rnd1()*.9f;l.p=p;l.v=v;l.ax=norm(V{rnd1()-.5f,.4f,rnd1()-.5f});l.a=rnd1()*TAU;l.w=(rnd1()-.5f)*26;return;}}
 // 每格更新，sk＝正在滑板上。put(編號, 框, 遮罩, 是否瞬移)
 template<class Put>void step(const Walkable&g,const Ride&R,float dt,bool sk,Put put){V q=R.p,f=R.fwd();float sp=fabsf(R.v);brush=knock=crunch=0;
  for(int i=0;i<nReact;i++){auto&r=rs[i];V d=r.f.o-q;d.y=0;float D=len(d);if(!r.act&&(!sk||D>4.5f))continue;V n=D>1e-3f?d/D:X;
   if(r.kind==0){float reach=.62f,w=sk&&fabsf(R.p.y-r.f.o.y)<1.4f?sat((reach-D+r.r)/.30f):0;if(w>0&&sp>.4f){r.va=r.va+(n*(16+7*sp)+f*(5*sp))*(w*dt);r.act=true;brush=max(brush,w*sat(sp/4));}
    r.va=r.va+(r.a*-92.f-r.va*2.6f)*dt;r.a=r.a+r.va*dt;float L=len(r.a);if(L>.85f){r.a=r.a*(.85f/L);r.va=r.va*.4f;}if(L<.0015f&&len(r.va)<.01f&&D>1.2f){r.act=false;r.a=r.va={};}}
   else{bool hit=false;for(auto&e:R.evs)hit|=(e.t==EV_HIT||e.t==EV_BAIL||(e.t==EV_LAND&&r.kind==2&&R.landV>2)||e.t==EV_GRIND&&r.kind==2);float soft=r.kind==2?3.f:1.f;if(hit&&sk&&D<r.r+.75f){float v=1.6f+min(3.4f,sp*.7f+R.shock*2.6f);r.va=r.va+n*(v*(r.kind==2?.10f:.42f/max(.6f,r.h*.8f)));r.vsq-=r.kind==2?1.1f:0;r.act=true;knock=max(knock,.8f);}
    float k=r.kind==2?46:58;r.va=r.va+(r.a*-k-r.va*(r.kind==2?1.5f:3.2f))*dt;r.a=r.a+r.va*dt;r.vsq+=(-r.sq*70-r.vsq*2.2f)*dt;r.sq+=r.vsq*dt;(void)soft;float L=len(r.a);if(L>.5f){r.a=r.a*(.5f/L);r.va=r.va*.5f;}if(L<.0012f&&len(r.va)<.008f&&fabsf(r.sq)<.001f&&fabsf(r.vsq)<.008f){r.act=false;r.a=r.va={};r.sq=r.vsq=0;}}
   F b=r.f;float L=len(r.a);if(L>1e-5f){V ax=norm(cross(Y,r.a));auto rt=[&](V v){float c=cosf(L),s=sinf(L);return v*c+cross(ax,v)*s+ax*(dot(ax,v)*(1-c));};b.x=rt(b.x);b.y=rt(b.y);b.z=rt(b.z);}if(r.kind==2){b.y=b.y*(1+r.sq);b.x=b.x*(1-r.sq*.4f);b.z=b.z*(1-r.sq*.4f);}put(base+i,b,1,false);}
  // 葉子：滑過有落葉的地方帶起幾片；衝進花叢噴出綠葉
  if(sk){bool gr=R.mode==ROLL&&sp>2.2f;leafD+=gr?sp*dt:0;if(leafD>.35f){leafD=0;V b=q-f*.45f;for(auto&e:litter)if(fabsf(e[0]-b.x)<.45f&&fabsf(e[1]-b.z)<.45f){float s=rnd1()-.5f;leaf({e[0],g.g(e[0],e[1])+.03f,e[1]},f*(sp*(.22f+.18f*rnd1()))+V{f.z,0,-f.x}*(s*1.5f)+Y*(.9f+.8f*rnd1()),-1);crunch=.6f;break;}}
   for(auto&e:R.evs)if(e.t==EV_RUSTLE)for(int k=0;k<5;k++)leaf(q+V{rnd1()-.5f,.35f+rnd1()*.3f,rnd1()-.5f}*.6f,f*(sp*.3f*rnd1())+V{rnd1()-.5f,1.3f+rnd1(),rnd1()-.5f}*1.4f,3);}
  int l0=base+nReact+NPLACE;for(int k=0;k<NLEAF;k++){auto&l=lf[k];if(!l.on)continue;l.t+=dt;float gy_=g.g(l.p.x,l.p.z)+.006f;bool dn=l.p.y<=gy_&&l.v.y<=0;if(dn){l.p.y=gy_;l.v=l.v*max(0.f,1-dt*14);l.w*=max(0.f,1-dt*14);}else{V air{.25f*sinf(l.t*5+k),-.75f,.25f*cosf(l.t*4.3f+k*2)};l.v=l.v+(air-l.v)*(1-expf(-dt*3.4f));l.p=l.p+l.v*dt;}l.a+=l.w*dt;
   if(l.t>l.life&&dn&&len(l.p-q)>4){l.on=false;put(l0+k,F{{0,-50,0}},0,true);continue;}if(l.t>12){l.on=false;put(l0+k,F{{0,-50,0}},0,true);continue;}
   float c=cosf(l.a),s=sinf(l.a);auto rt=[&](V v){return v*c+cross(l.ax,v)*s+l.ax*(dot(l.ax,v)*(1-c));};F b{l.p,rt(X),rt(Y),rt(Z)};if(dn){V fx=norm(V{b.x.x,0,b.x.z}+X*1e-3f);b.x=fx;b.y=Y;b.z=cross(fx,Y);}put(l0+k,b,1,l.t<=dt*1.5f);}
 }
 template<class Put>void place(Put put){for(size_t i=0;i<it.size();i++)put(base+nReact+int(i),shown?it[i].f:F{{0,-50,0}},shown?1:0,true);}
 template<class Put>void rest(Put put){for(int i=0;i<nReact;i++){auto&r=rs[i];r.a=r.va={};r.sq=r.vsq=0;r.act=false;put(base+i,r.f,1,true);}for(int k=0;k<NLEAF;k++){lf[k].on=false;put(base+nReact+NPLACE+k,F{{0,-50,0}},0,true);}}
};
