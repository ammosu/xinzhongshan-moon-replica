#pragma once
// 滑板手：骨架全部由程式擺。先決定骨盆、胸、頭的方向與雙腳雙手的目標，再用兩段式 IK 解手腳；參數經過彈簧，轉換才不會跳
#include "gltf.hpp"
enum Bone{B_HIPS,B_SPINE,B_CHEST,B_NECK,B_HEAD,B_LSH,B_LUA,B_LFA,B_LHA,B_RSH,B_RUA,B_RFA,B_RHA,B_LTH,B_LSN,B_LFT,B_LTO,B_RTH,B_RSN,B_RFT,B_RTO,NBONE};
const char*BONE[NBONE]={"hips","spine","chest","neck","head","l_shoulder","l_upperarm","l_forearm","l_hand","r_shoulder","r_upperarm","r_forearm","r_hand","l_thigh","l_shin","l_foot","l_toe","r_thigh","r_shin","r_foot","r_toe"};
struct RiderModel{bool ok=false;V b[NBONE];int body=-1,head=-1;vector<GPU::SkinV> sv;vector<u32> ntri;V sole{.134f,0,.014f};
 // 讀模型、建兩件網格（身體、頭）、把貼圖收進貼圖集、算頂點平均色與衣服鼓動幅度
 bool load(const string&f){SkinMesh m;try{m=loadGlb(f);}catch(const exception&e){cerr<<"讀不了角色模型："<<e.what()<<"\n";return false;}if(!m.ok){cerr<<"找不到角色模型 "<<f<<"，只顯示滑板\n";return false;}int id[32];for(auto&q:id)q=0;for(int k=0;k<NBONE;k++){bool g=false;for(size_t i=0;i<m.name.size();i++)if(m.name[i]==BONE[k]){id[i]=k;b[k]=m.bind[i];g=true;}if(!g){cerr<<"角色模型缺骨頭 "<<BONE[k]<<"\n";return false;}}
  for(size_t k=0;k<m.prims.size()&&k<2;k++){auto&q=m.prims[k];int part=newPart();(k?head:body)=part;if(q.col.p.empty()){cerr<<"角色貼圖讀不了\n";return false;}int w=q.col.w,h=q.col.h;Canvas c(w,h);bool rg=q.mr.w==w&&q.mr.h==h;for(int i=0;i<w*h;i++)c.pix[i]=u32(rg?q.mr.p[i*3+1]:200)<<24|u32(q.col.p[i*3])<<16|u32(q.col.p[i*3+1])<<8|q.col.p[i*3+2];M mt_=c.material(.7f,0,0,0,24);
   auto tx=[&](float u,float v){int x=clamp(int(u*w),0,w-1),y=clamp(int(v*h),0,h-1);u32 p=c.pix[size_t(y)*w+x];return array<float,4>{float(p>>16&255),float(p>>8&255),float(p&255),float(p>>24)};};
   vector<array<float,5>> ac(q.v.size(),{0,0,0,0,0});double wa=0,ua=0;for(size_t t=0;t+2<q.i.size();t+=3){u32 a[3]={q.i[t],q.i[t+1],q.i[t+2]};auto&A=q.v[a[0]],&B=q.v[a[1]],&C=q.v[a[2]];float ar=len(cross(B.p-A.p,C.p-A.p));wa+=ar;ua+=fabsf((B.u-A.u)*(C.v-A.v)-(B.v-A.v)*(C.u-A.u));const float bc[7][3]={{.33f,.33f,.34f},{.6f,.2f,.2f},{.2f,.6f,.2f},{.2f,.2f,.6f},{.45f,.45f,.1f},{.1f,.45f,.45f},{.45f,.1f,.45f}};for(auto&e:bc){auto s=tx(A.u*e[0]+B.u*e[1]+C.u*e[2],A.v*e[0]+B.v*e[1]+C.v*e[2]);for(int k=0;k<3;k++){for(int z=0;z<4;z++)ac[a[k]][z]+=s[z]*ar*e[k];ac[a[k]][4]+=ar*e[k];}}}
   mats[mt_.id].col=V{float(sqrt(wa/max(1e-12,ua)/(double(w)*h))),0,0};   // 每個貼圖格多大（公尺）
   vector<GPU::SkinV> vv(q.v.size());for(size_t i=0;i<q.v.size();i++){auto&a=q.v[i];auto&s=vv[i];s.p=a.p;s.n=octN(norm(a.n));float ws=a.w[0]+a.w[1]+a.w[2]+a.w[3];int r=255,big=0;int wi[4];for(int e=0;e<4;e++){wi[e]=int(a.w[e]/max(1e-6f,ws)*255+.5f);r-=wi[e];if(wi[e]>wi[big])big=e;}wi[big]+=r;s.j=s.w=0;for(int e=0;e<4;e++){s.j|=u32(id[a.j[e]])<<(8*e);s.w|=u32(clamp(wi[e],0,255))<<(8*e);}
     float n=max(1e-6f,ac[i][4]);int R=ac[i][0]/n,G=ac[i][1]/n,B=ac[i][2]/n,A=ac[i][3]/n;s.c=u32(clamp(R,0,255))|u32(clamp(G,0,255))<<8|u32(clamp(B,0,255))<<16|u32(clamp(A,0,255))<<24;
     float fl=0;if(!k){float ax=fabsf(a.p.x);if(R>175&&G>165&&B>140&&a.p.y>.78f){fl=ax>.20f?sat((ax-.17f)/.12f)*.8f:sat((1.36f-a.p.y)/.5f);}else if(G>R+2&&G>B+4&&G<80&&a.p.y<.86f)fl=a.p.y<.42f?.45f*sat((a.p.y-.07f)/.05f):.12f;}s.f=u32(sat(fl)*255);}
   auto&P=parts[part];for(size_t t=0;t+2<q.i.size();t+=3){array<V,3> p;Attr at;for(int e=0;e<3;e++){auto&a=q.v[q.i[t+e]];p[e]=a.p;at.n[e]=octN(norm(a.n));at.uv[e*2]=a.u;at.uv[e*2+1]=a.v;sv.push_back(vv[q.i[t+e]]);}at.mat=mt_.id;P.pos.push_back(p);P.at.push_back(at);}ntri.push_back(P.pos.size());}
  ok=body>=0&&head>=0;return ok;}};
F basis(V up,V face_){V y=norm(up),z=-norm(face_-y*dot(face_,y));V x=norm(cross(y,z));return {{},x,y,cross(x,y)};}   // 面向 face_、頭頂 up
F mixR(const F&a,const F&b,float t){V y=norm(ler(a.y,b.y,t)),z=ler(a.z,b.z,t);V x=norm(cross(y,z));return {ler(a.o,b.o,t),x,y,cross(x,y)};}
F mulR(const F&a,const F&b){return {{},a.vec(b.x),a.vec(b.y),a.vec(b.z)};}
F fromTo(V d0,V h0,V d1,V h1){d0=norm(d0);d1=norm(d1);h0=norm(h0-d0*dot(h0,d0));h1=norm(h1-d1*dot(h1,d1));V c0=cross(d0,h0),c1=cross(d1,h1);auto C=[&](int k){return d1*(&d0.x)[k]+h1*(&h0.x)[k]+c1*(&c0.x)[k];};return {{},C(0),C(1),C(2)};}
V rotY(V d,float a){float c=cosf(a),s=sinf(a);return {d.x*c+d.z*s,d.y,-d.x*s+d.z*c};}
V rotAx(V v,V k,float a){float c=cosf(a),s=sinf(a);return v*c+cross(k,v)*s+k*(dot(k,v)*(1-c));}
struct Sp{float x=0,v=0;void to(float t,float w,float dt){float a=(t-x)*w*w-2*w*v;v+=a*dt;x+=v*dt;}};   // 臨界阻尼彈簧
struct Sp3{V x{},v{};void to(V t,float w,float dt,float z=1){V a=(t-x)*(w*w)-v*(2*w*z);v=v+a*dt;x=x+v*dt;}};
struct Rider{const RiderModel*m=nullptr;F J[NBONE];V org{};bool init=true;   // J：骨頭的旋轉與關節位置（相對 org）
 enum{S_C,S_BEND,S_PEL,S_CH,S_RF,S_RB,S_FF,S_FB,S_EF,S_EB,S_SIDE,S_SHIFT,S_AIRUP,NS};Sp s[NS];Sp3 pel,hF,hB,foR[2];float fcY=0;Sp hd,hp,lz,lx;F foot[2];V foOff[2]{};F foRot[2];float foT[2]{9,9},foTau[2]{.045f,.045f};int foSt[2]{-1,-1};V plant{},rest{},cpt[2];Sp fz,bz,bl,fr_,bf,tu_;float plantS=.235f,pushH=0;float pushU=9,pushV=0,time=0;float lastPush=0;F headQ;V eye{};float standW=0;
 // 除錯與測試用
 float footGap[2]{};bool planted_=false;bool planted=false;
 // 走路的腳步：踩下的點固定在世界座標，另一腳擺到下一個落點；落點在樓梯上會挑踏面中間
 struct Gait{V p{},a{},b{};float t=0,T=.3f,yaw=0,y0=0,y1=0,h0=0,heel=0,top=0;bool sw=false;}gt[2];int gNext=0;bool gOn=false;float wkA=0;
 void reset(){init=true;}
 static float treadY(const Walkable&g,V q,V d){float h=-1e9f;for(float e:{-.04f,0.f,.05f})h=max(h,g.g(q.x+d.x*e,q.z+d.z*e));return h;}
 static V foothold(const Walkable&g,V q,V d){float best=1e9f;V o=q;for(float s=-.18f;s<=.181f;s+=.02f){V w=q+d*s;float h=g.g(w.x,w.z),c=fabsf(s)*.25f;for(float e:{-.11f,-.06f,.06f,.11f,.15f,.17f}){float k=g.g(w.x+d.x*e,w.z+d.z*e)-h;c+=k>0?max(0.f,k-.01f)*5:max(0.f,-k-.01f)*(fabsf(e)>.1f?.7f:3.f);}if(c<best){best=c;o=w;}}o.y=treadY(g,o,d);return o;}
 void update(const Ride&R,const Walkable&g,float dt){if(!m||!m->ok)return;int n=max(1,int(ceilf(dt*120)));for(int i=0;i<n;i++)sub(R,g,dt/n,i==n-1);}
 void sub(const Ride&R,const Walkable&g,float dt,bool last){time+=dt;const V*b=m->b;Ride::Pose q=R.view();Ride::Pose qs=q;qs.flip=qs.shuv=0;qs.bmix=0;F S=R.board(g,qs),D=R.board(g,q);D.o=D.o;
  const float gf=R.goofy?-1:1;V fr=-S.z,fd=S.x*gf;V td{sinf(q.head*deg),0,-cosf(q.head*deg)},rt{-td.z,0,td.x};float v=R.v;int md=R.mode;
  org=q.p;
  // 行進方向相對身體正面的角度（繞 Y，正＝往左轉）
  V fh=norm(V{fd.x,0,fd.z});if(md==WALL)fh=norm(V{fd.x,0,fd.z}+td*.01f);float th=atan2f(cross(fh,td).y,dot(fh,td));auto fold=[](float a){float m=fabsf(a);return m<1.75f?a:copysignf(1.75f*(PI-m)/(PI-1.75f),a);};th=fold(th);   // 背向時轉不過去，愈接近 180 度愈收回正面，正負交界才不會瞬間翻面
  // ── 各狀態的姿勢參數 ──
  float t[NS]{};float fast=sat((v-3.2f)/3.5f),mv=sat(fabsf(v)/.8f);auto set=[&](float c,float bend,float pe,float ch,float rf,float rb,float ff,float fb,float ef,float eb){t[S_C]=c;t[S_BEND]=bend;t[S_PEL]=pe;t[S_CH]=ch;t[S_RF]=rf;t[S_RB]=rb;t[S_FF]=ff;t[S_FB]=fb;t[S_EF]=ef;t[S_EB]=eb;};
  set(.16f+.30f*fast+.05f*mv,9+20*fast,.20f,.42f,ler(14.f,34.f,mv),ler(14.f,38.f,mv)+8*fast,8,-6-34*fast,.35f,.35f);
  // 著地的腳永遠是行進方向的後腳：轉了 180 度反著滑時換另一隻，不然前腳會跨過板子去踩
  const bool sw=md==ROLL&&dot(fr,td)<0;const int gfoot=(R.goofy?0:1)^int(sw);
  if(R.pushT>lastPush+.2f){if(foSt[gfoot]==1)foSt[gfoot]=6;pushU=0;pushV=v;}lastPush=R.pushT;pushU+=dt;if(R.hitT<pushU||R.turning||R.blkT>0||md!=ROLL||R.man||R.chg>0)pushU=9;   // 起跳、手動平衡會打斷蹬地，落地後不接著做完（踩點早就過去了）
    // 蹬到一半撞上：腳收回板上
  bool pushA=pushU<.84f&&md==ROLL&&!R.man&&!R.chg;
  bool brake=R.hold&&R.scrape&&md==ROLL&&v>.4f,idle=md==ROLL&&!R.turning&&R.hitT>.25f&&fabsf(v)<.03f&&fabsf(R.yawRate)<.04f&&R.pushT<=0&&R.landA>.5f&&R.chg<=0;   // 原地轉向時腳收回板上，停穩才踩地
  // 蹬地的全身節奏（比例參考真人蹬地的動作捕捉）：骨盆與胸口轉向前方、上身前傾，重心隨蹬地慢慢下沉；腳往後蹬時同側的手往前擺，另一手小幅反擺
  const bool pushP=pushU<1.02f&&md==ROLL&&!R.man&&!R.chg;float pk=0;
  if(pushP){float tp=min(.42f,.74f/max(1.f,v)),a0=.10f,a1=.17f+tp;pk=smooth(a0,a1,pushU)*(1-smooth(a1+.10f,.92f,pushU));float A=2*smooth(0.f,a1-.10f,pushU)*(1-smooth(a1-.04f,.80f,pushU))-1;   // 手有彈簧延遲，節奏提前
  
   set(.27f+.22f*pk,32+12*pk,.86f,.95f,24,18+6*pk,-4-18*A,14+44*A,.40f,.45f+.30f*pk);if(sw){swap(t[S_RF],t[S_RB]);swap(t[S_FF],t[S_FB]);swap(t[S_EF],t[S_EB]);}}
  if(brake)set(.24f,4,.45f,.6f,42,48,16,-14,.4f,.4f);
  if(idle){set(.05f,4,.45f,.55f,10,10,4,2,.25f,.25f);}
  if(R.chg>0&&md!=AIR){float k=smooth(0.f,.8f,R.chg);set(ler(.34f,.95f,k),ler(18.f,44.f,k),.18f,.36f,ler(34.f,30.f,k),ler(40.f,46.f,k),-6-14*k,-22-26*k,.45f,.35f);}
  const bool ft=md==FOOT;const float ex=ft&&R.fph==2?R.fT/.56f:0;   // ex：上板進度
  if(ft){V r_=rt;auto sw_=[&](int i){V f=gt[i].sw?ler(gt[i].a,gt[i].b,smooth(0.f,1.f,gt[i].t/gt[i].T)):gt[i].p;return clamp(dot(f-org,td)/.34f,-1.f,1.f);};(void)r_;float up=clamp((g.g(org.x+td.x*.4f,org.z+td.z*.4f)-g.g(org.x-td.x*.3f,org.z-td.z*.3f))/.35f,-1.f,1.f);int fi_=R.goofy?1:0;float A=gOn?sw_(1-fi_):0,B=gOn?sw_(fi_):0,on=1-smooth(.45f,1.f,ex);set(.2f,(up>0?5+8*up:5+3*up),ler(.2f,1.f,on),ler(.42f,1.f,on),13,13,30*A,30*B,.30f+.25f*fabsf(up),.30f+.25f*fabsf(up));}
  float ob=clamp(R.bal,-1.2f,1.2f);
  if(R.man)set(.36f,R.man>0?2:22,.2f,.4f,66-ob*26,66+ob*26,10+ob*10,-6+ob*10,.25f,.25f),t[S_SHIFT]=R.man*(.10f+.04f*ob);
  if(md==AIR){float left=R.airLeft(g),a=R.popA<5?R.popA:9;float ext=a<.09f?1-a/.09f:0,pre=1-sat((left-.05f)/.16f);float tk=ler(.80f,.42f,pre);tk=ler(tk,.12f,ext);set(tk,ler(26.f,20.f,pre),.18f,.36f,ler(58.f,70.f,ext),62,ler(-4.f,34.f,ext),-8,.40f,.40f);float sp=clamp(R.omega/460,-1.f,1.f);t[S_CH]+=.0f;t[S_FF]+=-sp*30;t[S_FB]+=sp*30;if(R.flipK>=0){t[S_C]=.66f;t[S_RF]=72;t[S_RB]=74;}if(R.grabP>0){t[S_C]=ler(t[S_C],1.f,R.grabP);t[S_BEND]=ler(t[S_BEND],52.f,R.grabP);bool bh=R.grabK!=T_NOSEG;t[bh?S_RF:S_RB]=ler(60.f,108.f,R.grabP);t[bh?S_FF:S_FB]=ler(0.f,-34.f,R.grabP);}}
  if(md==GRIND){bool sl=R.gk==T_BOARD||R.gk==T_NOSE||R.gk==T_TAIL;set(sl?.52f:.44f,14,sl?.05f:.2f,sl?.25f:.38f,78-ob*34,78+ob*34,6,-4,.18f,.18f);t[S_SIDE]=ob*7;if(R.gk==T_FIVEO)t[S_SHIFT]=.09f;if(R.gk==T_NOSEG2)t[S_SHIFT]=-.09f;}
  if(md==WALL){set(.72f,30,.12f,.3f,118,46,14,-22,.22f,.4f);}
  float lk=R.landA<.5f&&md==ROLL?expf(-R.landA*7)*sat(R.landV/4.2f):0;t[S_C]=max(t[S_C],.30f+.62f*lk);t[S_BEND]+=22*lk;t[S_RF]+=20*lk;t[S_RB]+=20*lk;
  const float aw=pushP?17.f:9.f;const float W[NS]={md==AIR&&R.popA<.12f?34.f:15.f,pushP?14.f:11.f,10,pushP?10.f:8.5f,aw,aw,aw,aw,aw,aw,12,12,12};
  if(init)for(int i=0;i<NS;i++)s[i]={t[i],0};else for(int i=0;i<NS;i++)s[i].to(t[i],W[i],dt);
  float c=clamp(s[S_C].x,-.02f,1.02f),bend=s[S_BEND].x*deg,br=sinf(time*1.9f);
  // 過彎：身體往彎心倒；速度變化時前後擺
  float lat=md==ROLL?clamp(v*R.yawRate/9.81f,-.5f,.5f):0;if(init){lx={lat,0};}else lx.to(lat,9,dt);
  V U=norm(Y+rt*(lx.x*.85f)+S.y*(md==GRIND?.10f:.18f));if(md==WALL){float k=sat(R.wT/.12f);U=norm(ler(U,norm(Y*.62f+R.wn*.80f),k));}
  U=norm(U+rt*(tanf(s[S_SIDE].x*deg)));
  V fp=rotY(fh,th*s[S_PEL].x),fc=rotY(fh,th*s[S_CH].x);
  // ── 骨盆 ──
  const float DK=.0985f;float H=ler(.845f,.43f,sat(c));V pt=S.o+S.y*DK-fr*(.035f+s[S_SHIFT].x)+U*H-norm(fd-U*dot(fd,U))*(.035f+.17f*sat(c))*(1-.55f*s[S_PEL].x);
  if(pushP)pt=pt+td*.04f+norm(V{fd.x,0,fd.z})*.09f;
  F Qp=basis(norm(U*cosf(bend*.38f)+fp*sinf(bend*.38f)),fp),Qc=basis(norm(U*cosf(bend+br*.008f)+fc*sinf(bend+br*.008f)),fc);
  // ── 腳的目標 ──
  auto deckTop=[&](float z){float k=max(0.f,fabsf(z)-.225f)/.177f;return DK+.052f*powf(k,1.55f);};
  int fi=R.goofy?1:0,bi=1-fi;   // 前腳、後腳：0 左 1 右
  auto onDeck=[&](const F&B,float z,float turn,float x)->F{V up=B.y,f2=-B.z,face=B.x*gf;float sl=(deckTop(z+.02f)-deckTop(z-.02f))/.04f*(z>0?1:1);V u=norm(up-B.z*sl);V toe=norm(face*cosf(turn)+f2*sinf(turn));F q=basis(u,toe);q.o=B.o+B.x*(x*gf)+up*(deckTop(z)+.001f)+B.z*z;return q;};
  // 起跳的腳：蓄力時後腳移到板尾、只用前腳掌壓（腳跟抬起），前腳往中間收；彈起後前腳側著鞋緣往板頭刷，再回到原位
  auto tipF=[&](F f,float a,float sg,float piv)->F{V u=f.y,w=-f.z;V ax=sg?f.x:w;(void)ax;F q=f;float c_=cosf(a),s_=sinf(a);if(!sg){q.y=u*c_+w*s_;q.z=-(w*c_-u*s_);q.o=f.o+u*(piv*s_)+w*(piv*(1-c_));}else{V e=f.x*sg;q.y=u*c_+e*s_;V e2=e*c_-u*s_;q.x=e2*sg;q.o=f.o+u*(piv*s_)+e*(piv*(1-c_));}return q;};
  {float k=md==ROLL&&!R.man?smooth(0.f,.7f,R.chg):0,a=md==AIR&&R.popA<5?R.popA:9,up=a<.5f?1:0,sl=up*smooth(0.f,.13f,a)*(1-smooth(.22f,.42f,a));float tz=-.185f+.065f*k-.055f*sl,tb=.262f+.050f*max(k,up*(1-smooth(.10f,.30f,a))),tl=.26f*k+.42f*up*(1-smooth(.06f,.22f,a)),tr=up*.42f*(1-smooth(.10f,.26f,a));if(R.grabP>0)tl=tr=0;float tf_=0;if(!init&&(md==ROLL||md==GRIND))for(int i=0;i<2;i++){V sh_=J[i?B_RSN:B_LSN].o-J[i?B_RFT:B_LFT].o,w=-foot[i].z;w=norm(w-S.y*dot(w,S.y));float need=clamp(atan2f(dot(sh_,w),max(.02f,dot(sh_,S.y)))-42*deg,0.f,.6f);if(i==bi)tl=max(tl,need);else tf_=need;}
   // 壓彎：往腳尖側倒時腳跟微抬，往腳跟側倒時腳尖微翹
   float ts=md==ROLL&&!R.man&&k<=0?dot(rt,fd)*lx.x:0;if(ts>.05f){float a_=min(.20f,(ts-.05f)*1.1f);tl=max(tl,a_*.8f);tf_=max(tf_,a_);}float tt=ts<-.05f?min(.13f,(-ts-.05f)*.8f):0;if(init)tu_={tt,0};else tu_.to(tt,16,dt);   // 腳踝最多彎 42 度（選手量測的活動範圍），再多就抬腳跟
   if(init)bf={tf_,0};else bf.to(tf_,34,dt);if(init){fz={tz,0};bz={tb,0};bl={tl,0};fr_={tr,0};}else{fz.to(tz,34,dt);bz.to(tb,34,dt);bl.to(tl,34,dt);fr_.to(tr,40,dt);}}
  const float hl_=max(0.f,bl.x),rl_=max(0.f,fr_.x),hf_=rl_>.01f?0.f:max(0.f,bf.x);
  F tf[2];float ftn=ler(18.f,68.f,sat(s[S_PEL].x*2.2f-.7f))*deg;float sk=sw&&pushA?1.f:0.f;tf[fi]=onDeck(S,fz.x,sw?18*deg:ftn,.006f);tf[bi]=onDeck(S,bz.x-.05f*sk,sw&&pushA?-ftn:2*deg,.004f);cpt[0]=cpt[1]={};if(hl_>.01f){tf[bi]=tipF(tf[bi],hl_,0,.075f);cpt[bi]={0,0,-.075f};}if(hf_>.01f){tf[fi]=tipF(tf[fi],hf_,0,.075f);cpt[fi]={0,0,-.075f};}if(tu_.x>.006f&&hl_<.01f&&hf_<.01f&&rl_<.01f)for(int i=0;i<2;i++){tf[i]=tipF(tf[i],-tu_.x*(i==fi?1.f:.7f),0,-.07f);cpt[i]={0,0,.07f};}if(rl_>.01f){float sg=dot(tf[fi].x,fr)>0?1.f:-1.f;tf[fi]=tipF(tf[fi],rl_,sg,.042f);cpt[fi]={sg*.042f,0,0};}int st[2]={0,0};planted_=planted;planted=false;
  if(md==AIR&&R.flipK>=0){float P=sat(R.flipP),w=sinf(PI*min(1.f,P*1.02f));w=powf(max(0.f,w),.6f);bool hl=R.flipK==T_HEEL||R.flipK==T_LASER||R.flipK==T_FSHUV,sh=R.flipK==T_SHUV||R.flipK==T_FSHUV;V up=S.y*((sh?.13f:.185f)*w);tf[fi].o=tf[fi].o+up+fd*((hl?.10f:-.09f)*w)+fr*(.05f*w);tf[bi].o=tf[bi].o+up*1.05f-fr*(.03f*w);tf[fi]=[&]{F f=tf[fi];F r=basis(norm(f.y+f.z*(hl?.35f:-.45f)*w),-f.z);r.o=f.o;return r;}();}
  bool sideWall=false;if(brake||idle||(pushA&&pushU<.17f)){V s=norm(V{fd.x,0,fd.z});for(float a:{.22f,.32f})for(float b:{-.20f,-.02f,.14f}){V p=org+s*a+td*b;int k=g.at(p.x,p.z);sideWall|=k<0||g.T[k]>25;}}   // 旁邊就是牆：腳留在板上
  // 推板：後腳踩地的時候位置固定在世界座標，不滑步
  if(pushA){const int bi=gfoot;if(planted_&&pushU<.59f&&dot(plant-org,norm(V{fd.x,0,fd.z}))<.14f)pushU=.59f;   // 邊蹬邊轉彎，板子快壓到腳：提早收腳
   float vp=max(1.f,v),tp=min(.42f,.74f/vp),t0=.17f;V side=norm(V{fd.x,0,fd.z});F f;float u=pushU;V fwd=td;auto gr=[&](V p){p.y=max(g.height(p.x,p.z),q.p.y-.35f);return p;};if(u<t0){if(pushU<=dt*1.5f)plantS=.235f;if(sideWall)plantS=.165f;plant=org+side*plantS+fwd*(v*(t0-u)+v*tp*.5f-.10f);}
   if(u<t0+tp){V p=gr(plant);float k=sat((u-t0)/tp),lift=u<t0?.10f*(1-u/t0):0,heel=(smooth(.50f,1.f,k)*40-12*(1-smooth(0.f,.20f,k)))*deg;if(!init){V sh_=J[bi?B_RSN:B_LSN].o-J[bi?B_RFT:B_LFT].o;float ln=atan2f(dot(sh_,fwd),max(.02f,sh_.y));heel=max(heel,min(ln-30*deg,56*deg));}pushH=heel;V up=norm(Y*cosf(heel)+fwd*sinf(heel));f=basis(up,norm(fwd*cosf(heel)-Y*sinf(heel)+side*.12f));f.o=p+Y*(lift+(heel>0?.115f*sinf(heel):-.105f*sinf(heel))+.002f);st[bi]=1;planted=u>=t0;}
   else{float k=sat((u-t0-tp)/(.84f-t0-tp));float T=u-t0-tp;V a=gr(plant)+Y*.08f+fwd*(max(0.f,v)*(T-.045f*(1-expf(-T/.045f))));V b1=tf[bi].o;float e=smooth(0.f,1.f,k);V p=ler(a,b1+side*(.18f*(1-e)),e)+Y*(.13f*sinf(PI*k));float ph=max(ler(pushH,68*deg,smooth(0.f,.30f,k))*(1-smooth(.40f,.97f,k)),(bi==fi?hf_:hl_)*smooth(.4f,.9f,k));V w_=norm(td*(1-e)+(-tf[bi].z)*e);F r=basis(Y*cosf(ph)+w_*sinf(ph),w_*cosf(ph)-Y*sinf(ph));f=r;f.o=p;st[bi]=2;}tf[bi]=f;}
  else if((brake||idle)&&!sideWall){const int bi=gfoot;V side=norm(V{fd.x,0,fd.z});V p=org+side*(idle?.225f:.215f)-td*(idle?.02f:.20f);if(idle){if(foSt[bi]!=4||init||len(rest-p)>.12f)rest=p;p=rest;}p.y=g.height(p.x,p.z)+.001f+(brake?.0015f*sinf(time*70):0);F f=basis(Y,norm(td*(idle?.8f:.75f)+side*.6f));f.o=p;tf[bi]=f;st[bi]=brake?3:4;}
  // 下板走路
  if(!ft||init)gOn=false;if(ft){V r_=rt;float cy=q.carry,sgn=v<-.02f?-1.f:1.f,sp_=fabsf(v);V cen=org+r_*(R.fs*.21f*(1-smooth(0.f,1.f,cy)));if(!gOn){gOn=true;for(int i=0;i<2;i++){gt[i]=Gait{};gt[i].p=init?tf[i].o:foot[i].o;V z=-(init?tf[i]:foot[i]).z;gt[i].yaw=atan2f(z.x,-z.z);}gNext=gfoot;}
   auto home=[&](int i){return cen+r_*(i?.092f:-.092f);};float hy=atan2f(td.x,-td.z);
   if(!gt[0].sw&&!gt[1].sw&&ex<=0){auto far=[&](int i){V h=home(i)-gt[i].p;return hypotf(h.x,h.z)>.10f||fabsf(atan2f(sinf(hy-gt[i].yaw),cosf(hy-gt[i].yaw)))>.35f;};int i=gNext;bool go=sp_>.10f||far(i);if(!go&&far(1-i)){i=1-i;go=true;}
    if(go){auto&G=gt[i];G.sw=true;G.t=0;G.T=R.fph==0?.25f:R.onSt?clamp(.33f/max(.3f,sp_),.28f,.42f):clamp(.62f/max(.3f,sp_),.34f,.46f);G.a=G.p;V n=home(i)+td*(v*G.T*1.5f);n.y=0;G.b=sp_>.10f||R.onSt?foothold(g,n,td*sgn):n;if(!(sp_>.10f||R.onSt))G.b.y=treadY(g,n,td);G.y0=G.yaw;G.y1=hy+(i?.10f:-.10f);G.y1=G.y0+atan2f(sinf(G.y1-G.y0),cosf(G.y1-G.y0));G.h0=G.heel;G.top=max(G.a.y,G.b.y);for(float s=0;s<=1;s+=.1f){V w=ler(G.a,G.b,s);G.top=max(G.top,g.g(w.x,w.z));}}}
   for(int i=0;i<2;i++){auto&G=gt[i];F f;auto yw=[&](float y){V d{sinf(y),0,-cosf(y)};return basis(Y,d);};
    if(G.sw){G.t+=dt;float k=sat(G.t/G.T),dy=G.b.y-G.a.y,e=smooth(0.f,1.f,k);e=ler(e,dy>.05f?smooth(.06f,1.f,k):dy<-.05f?smooth(0.f,.80f,k):e,1);V q_=ler(G.a,G.b,e);float yb=dy>.05f?G.a.y+dy*smooth(0.f,.55f,k):dy<-.05f?G.a.y+dy*smooth(.45f,1.f,k):G.a.y+dy*e;q_.y=yb+((fabsf(dy)>.05f?.085f:.05f)+max(0.f,G.top-max(G.a.y,G.b.y)))*sinf(PI*k);f=yw(ler(G.y0,G.y1,e));f.o=q_;float ld=dy<-.05f?20*deg:dy>.05f?-4*deg:-13*deg,pa=(G.h0+.25f*sat(sp_))*(1-smooth(.08f,.55f,k))+ld*smooth(.45f,.80f,k)*(1-smooth(.84f,1.f,k));if(!init){V sh_=J[i?B_RSN:B_LSN].o-J[i?B_RFT:B_LFT].o,w=-f.z;pa=max(pa,min(atan2f(dot(sh_,w),max(.02f,sh_.y))-38*deg,70*deg)*(1-smooth(.75f,1.f,k)));}G.heel=pa;f=tipF(f,pa,0,pa>0?.075f:-.06f);
     if(k>=1){G.sw=false;G.p=G.b;G.yaw=G.y1;G.heel=0;gNext=1-i;}}
    else{f=yw(G.yaw);f.o=G.p;float nd=0;if(!init){V sh_=J[i?B_RSN:B_LSN].o-J[i?B_RFT:B_LFT].o,w{sinf(G.yaw),0,-cosf(G.yaw)};nd=clamp(atan2f(dot(sh_,w),max(.02f,sh_.y))-26*deg,0.f,.85f);}G.heel+=(nd-G.heel)*(1-expf(-dt*22));if(G.heel>.01f)f=tipF(f,G.heel,0,.075f);}
    float on=i==fi?smooth(.30f,.68f,ex):smooth(.60f,.98f,ex);if(on>0){V d=tf[i].o;F m_=mixR(f,tf[i],on);m_.o=ler(f.o,d,on)+Y*(.09f*sinf(PI*on));f=m_;}tf[i]=f;st[i]=7;}
   float hh=b[B_HIPS].y*.958f-.03f*sat((g.g(org.x-td.x*.35f,org.z-td.z*.35f)-g.g(org.x+td.x*.35f,org.z+td.z*.35f))/.25f);V pw=cen+Y*hh+td*(.02f+.05f*sat(v));pt=ler(pw,pt,smooth(.35f,.95f,ex));}
  // 摔倒：縮起來翻一圈再站起來
  float w0=md==BAIL?smooth(0.f,.17f,R.bt)*(1-smooth(.60f,.93f,R.bt)):0;V ax=rt;F Tq;V tp{};V hT_[2];
  if(md==BAIL){float k=smooth(.02f,.58f,R.bt),ph=-k*TAU*(R.landV+len(R.hv)>1.5f?1:.0f);float gy_=q.p.y;V ctr=org;ctr.y=gy_+ler(.62f,.31f,smooth(0.f,.18f,R.bt))+.10f*sinf(PI*sat(R.bt/.25f));V u2=rotAx(norm(Y*.8f+td*.6f),ax,ph),f2=rotAx(norm(td-Y*.6f),ax,ph);Tq=basis(u2,f2);tp=ctr;for(int i=0;i<2;i++){float sx=i?1.f:-1.f;F f=basis(norm(u2-f2*.2f),norm(f2+u2*.1f));f.o=ctr-u2*.36f+f2*.20f+Tq.x*(sx*.10f);{F w=mixR(tf[i],f,w0);w.o=ler(tf[i].o,f.o,w0);tf[i]=w;}hT_[i]=ctr+f2*.47f-u2*.06f+Tq.x*(sx*.19f);}pt=ler(pt,tp,w0);Qp=mixR(Qp,Tq,w0);F Tc=basis(norm(u2+f2*1.0f),norm(f2-u2*.9f));Qc=mixR(Qc,Tc,w0);st[0]=st[1]=5;}
  // 腳的狀態換了：記住當下的差，很快收掉
  for(int i=0;i<2;i++){V cur=tf[i].o-org;if(init||foSt[i]<0){foOff[i]={};foT[i]=9;foRot[i]=tf[i];}else if(foSt[i]!=st[i]){foOff[i]=foot[i].o-tf[i].o;foRot[i]=foot[i];foT[i]=0;foTau[i]=(foSt[i]==1||foSt[i]==2)&&st[i]==0?.060f:.045f;}foSt[i]=st[i];foT[i]+=dt;float k=st[i]==7?0.f:st[i]==1?1-smooth(0.f,.155f,foT[i]):expf(-foT[i]/foTau[i]);if(foT[i]>.35f)k=0;F f=k>0?mixR(tf[i],foRot[i],k):tf[i];f.o=tf[i].o+foOff[i]*k;foot[i]=f;(void)cur;}
  // 骨盆：相對板子做彈簧，跟得上又有一點延遲
  V pr=pt-org;if(init){pel.x=pr;pel.v={};}else if(md==BAIL||md==WALL)pel.to(pr,26,dt);else{V hz{pr.x,0,pr.z};V px{pel.x.x,0,pel.x.z},pv{pel.v.x,0,pel.v.z};px=px+(pv=pv+((hz-px)*(17.f*17.f)-pv*34.f)*dt)*dt;float w=md==AIR&&R.popA<.12f?40.f:24.f;float a=(pr.y-pel.x.y)*w*w-2*w*pel.v.y;pel.v.y+=a*dt;pel.x.y+=pel.v.y*dt;pel.x.x=px.x;pel.x.z=px.z;pel.v.x=pv.x;pel.v.z=pv.z;}
  V Ph=org+pel.x;
  auto ank=[&](int i){V a=b[i?B_RFT:B_LFT],so=m->sole;so.x*=i?1:-1;return foot[i].o+foot[i].vec(a-so);};
  const int TH[2]={B_LTH,B_RTH},SN[2]={B_LSN,B_RSN},FT[2]={B_LFT,B_RFT},TO[2]={B_LTO,B_RTO};
  for(int it=0;it<6;it++)for(int i=0;i<2;i++){V hj=Ph+Qp.vec(b[TH[i]]-b[B_HIPS]),d=ank(i)-hj;float L=len(d),mx=(len(b[SN[i]]-b[TH[i]])+len(b[FT[i]]-b[SN[i]]))*.985f;if(L>mx)Ph=Ph+d*((L-mx)/L*.62f);if(L<.27f)Ph=Ph-d*((.27f-L)/max(L,.05f)*.6f);}
  if(md==BAIL){float gy_=g.soil(Ph.x,Ph.z);Ph.y=max(Ph.y,gy_+.20f);}
  // 抓板：手臂搆不到板緣時軀幹再往下折，直到搆得到
  int gi=R.grabK==T_NOSEG?fi:bi;V grab{};float gw=0;if(R.grabP>0&&md==AIR){float z=R.grabK==T_NOSEG?-.385f:R.grabK==T_TAILG?.385f:.03f;grab=D.o+D.y*(deckTop(z)-.012f)+D.z*z+D.x*(gf*(R.grabK==T_INDY?.118f:.02f));gw=smooth(0.f,1.f,R.grabP);
   const int ua=gi?B_RUA:B_LUA,fa=gi?B_RFA:B_LFA,ha=gi?B_RHA:B_LHA;float al=len(b[fa]-b[ua])+len(b[ha]-b[fa])+.080f;F P0=Qp,C0=Qc;auto rot=[](F&q,V k,float a){q.x=rotAx(q.x,k,a);q.y=rotAx(q.y,k,a);q.z=rotAx(q.z,k,a);};
   for(int it=0;it<10;it++){F Qm=mixR(Qp,Qc,.5f);V Ps=Ph+Qp.vec(b[B_SPINE]-b[B_HIPS]),Pu=Ps+Qm.vec(b[B_CHEST]-b[B_SPINE])+Qc.vec(b[ua]-b[B_CHEST]),d=grab-Pu;float need=len(d)-al*.965f;if(need<.002f)break;V ar=Pu-Ps,k=cross(ar,d);if(len(k)<1e-4f)break;k=norm(k);float a=min(.30f,need/max(.1f,len(cross(ar,norm(d))))*.8f);rot(Qc,k,a);rot(Qp,k,a*.42f);}
   Qp=mixR(P0,Qp,gw);Qc=mixR(C0,Qc,gw);}
  const bool cr=ft&&q.carry>.02f;if(cr){gi=R.fs>0?0:1;grab=D.o+D.y*.088f+(D.x.y<0?D.x:-D.x)*.100f;gw=smooth(.25f,.92f,q.carry);}   // 板子夾在身側：手指勾住板子下緣
  // ── 軀幹與頭 ──
  F Qs=mixR(Qp,Qc,.5f);auto put=[&](int k,V p,const F&r){J[k]=r;J[k].o=p-org;};put(B_HIPS,Ph,Qp);V Ps=Ph+Qp.vec(b[B_SPINE]-b[B_HIPS]);put(B_SPINE,Ps,Qs);V Pc=Ps+Qs.vec(b[B_CHEST]-b[B_SPINE]);put(B_CHEST,Pc,Qc);
  // 頭：看行進方向，超過頸部範圍就停；帶一點延遲
  float cy=atan2f(-Qc.z.x,Qc.z.z);float ty=atan2f(td.x,-td.z);V cz=norm(V{-Qc.z.x,0,-Qc.z.z});ty=atan2f(cross(cz,td).y,dot(cz,td));(void)cy;if(md==BAIL)ty*=1-w0;ty=clamp(fold(ty),-1.25f,1.25f);float pi_=md==BAIL?ler(-.05f,.55f,w0):(idle?.02f:.10f)+.10f*sat(R.chg)+(md==GRIND?.12f:0);if(init){hd={ty,0};hp={pi_,0};}else{hd.to(ty,11,dt);hp.to(pi_,10,dt);}
  V hf=rotY(cz,hd.x);V hu=md==BAIL?norm(ler(Y,Qc.y,w0)):norm(Y+U*.35f+Qc.y*.25f);if(md==BAIL&&w0>.02f)hf=norm(ler(hf,-Qc.z,w0));F Qh=basis(hu,hf);{V r=Qh.x;Qh=basis(rotAx(Qh.y,r,-hp.x),rotAx(-Qh.z,r,-hp.x));}F Qn=mixR(Qc,Qh,.5f);V Pn=Pc+Qc.vec(b[B_NECK]-b[B_CHEST]);put(B_NECK,Pn,Qn);V Phd=Pn+Qn.vec(b[B_HEAD]-b[B_NECK]);put(B_HEAD,Phd,Qh);headQ=Qh;eye=Phd+Qh.vec(V{0,.085f,-.105f});
  // ── 手 ──
  {float y=atan2f(fc.x,-fc.z),dy=init?0:atan2f(sinf(y-fcY),cosf(y-fcY));fcY=y;for(Sp3*h:{&hF,&hB}){h->x=rotY(h->x,-dy*.94f);h->v=rotY(h->v,-dy*.94f);}}
  const int SH[2]={B_LSH,B_RSH},UA[2]={B_LUA,B_RUA},FA[2]={B_LFA,B_RFA},HA[2]={B_LHA,B_RHA};
  for(int i=0;i<2;i++){bool ff=i==fi;float ra=(ff?s[S_RF].x:s[S_RB].x)+br*.8f,fw=ff?s[S_FF].x:s[S_FB].x,el=ff?s[S_EF].x:s[S_EB].x;float sx=i?1.f:-1.f;F A=mixR(Qc,basis(norm(U+Y*.4f),fc),.55f);
   F Qsh=Qc;{float a=sx*clamp((ra-25)*.22f,-4.f,18.f)*deg+br*.006f*sx;V z=Qc.z;Qsh=basis(rotAx(Qc.y,z,a),-z);}V Psh=Pc+Qc.vec(b[SH[i]]-b[B_CHEST]);put(SH[i],Psh,Qsh);V Pu=Psh+Qsh.vec(b[UA[i]]-b[SH[i]]);
   float l1=len(b[FA[i]]-b[UA[i]]),l2=len(b[HA[i]]-b[FA[i]]);V o=A.x*sx;V dir=norm(o*sinf(ra*deg)-A.y*cosf(ra*deg)-A.z*sinf(fw*deg)*1.f);V T=Pu+dir*((l1+l2)*(.985f-.30f*el));
   bool gh=gw>0&&i==gi;
   if(md==BAIL)T=ler(T,hT_[i],w0);Sp3&h=ff?hF:hB;V rel=T-org;if(init){h.x=rel;h.v={};}else h.to(rel,md==BAIL?24:13,dt,.86f);V W1=org+h.x;if(gh&&!cr)W1=W1+norm(V{fd.x,0,fd.z})*(.36f*sinf(PI*gw));
   if(gh){V to=norm(grab-(init?Pu:org+J[FA[i]].o));V tgt=grab-to*.085f;W1=ler(W1,tgt,gw);}   // 手掌到板緣：關節在手腕，掌心再往前約 8.5 公分
   V gd=W1;float gh_=g.g(gd.x,gd.z)+.05f;if(W1.y<gh_)W1.y=gh_;
   V d=W1-Pu;float L=len(d),mx=(l1+l2)*.995f;if(L>mx){d=d*(mx/L);L=mx;}if(L<.18f){d=norm(d)*.18f;L=.18f;}V dn=norm(d);V pole=A.z*1.f+o*.45f-A.y*.35f;if(ra>95)pole=A.z*.8f-A.y*.8f+o*.2f;if(gh&&!cr)pole=ler(pole,o*1.f+A.z*.5f,gw);pole=norm(pole-dn*dot(pole,dn));float x=(l1*l1-l2*l2+L*L)/(2*L),y=sqrtf(max(0.f,l1*l1-x*x));V E=Pu+dn*x+pole*y,Hn=Pu+d;
   V p0=norm(V{sx*.35f,0,1});V h0=cross(b[FA[i]]-b[UA[i]],p0);V hn=cross(E-Pu,pole);F Qu=fromTo(b[FA[i]]-b[UA[i]],h0,E-Pu,hn),Qf=fromTo(b[HA[i]]-b[FA[i]],h0,Hn-E,hn);put(UA[i],Pu,Qu);put(FA[i],E,Qf);put(HA[i],Hn,Qf);}
  // ── 腿 ──
  for(int i=0;i<2;i++){V hj=Ph+Qp.vec(b[TH[i]]-b[B_HIPS]),an=ank(i),d=an-hj;float l1=len(b[SN[i]]-b[TH[i]]),l2=len(b[FT[i]]-b[SN[i]]),L=len(d),mx=(l1+l2)*.999f;if(L>mx){d=d*(mx/L);L=mx;}V dn=norm(d);float sx=i?1.f:-1.f;V toe=-foot[i].z;V pole=norm(norm(toe-dn*dot(toe,dn))*.62f+norm(-Qp.z)*.55f+Qp.x*(sx*(.16f+(cr?0.f:.55f*gw)))+U*.12f);pole=norm(pole-dn*dot(pole,dn));float x=(l1*l1-l2*l2+L*L)/(2*L),y=sqrtf(max(0.f,l1*l1-x*x));V K=hj+dn*x+pole*y;V A=hj+d;
   V h0=cross(b[SN[i]]-b[TH[i]],-Z),hn=cross(K-hj,pole);put(TH[i],hj,fromTo(b[SN[i]]-b[TH[i]],h0,K-hj,hn));F Qs_=fromTo(b[FT[i]]-b[SN[i]],h0,A-K,hn);
   {const float TW=.6f;V k=norm(A-K),f0=Qs_.vec(-Z),f1=toe;f0=f0-k*dot(f0,k);f1=f1-k*dot(f1,k);float q=len(f1);if(len(f0)>.1f&&q>.1f){float a_=atan2f(dot(cross(f0,f1),k),dot(f0,f1));a_=clamp(a_*TW,-.75f,.75f)*sat((q-.1f)/.4f);Qs_.x=rotAx(Qs_.x,k,a_);Qs_.y=rotAx(Qs_.y,k,a_);Qs_.z=rotAx(Qs_.z,k,a_);}}   // 小腿繞自己的軸往腳尖方向轉一部分，扭轉不全擠在腳踝
   put(SN[i],K,Qs_);F Qf=foot[i];put(FT[i],A,Qf);V tj=A+Qf.vec(b[TO[i]]-b[FT[i]]);F Qt=Qf;if(st[i]==1&&foot[i].y.y<.97f){float up=asinf(clamp(foot[i].z.y,-1.f,1.f));Qt=tipF(Qf,-clamp(up*.8f,0.f,40*deg),0,0);}else if(st[i]==7&&gt[i].heel>.01f&&ex<.3f)Qt=tipF(Qf,-min(gt[i].heel,40*deg)*(gt[i].sw?.3f:.9f),0,0);else if(st[i]==0&&(i==bi?hl_:hf_)>.01f)Qt=tipF(Qf,-(i==bi?hl_:hf_)*.85f,0,0);put(TO[i],tj,Qt);
   if(last){V so=m->sole;so.x*=sx;so=so+cpt[i];V p=A+Qf.vec(so-b[FT[i]]);footGap[i]=st[i]==0?dot(p-S.o,S.y)-deckTop(dot(p-S.o,S.z)):st[i]==1?p.y-g.height(p.x,p.z):0;}}
  // 摔倒時手腳跟著翻，整個人抬到最低點剛好貼地
  if(md==BAIL){float lo=0;const float RD[NBONE]={.12f,.12f,.13f,.08f,.13f,.09f,.06f,.05f,.05f,.09f,.06f,.05f,.05f,.09f,.06f,.075f,.02f,.09f,.06f,.075f,.02f};auto lowp=[&](V p,float rr){lo=max(lo,g.soil(p.x,p.z)+rr-p.y);};for(int k=0;k<NBONE;k++)lowp(org+J[k].o,RD[k]);lowp(org+J[B_HEAD].o+J[B_HEAD].y*.09f,.13f);for(int i=0;i<2;i++){lowp(org+J[FA[i]].o+(J[HA[i]].o-J[FA[i]].o)*1.35f,.03f);for(float e:{-.10f,.13f}){V so=m->sole;so.x*=i?1:-1;lowp(org+J[FT[i]].o+J[FT[i]].vec(so-b[FT[i]])-J[FT[i]].z*e,0);}}if(lo>0){for(auto&j:J)j.o.y+=lo;eye.y+=lo;}}
  init=false;}
 // 寫進 GPU：每根骨頭 x' = R*(x-b)+o
 void bones(V4*o,float speed,bool rst)const{for(int k=0;k<NBONE;k++){const F&f=J[k];V b=m->b[k];V t=f.o-f.vec(b);for(int r=0;r<3;r++)o[k*3+r]={{(&f.x.x)[r],(&f.y.x)[r],(&f.z.x)[r]},(&t.x)[r]};}o[63]={{fmodf(time,600.f),.0035f+.0016f*min(speed,8.f),rst?1.f:0.f},0};}
};
