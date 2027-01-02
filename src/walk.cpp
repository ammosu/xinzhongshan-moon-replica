// 走路版：與影片版同一個場景的即時光線追蹤（X11 視窗；--shot／--bench 為無頭驗證）
#include <queue>
#include "geo.hpp"
#include "art.hpp"
#include "png.hpp"
#include "sky.hpp"
#include "scene.hpp"
#include "vk.hpp"
#include "view.hpp"
#include "collide.hpp"
#include <atomic>
#include <queue>
#include <csignal>
#include <fcntl.h>
#include "skate.hpp"
#define Font XFont_
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/keysym.h>
#include <X11/XKBlib.h>
#include <X11/extensions/XShm.h>
#undef Font
#include <sys/ipc.h>
#include <sys/shm.h>
double now(){return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count();}
struct Eye{V p{};float yaw=0,pitch=-3;   // 方位 0＝北（-z），順時針為正
 F f()const{float a=yaw*deg,b=pitch*deg;V d{sinf(a)*cosf(b),sinf(b),-cosf(a)*cosf(b)},r{cosf(a),0,sinf(a)};return {p,r,cross(r,d),-d};}};
#include "tricktest.hpp"
#include "posetest.hpp"
#include "rider.hpp"
#include "walltest.hpp"
#include "foottest.hpp"
#include "pushtest.hpp"
#include "stairtest.hpp"
#include "play.hpp"
#include "score.hpp"
#include "hud.hpp"
#include "goaltest.hpp"
#include "demo.hpp"
#include "under.hpp"
const int ND_RIDER=3,ND_PROP=5;   // 會動的實例：0–2 滑板、3–4 滑板手（身體、頭）、之後是道具
struct Live{GPU gpu;vector<F> dyn,dynP;vector<char> dynS;bool moved=false,rstSkin=true;V wb{1,1,1};int w,h,spp;float fov=68,g=.55f;u32 frame=0;int side=0,rest=0;bool first=true,actorOn=false,useSkin=false;F last;float lf=0;double ms=0;Rider rd;struct Ex{V c{},e{};};vector<Ex> ext;
 Live(int w,int h,int spp,int nd,const RiderModel*m):w(w),h(h),spp(spp){gpu.live=true;gpu.ndyn=nd;if(m&&m->ok){gpu.skinParts={m->body,m->head};gpu.parts_n=m->ntri;gpu.skinV=m->sv;rd.m=m;useSkin=true;}gpu.init(w,h);dyn.assign(nd,F{{0,-50,0}});dynP=dyn;dynS.assign(nd,1);ext.resize(nd);for(auto&q:gpu.dynMask)q=1;auto L=look();wb=L[34].v;memcpy(gpu.ctl.ptr,L.data(),L.size()*16);((V4*)gpu.ctl.ptr)[22]=V4{{0,0,1},0};}
 // 擺一件會動的東西；snap＝瞬間搬過去，不留殘影
 void put(int i,const F&f,int mask=1,bool snap=false){if(i>=int(dyn.size()))return;auto&d=dyn[i];if(len(f.o-d.o)>1e-6f||dot(f.x,d.x)<dot(f.x,f.x)-1e-8f||dot(f.y,d.y)<dot(f.y,f.y)-1e-8f||gpu.dynMask[i]!=u32(mask))moved=true;d=f;gpu.dynMask[i]=mask;if(snap)dynS[i]=1;}
 // 滑板與滑板手。fp＝第一人稱：頭不進直接視線，影子照樣有
 void actor(const Ride&r,const Walkable&g,float dt,bool fp,bool snap=false){F b[3];r.parts(g,b);for(int i=0;i<3;i++)put(i,b[i],1,snap);if(useSkin){if(snap)rd.reset();rd.update(r,g,max(dt,1e-4f));rd.bones((V4*)gpu.bones.ptr,fabsf(r.v),snap||rstSkin);put(3,F{rd.org},1,snap);put(4,F{rd.org},fp?16:1,snap);actorOn=true;moved=true;}}
 void hideRider(){if(!useSkin)return;for(int i:{3,4})put(i,F{{0,-50,0}},0,true);actorOn=false;}
 u32* pix(){return (u32*)gpu.result.ptr;}
 void draw(F c,bool bgr){
  float fl=h*.5f/tanf(fov*.5f*deg);struct{V4 e,r,u,b;int i[4];} q;bool still=!first&&!moved&&len(c.o-last.o)<1e-5f&&dot(c.z,last.z)>1-1e-7f&&fl==lf;if(first){last=c;lf=fl;}
  rest=still?min(rest+1,4000):0;q.e={last.o,lf};q.r={last.x,0};q.u={last.y,0};q.b={last.z,0};side^=1;q.i[0]=side;q.i[1]=still;q.i[2]=first;q.i[3]=rest;memcpy(gpu.cam2.ptr,&q,sizeof q);
  {V4*d=(V4*)gpu.dynB.ptr;int nb=0;for(size_t i=0;i<dyn.size();i++){if(dynS[i]||first)dynP[i]=dyn[i];const F&f=dynP[i];for(int r=0;r<3;r++)d[32+i*3+r]={{(&f.x.x)[r],(&f.y.x)[r],(&f.z.x)[r]},(&f.o.x)[r]};
     if(i<3||i>=ND_PROP){float mv=len(dyn[i].o-dynP[i].o)+len(dyn[i].x-dynP[i].x)+len(dyn[i].z-dynP[i].z);if((mv>1e-5f||(i==0&&actorOn))&&nb<14&&i!=1&&i!=2){V e=i==0?(actorOn?V{.85f,1.10f,.85f}:V{.5f,.25f,.5f}):ext[i].e;V o=dyn[i].o+(i==0?Y*(actorOn?.95f:.05f):ext[i].c);if(e.x>0){d[1+nb*2]={o,0};d[2+nb*2]={e,0};nb++;}}}}
   d[0]={{float(nb),0,0},0};}
  Expo sk=routeSun(c.o.z);Push pc{{c.o,fl},{c.x,g*wb.x},{c.y,g*wb.y},{c.z,g*wb.z},{},{},w,h,0,int(++frame),0,spp,0,bgr?3:1,{sk.sun,sk.white}};double t=now();
  gpu.begin();if(useSkin&&actorOn){gpu.skin();rstSkin=false;}if(moved){gpu.moveInst(dyn.data());moved=false;}dynP=dyn;fill(dynS.begin(),dynS.end(),0);for(int y=0;y<h;y+=96){pc.y0=y;gpu.record(0,pc,min(96,h-y));}pc.y0=0;auto P=[&](int i,int p){pc.pass=p;gpu.record(i,pc,h);};
  P(2,0);for(int p:{0,1,9,10,2})P(1,p);P(2,3);P(2,1);P(2,2);for(int p=3;p<9;p++)P(1,p);gpu.submit();ms=(now()-t)*1000;first=false;last=c;lf=fl;meter();}
 void meter(){ // 自動曝光：下半部權重較高，慢慢調
  double s=0,n=0;auto*p=pix();for(int y=h/16;y<h;y+=h/45)for(int x=w/32;x<w;x+=w/64){u32 c=p[y*w+x];float l=(((c>>8)&255)*.6f+(c&255)*.2f+((c>>16)&255)*.2f)/255,k=y<h/3?.35f:1;s+=k*l;n+=k;}
  float m=s/n,t=clamp(g*powf(.47f/max(.05f,m),1.5f),.42f,4.5f);if(fabsf(logf(t/g))>.03f)g*=expf(logf(t/g)*.05f);}
};
struct Spot{const char*name;float x,z,yaw,pitch;};
// 地標由南往北；數字鍵 1–9 對應 KEYS，Tab／Shift+Tab 依序跳
const Spot SPOTS[]={{"南京西路口",35.0f,203.4f,281,-1},{"聖誕樹廣場",22.0f,193.5f,332,1},{"階梯座位與電梯塔",11.5f,166.5f,322,0},{"大樹花台",5.6f,142,4,0},{"指標柱",11.5f,123.2f,52,0},{"充氣娃娃廣場",16.4f,93.5f,332,2},{"長坡道",5.0f,73.5f,354,-2},{"R7 出口",6.6f,51.0f,58,0},{"月亮步道南端",5.4f,21.5f,342,-2},{"月亮",-1.1f,-6.5f,330,-1},{"月亮回頭看",-.6f,-6.5f,176,-2},{"R9 出口前",-8.6f,-40,176,-1},{"R9 出口背後",-7.6f,-51.5f,28,-1},{"樹陣廣場",-6.6f,-80,350,0},{"大階梯與坡道",-9.6f,-97.5f,338,1},{"燈飾拱廊",-12.6f,-126.5f,350,1},{"中央矮牆",-17.6f,-151,346,-1},{"25 巷口",-23.2f,-167.5f,284,-2},{"汽水瓶與糖果",-24.6f,-188.5f,356,0},{"藍色大象與天橋",-24.6f,-216,334,0},{"看台",-28.6f,-242.6f,326,0},{"圓球燈樹",-37.4f,-268.6f,340,0},{"雙連站出口",-43.6f,-296.5f,318,0},{"民生西路口",-46.4f,-309.5f,340,1}};
const int NSPOT=sizeof SPOTS/sizeof*SPOTS,KEYS[9]={0,1,2,5,8,12,15,19,22},START=12;
// 滑板自動滑一趟（不畫圖），回報能不能滑到底
bool rideTest(const Walkable&gd,vector<P2> way,const char*nm){if(way.size()<9){fprintf(stderr,"滑行檢查（%s）：找不到避開台階的路線\n",nm);return false;}{string b;int n=0;for(size_t i=2;i+2<way.size();i+=2){float s=(gd.height(way[i+2][0],way[i+2][1])-gd.height(way[i-2][0],way[i-2][1]))/hypotf(way[i+2][0]-way[i-2][0],way[i+2][1]-way[i-2][1]);if(fabsf(s)>.10f&&n++<40){char c[60];snprintf(c,60," (%.0f,%.0f)%+.0f%%",way[i][0],way[i][1],s*100);b+=c;}}if(n)fprintf(stderr,"  坡度超過 10%%：%s\n",b.c_str());}
 Pilot pl;pl.way=way;Ride R;R.place(gd,{way[0][0],0,way[0][1]},atan2f(way[3][0]-way[0][0],-(way[3][1]-way[0][1]))/deg);int hits=0,air=0;float vm=0,t=0,stuck=0;for(;t<600&&!pl.done&&stuck<6;t+=1/120.f){float st;bool pu,br;pl.drive(R,st,pu,br);bool a=R.air;R.step(gd,1/120.f,st,pu,br,false);air+=R.air&&!a;if(R.evHit){hits++;fprintf(stderr,"  撞到 (%.2f, %.2f)\n",R.p.x,R.p.z);}vm=max(vm,R.v);stuck=fabsf(R.v)<.1f?stuck+1/120.f:0;}
 fprintf(stderr,"滑行檢查（%s）：路線 %.0f 公尺，滑到 (%.1f, %.1f)，%.0f 秒，最高 %.1f m/s，撞 %d 次、離地 %d 次 → %s\n",nm,way.size()*.5f,R.p.x,R.p.z,t,vm,hits,air,pl.done?"滑到底":"卡住");return pl.done;}
int main(int argc,char**argv)try{
 int w=1280,h=720,spp=2;bool bench=false;string shot,map;float fov=68;int hold=160,trail=0;float r0=0,r1=1e9f;bool check=false,skate=false,mute=false,chase0=false,fp0=false;string clips,demo,signs,script;string ride,tricks;struct S{float x,z,yaw,pitch;};vector<S> shots;
 for(int i=1;i<argc;i++){string a=argv[i];auto next=[&]()->string{if(++i>=argc)throw runtime_error("缺少參數");return argv[i];};
  if(a=="--size"){if(sscanf(next().c_str(),"%dx%d",&w,&h)!=2)throw runtime_error("--size 寬x高");w=w/4*4;}else if(a=="--spp")spp=clamp(stoi(next()),1,8);else if(a=="--bench")bench=true;else if(a=="--hold")hold=stoi(next());else if(a=="--map")map=next();else if(a=="--trail")trail=stoi(next());else if(a=="--check")check=true;else if(a=="--under")tricks="under";else if(a=="--pick"){tricks="pick";demo=next();}else if(a=="--signs"){signs=next();check=true;}else if(a=="--tricks")tricks=next();else if(a=="--probe"){WALK=true;stringstream q(next());float x,z;while(q>>x>>z)printf("%.2f %.2f %.3f\n",x,z,gy(x,z));return 0;}else if(a=="--sounds"){ // 離線試音：每段 2 秒依序輸出（48 kHz 立體聲 f32），不載入場景
   Sound snd;ofstream f(next(),ios::binary);vector<float> b(1600);const char*nm[]={"roll4","roll7","ledge5050","rail5050","boardslide_ledge","boardslide_rail","ollie_flip","bail","brush","grass","push"};for(int s=0;s<11;s++){for(int k=0;k<120;k++){snd.speed=s==0?4:s==1?7:s==9?3:s==10?2.5f:s==6||s==8?4:0;snd.air=s==6&&k>6&&k<48;bool g=s>=2&&s<=5;snd.gLv=g&&k>6&&k<104?.85f:0;snd.gKind=(s==3||s==5?1:0)|(s>=4?2:0);snd.brushLv=s==8&&k<70?1.f:0.f;snd.grassLv=s==9?1.f:0.f;using S=Sound;if(g&&k==6)snd.shot(S::SH_LOCK,1,s==3||s==5);if(g&&k==104)snd.shot(S::SH_LOCK,.35f,2);if(s==6){if(k==6)snd.shot(S::SH_POP,.9f);if(k==9)snd.shot(S::SH_FLIP);if(k==31)snd.shot(S::SH_CATCH);if(k==48)snd.shot(S::SH_LAND,.9f);}if(s==7&&k==10)snd.shot(S::SH_BAIL);if(s==10&&k==20)snd.shot(S::SH_PUSH);if(s<2&&k%24==0)snd.shot(S::SH_SEAM,.8f,3500);snd.fill(b.data(),800);f.write((char*)b.data(),1600*4);}cerr<<s*2<<" "<<nm[s]<<"\n";}return 0;}
  else if(a=="--skate")skate=true;else if(a=="--chase")chase0=true;else if(a=="--first")fp0=true;else if(a=="--clips")clips=next();else if(a=="--mute")mute=true;else if(a=="--demo")demo=next();else if(a=="--script")script=next();else if(a=="--ride")ride=next();else if(a=="--from")r0=stof(next());else if(a=="--to")r1=stof(next());else if(a=="--fov")fov=stof(next());
  else if(a=="--shot"){shot=next();stringstream q(next());S s;while(q>>s.x>>s.z>>s.yaw>>s.pitch)shots.push_back(s);}
  else{cerr<<"walk [--size 1280x720] [--spp 2] [--fov 68] [--skate] [--chase] [--mute] | --ride 影片.mp4 [--from 公尺 --to 公尺] | --check | --shot 檔名%d.png \"x z 方位 仰角 …\" [--hold 格數] | --bench | --map 檔.png\n";return 1;}}
 double t=now();WALK=true;if((!check&&tricks.empty())||bench||!shots.empty())buildSky();scene();if(!signs.empty()){ofstream f(signs);auto cl=[](string t){for(char&c:t)if(c=='\t'||c=='\n')c=' ';return t;};for(auto&r:signRecs){char b[400];snprintf(b,400,"%06x\t%06x\t%.2f\t%.2f\t%.3f %.3f %.3f %.3f %.3f %.3f %.3f %.3f %.3f %.3f %.3f %.3f",r.bg&0xffffff,r.fg&0xffffff,r.w,r.h,r.p[0].x,r.p[0].y,r.p[0].z,r.p[1].x,r.p[1].y,r.p[1].z,r.p[2].x,r.p[2].y,r.p[2].z,r.p[3].x,r.p[3].y,r.p[3].z);f<<cl(r.name)<<"\t"<<cl(r.text)<<"\t"<<cl(r.unsure)<<"\t"<<b<<"\n";}cerr<<signRecs.size()<<" 面招牌寫到 "<<signs<<"\n";return 0;}Walkable gd;gd.build();Play PL;PL.litter=litterPts;if(const char*e=getenv("PROP_TRY");e&&!tricks.empty()){PLACES.clear();stringstream q(e);PlaceP p;while(q>>p.kind>>p.x>>p.z>>p.yaw)PLACES.push_back(p);}PL.bake(gd);cerr<<"場景 "<<now()-t<<" 秒\n";auto&RP=routePath();P2 pS=RP[3],pN=RP[RP.size()-4];if(!map.empty())gd.dump(map);if(tricks=="tests"){ // 全部測試在同一個行程裡跑：場景只載入一次
  auto w=gd.skateLine(pS,pN);RiderModel rm;bool ok[13]{};fprintf(stderr,"可攜道具（影片裡沒有）\n");ok[0]=PL.checkPlaces(gd,w);ok[1]=gd.reach();ok[2]=rm.load("assets/rider/rider.glb");PL.show(gd,true);auto w1=gd.skateLine(pS,pN),w2=w1;{ofstream f("out/skate_line.txt");for(auto&q:w1)f<<q[0]<<" "<<q[1]<<"\n";}reverse(w2.begin(),w2.end());const Walkable&cg=gd;
  {vector<jthread> th;th.emplace_back([&]{ok[3]=rideTest(cg,w1,"往北");});th.emplace_back([&]{ok[4]=rideTest(cg,w2,"往南");});ok[5]=testPhys(cg);}ok[6]=testPose(cg,rm);bool g3=testGaps(cg),g2=testGrind(gd);ok[7]=testScore(cg);ok[8]=testGoals(cg);ok[9]=testWall(cg,rm,w1);ok[10]=testFoot(cg,rm,w1);ok[11]=testPush(cg,rm);ok[12]=testStairs(cg,rm);const char*nm[]={"道具位置","連通","角色模型","往北滑行","往南滑行","動作","姿勢","計分","地點挑戰","撞牆","著地腳","蹬地","樓梯"};bool all=g2&&g3;string b;for(int i=0;i<13;i++){all&=ok[i];b+=string(ok[i]?" ✓":" ✗")+nm[i];}fprintf(stderr,"總結：%s%s可磨邊%s可跳落差 → %s（%.0f 秒）\n",b.c_str(),g2?" ✓":" ✗",g3?" ✓":" ✗",all?"全部通過":"有沒過的",now()-t);return all?0:2;}
 if(tricks=="under")return scanUnder(gd)?0:2;if(tricks=="pick"){pickRay(gd,demo);return 0;}if(!tricks.empty()){bool ok=true;if(tricks!="grind"&&tricks!="pose"){auto w=gd.skateLine(pS,pN);fprintf(stderr,"可攜道具（影片裡沒有）\n");ok&=PL.checkPlaces(gd,w);if(tricks=="prop")return ok?0:2;}PL.show(gd,true);if(tricks=="wall"){RiderModel rm;return rm.load("assets/rider/rider.glb")&&testWall(gd,rm,gd.skateLine(pS,pN))?0:2;}if(tricks=="stairs"){RiderModel rm;return rm.load("assets/rider/rider.glb")&&testStairs(gd,rm)?0:2;}if(tricks=="push"){RiderModel rm;return rm.load("assets/rider/rider.glb")&&testPush(gd,rm)?0:2;}if(tricks=="foot"){RiderModel rm;return rm.load("assets/rider/rider.glb")&&testFoot(gd,rm,gd.skateLine(pS,pN))?0:2;}if(tricks=="pose"){RiderModel rm;return rm.load("assets/rider/rider.glb")&&testPose(gd,rm)?0:2;}if(tricks=="demo"){gd.lines.size();Demo d;return d.plan(gd,gd.skateLine(pS,pN))?0:2;}if(tricks=="score")return testScore(gd)&&testGoals(gd)?0:2;if(tricks!="grind")ok&=testPhys(gd);if(tricks!="phys")ok&=testGrind(gd);return ok?0:2;}if(check){bool ok=gd.reach(),ok2=true;PL.show(gd,true);{auto w=gd.skateLine(pS,pN);ofstream f("out/skate_line.txt");for(auto&q:w)f<<q[0]<<" "<<q[1]<<"\n";ok2=rideTest(gd,w,"往北");reverse(w.begin(),w.end());ok2&=rideTest(gd,w,"往南");}PL.show(gd,false);if(shots.empty()&&!bench)return ok&&ok2?0:2;}if(!map.empty()&&shots.empty()&&!bench)return 0;
 static RiderModel RM_;if(!skate&&ride.empty()&&clips.empty()&&demo.empty()&&(bench||!shots.empty())){}else RM_.load("assets/rider/rider.glb");vector<Inst> mv;PL.scenePick(mv);{SkateModel m=skateModel();for(int i=0;i<3;i++)insts.push_back({F{{0,-50,0}},i?m.truck:m.deck,1});}{int d0=insts.back().part;insts.push_back({F{{0,-50,0}},RM_.ok?RM_.body:d0,1});insts.push_back({F{{0,-50,0}},RM_.ok?RM_.head:d0,1});}PL.addInsts(mv);PL.base=ND_PROP;Live L(w,h,spp,ND_PROP+PL.count(),&RM_);auto pput=[&](int i,const F&f,int mask,bool snap){L.put(i,f,mask,snap);};PL.rest(pput);PL.place(pput);for(int i=0;i<PL.nReact;i++)if(PL.rs[i].kind)L.ext[ND_PROP+i]={Y*(PL.rs[i].h*.5f),V{PL.rs[i].r+.5f,PL.rs[i].h*.5f+.4f,PL.rs[i].r+.5f}};L.fov=fov;vector<Part>().swap(parts);Eye e;const float EYE=1.60f;auto place=[&](S s){V p=gd.nearest({s.x,0,s.z});e.p={p.x,gd.height(p.x,p.z)+EYE,p.z};e.yaw=s.yaw;e.pitch=s.pitch;};
 if(!shots.empty()){int i=0;for(auto s:shots){place(s);if(hypotf(e.p.x-s.x,e.p.z-s.z)>.01f)cerr<<"  ("<<s.x<<", "<<s.z<<") 站不住，移到 ("<<e.p.x<<", "<<e.p.z<<")\n";L.first=true;for(int k=trail;k>0;k--){Eye q=e;float a=(e.yaw-.35f*k)*deg;q.yaw=e.yaw-.35f*k;q.p=e.p-V{sinf(a),0,-cosf(a)}*(1.35f/60*k);q.p.y=e.p.y;L.draw(q.f(),false);}for(int k=0;k<hold;k++)L.draw(e.f(),false);char b[300];snprintf(b,300,shot.c_str(),i++);png(b,w,h,L.pix());cerr<<b<<" 增益 "<<L.g<<" "<<L.ms<<" ms\n";}if(!bench)return 0;}
 vector<S> st;for(auto&q:SPOTS)st.push_back({q.x,q.z,q.yaw,q.pitch});
 if(bench){ // 全程每 30 公尺一點：往前走並轉一圈，量每格毫秒，另存畫面
  filesystem::create_directories("out/walk");vector<double> all;int id=0;double worst=0;auto&P=routePath();
  for(size_t s=4;s+4<P.size();s+=30){P2 a=P[s-3],b=P[s+3];place({P[s][0],P[s][1],atan2f(b[0]-a[0],-(b[1]-a[1]))/deg,-3});L.first=true;vector<double> m;for(int k=0;k<100;k++){float a=e.yaw*deg;walkMove(gd,e.p,V{sinf(a),0,-cosf(a)}*(1.35f/60));e.p.y=gd.height(e.p.x,e.p.z)+EYE;if(k>=30)e.yaw+=360/70.f;L.draw(e.f(),false);if(k>5)m.push_back(L.ms);if(k==29||k==64){char c[99];snprintf(c,99,"out/walk/bench%02d.png",id++);png(c,w,h,L.pix());}}
   all.insert(all.end(),m.begin(),m.end());sort(m.begin(),m.end());double p=m[m.size()*95/100];worst=max(worst,p);fprintf(stderr,"  第 %3zu 公尺 (%.0f, %.0f)：中位 %.1f ms，p95 %.1f ms\n",s,P[s][0],P[s][1],m[m.size()/2],p);}
  sort(all.begin(),all.end());double md=all[all.size()/2],p=all[all.size()*95/100];fprintf(stderr,"%dx%d spp %d 全程：中位 %.1f ms（%.0f fps），p95 %.1f ms（%.0f fps），最差一點的 p95 %.1f ms\n",w,h,spp,md,1000/md,p,1000/p,worst);return 0;}
 Ride R;RideCam C;C.chase=!fp0;(void)chase0;Sound snd;
 if(!clips.empty()||!ride.empty()||!demo.empty()){PL.show(gd,true);PL.place(pput);}
 if(!clips.empty()){ // 逐格圖：每列「名稱|x z 方位 速度（或 g編號）|事件|t0 t1 格數|鏡頭 c 跟拍 f 第一人稱 或 方位 仰角 距離|欄數」
  ifstream f(clips);string l;filesystem::create_directories("out/scratch");while(getline(f,l)){if(l.empty()||l[0]=='#')continue;vector<string> p;stringstream q(l);string w1;while(getline(q,w1,'|'))p.push_back(w1);if(p.size()<5)continue;Script sc;sc.parse(p[2]);float t0,t1;int n;stringstream(p[3])>>t0>>t1>>n;GPlan gp_;bool ug=false;R=Ride{};R.goofy=p[1].find('x')!=string::npos;
   if(p[1][0]=='g'){auto r=tryLine(gd,stoi(p[1].substr(1)));if(!r.ok){cerr<<p[0]<<"：這條磨不到\n";continue;}gp_=r.plan;ug=true;R.place(gd,gp_.st,gp_.yaw);R.v=4.5f;}else{float x,z,yw,v;stringstream(p[1])>>x>>z>>yw>>v;R.place(gd,{x,0,z},yw);R.v=v;}
   Score sc_;Goals gl_;Hud hd_;bool hud=p.size()>6;if(hud){hd_.help=p[6][0]=='H';hd_.tip=9;for(int q:{0,3,7,9})gl_.done[q]=hd_.help;}vector<u32> fb(size_t(w)*h);C=RideCam{};C.chase=p[4][0]!='f';C.reset();float oy=0,op=0,od=3,oh=.85f;bool orb=p[4][0]!='c'&&p[4][0]!='f';if(orb){stringstream q4(p[4]);q4>>oy>>op>>od;if(!(q4>>oh))oh=.85f;}int cols=p.size()>5?stoi(p[5]):6,rows=(n+cols-1)/cols;vector<u32> sheet(size_t(w)*cols*h*rows);L.first=true;const float dt=1/60.f;int k=0;float gmax=0,gmin=0;
   for(int fr=0;k<n;fr++){float t=fr*dt;R.evs.clear();In in=ug?gp_.drive(R):sc.at(t);if(ug&&R.mode!=ROLL){In e=sc.at(t);in.q|=e.q;in.e|=e.e;if(e.steer)in.steer=e.steer;}if(fr)R.tick(gd,dt,in);sc_.note(R,dt);gl_.note(sc_,R,dt);L.actor(R,gd,dt,!C.chase&&!orb,fr==0);if(!fr)PL.rest(pput);PL.step(gd,R,dt,true,pput);F cam=C.get(R,gd,dt,fov,L.fov,&L.rd.eye);if(orb){L.fov=fov;float a=(oy+(oy>=1000?0:R.a.head))*deg,b=op*deg;V d{sinf(a)*cosf(b),sinf(b),-cosf(a)*cosf(b)},r{cosf(a),0,sinf(a)};V c=R.view().p+Y*oh;cam={c-d*od,r,cross(r,d),-d};}
    for(int j=0;j<2;j++)gmax=max(gmax,L.rd.footGap[j]),gmin=min(gmin,L.rd.footGap[j]);bool shot=t>=t0+(t1-t0)*k/max(1,n-1)-1e-4f;if(t>t0-.35f||shot){if(L.first)for(int z=0;z<8;z++)L.draw(cam,false);L.draw(cam,false);}memcpy(fb.data(),L.pix(),size_t(w)*h*4);hd_.begin(fb.data(),w,h,false);if(hud)hd_.skate(sc_,gl_,R,dt);if(shot){int cx=k%cols,cy=k/cols;for(int y=0;y<h;y++)memcpy(&sheet[(size_t(cy)*h+y)*w*cols+size_t(cx)*w],&fb[size_t(y)*w],size_t(w)*4);k++;}for(auto&e:R.evs)fprintf(stderr,"%s %.2f 事件 %d %s\n",p[0].c_str(),t,e.t,(e.t==EV_FLIP||e.t==EV_GRIND||e.t==EV_MAN)&&e.a<NTRICK?TRICK[e.a]:"");}
   string o="out/scratch/clip_"+p[0]+".png";png(o,w*cols,h*rows,sheet.data());fprintf(stderr,"%s 腳底離板 %.1f～%.1f 公分，每格 %.1f ms\n",o.c_str(),gmin*100,gmax*100,L.ms);}
  return 0;}
 if(!demo.empty()){ // 花式示範：照模擬找好的輸入重播，跟拍為主，有聲音與畫面文字
  Demo d;float v0=3;if(!script.empty()){vector<string> p;string w1;stringstream q(script);while(getline(q,w1,'|'))p.push_back(w1);if(p.size()<3)throw runtime_error("--script \"x z 方位 速度|事件|秒數\"");float x,z,T=stof(p[2]);stringstream(p[0])>>x>>z>>d.yaw0>>v0;d.p0={x,0,z};d.fp0=d.fp1=1e9f;Script sc;sc.parse(p[1]);for(float t=0;t<T;t+=Demo::DT)d.rec.push_back(sc.at(t));}else if(!d.plan(gd,gd.skateLine(pS,pN)))return 2;signal(SIGPIPE,SIG_IGN);string tmp=demo+".tmp.mp4",wav=demo+".tmp.f32";char c[600];snprintf(c,600,"ffmpeg -v error -y -f rawvideo -pix_fmt rgba -s %dx%d -r 60 -i - -c:v libx264 -crf 20 -preset medium -pix_fmt yuv420p -vf scale=out_color_matrix=bt709 -colorspace bt709 -color_primaries bt709 -color_trc bt709 '%s'",w,h,tmp.c_str());FILE*vf=popen(c,"w"),*af=fopen(wav.c_str(),"wb");if(!vf||!af)throw runtime_error("無法寫影片");
  Score sc_;Goals gl_;Hud hd_;hd_.tip=9;R=Ride{};R.place(gd,d.p0,d.yaw0);R.v=v0;C.chase=true;C.reset();vector<float> a(1600);vector<u32> fb(size_t(w)*h);vector<double> ms;float side=0;bool fp=false;const float dt=1/60.f;
  for(size_t k=0;k*2+1<d.rec.size();k++){R.evs.clear();for(int q=0;q<2;q++)R.tick(gd,Demo::DT*1.0001f,d.rec[k*2+q]);snd.note(R);snd.extra(PL.brush,PL.knock,PL.crunch);sc_.note(R,dt);gl_.note(sc_,R,dt);
   bool f=k*dt>=d.fp0&&k*dt<d.fp1;if(f!=fp){fp=f;C.chase=!fp;C.reset();L.first=true;}float ls=R.mode==GRIND&&!fp?(dot(gd.lines[R.gl].out,V{cosf(R.head*deg),0,sinf(R.head*deg)})>=0?-24.f:24.f):0;side+=(ls-side)*(1-expf(-dt*2.2f));C.look=side;
   L.actor(R,gd,dt,!C.chase,k==0||L.first);PL.step(gd,R,dt,true,pput);F cam=C.get(R,gd,dt,fov,L.fov,L.useSkin?&L.rd.eye:nullptr);if(L.first)for(int q=0;q<12;q++)L.draw(cam,false);L.draw(cam,false);if(k>5)ms.push_back(L.ms);memcpy(fb.data(),L.pix(),size_t(w)*h*4);hd_.begin(fb.data(),w,h,false);hd_.skate(sc_,gl_,R,dt);snd.fill(a.data(),800);fwrite(a.data(),4,1600,af);fwrite(fb.data(),4,size_t(w)*h,vf);if(k%600==0)fprintf(stderr,"%3zu 秒 (%.1f, %.1f)\n",k/60,R.p.x,R.p.z);}
  fclose(af);pclose(vf);snprintf(c,600,"ffmpeg -v error -y -i '%s' -f f32le -ar 48000 -ac 2 -i '%s' -c:v copy -c:a aac -b:a 192k -shortest -movflags +faststart '%s' && rm '%s' '%s'",tmp.c_str(),wav.c_str(),demo.c_str(),tmp.c_str(),wav.c_str());if(system(c))throw runtime_error("封裝失敗");sort(ms.begin(),ms.end());fprintf(stderr,"%.0f 秒、總分 %.0f、挑戰 %d 個；每格中位 %.1f ms，p95 %.1f ms\n",d.rec.size()*Demo::DT,sc_.total,gl_.count(),ms[ms.size()/2],ms[ms.size()*95/100]);return 0;}
 if(!ride.empty()){ // 自動滑一趟並錄成影片（每格 1/60 秒，聲音由同一份狀態合成）
  signal(SIGPIPE,SIG_IGN);string tmp=ride+".tmp.mp4",wav=ride+".tmp.f32";char c[600];snprintf(c,600,"ffmpeg -v error -y -f rawvideo -pix_fmt rgba -s %dx%d -r 60 -i - -c:v libx264 -crf 21 -preset fast -pix_fmt yuv420p -vf scale=out_color_matrix=bt709 -colorspace bt709 -color_primaries bt709 -color_trc bt709 '%s'",w,h,tmp.c_str());
  FILE*vf=popen(c,"w"),*af=fopen(wav.c_str(),"wb");if(!vf||!af)throw runtime_error("無法寫影片");Pilot pl;{auto w=gd.skateLine(pS,pN);if(w.size()<9)throw runtime_error("找不到可滑的路線");for(size_t i=0;i<w.size();i++)if(i*.5f>=r0&&i*.5f<=r1)pl.way.push_back(w[i]);if(pl.way.size()<9)throw runtime_error("--from／--to 範圍太短");}
  {auto&w=pl.way;R.place(gd,{w[0][0],0,w[0][1]},atan2f(w[3][0]-w[0][0],-(w[3][1]-w[0][1]))/deg);}C.reset();vector<float> a(1600);vector<double> ms;int hits=0,last=0;float vmax=0,jz=0;const float dt=1/60.f;
  for(int k=0;k<60*300;k++){float st=0;bool pu=false,br=false,jp=false;if(k>70)pl.drive(R,st,pu,br);jp=k>200&&!R.air&&R.v>3.2f&&fabsf(st)<.12f&&R.travel-jz>38;if(jp)jz=R.travel;
   bool any=false;for(int q=0;q<2;q++){R.evs.clear();R.step(gd,dt/2,st,pu,br,jp&&!q);hits+=R.evHit;any|=R.evHit;snd.note(R);}vmax=max(vmax,R.v);if(any)fprintf(stderr,"  撞到 (%.1f, %.1f)\n",R.p.x,R.p.z);
   bool ch=chase0?true:int(R.travel/55)&1;if(ch!=C.chase&&k-last>240){C.chase=ch;C.reset();L.first=true;last=k;}if(!C.chase&&R.travel<8){float t=sat((k*dt-.5f)/1.3f);C.pitch=ler(-58.f,RideCam::FPP,t*t*(3-2*t));}
   L.actor(R,gd,dt,!C.chase,k==0||L.first);PL.step(gd,R,dt,true,pput);F cam=C.get(R,gd,dt,fov,L.fov,L.useSkin?&L.rd.eye:nullptr);L.draw(cam,false);if(k==0)for(int q=0;q<20;q++)L.draw(cam,false);if(k>5)ms.push_back(L.ms);snd.fill(a.data(),800);fwrite(a.data(),4,1600,af);fwrite(L.pix(),4,size_t(w)*h,vf);
   if(k%300==0)fprintf(stderr,"%3d 秒 (%.1f, %.1f) %.1f m/s%s\n",k/60,R.p.x,R.p.z,R.v,C.chase?" 跟拍":"");if(pl.done&&k-last>30)break;if(!pl.done&&k>200&&k%600==0&&fabsf(R.v)<.05f)break;}
  fclose(af);pclose(vf);snprintf(c,600,"ffmpeg -v error -y -i '%s' -f f32le -ar 48000 -ac 2 -i '%s' -c:v copy -c:a aac -b:a 192k -shortest -movflags +faststart '%s' && rm '%s' '%s'",tmp.c_str(),wav.c_str(),ride.c_str(),tmp.c_str(),wav.c_str());if(system(c))throw runtime_error("封裝失敗");
  sort(ms.begin(),ms.end());fprintf(stderr,"撞牆 %d 次、最高 %.1f m/s、滑了 %.0f m；中位 %.1f ms，p95 %.1f ms\n",hits,vmax,R.travel,ms[ms.size()/2],ms[ms.size()*95/100]);return 0;}
 // ── 視窗 ──
 Display* D=XOpenDisplay(nullptr);if(!D)throw runtime_error("開不了 X11 視窗");int sc=DefaultScreen(D);
 Window W=XCreateSimpleWindow(D,RootWindow(D,sc),0,0,w,h,0,0,0);XStoreName(D,W,"Moon walk");XSizeHints sh{};sh.flags=PMinSize|PMaxSize;sh.min_width=sh.max_width=w;sh.min_height=sh.max_height=h;XSetWMNormalHints(D,W,&sh);
 Atom del=XInternAtom(D,"WM_DELETE_WINDOW",0);XSetWMProtocols(D,W,&del,1);XSelectInput(D,W,KeyPressMask|KeyReleaseMask|ButtonPressMask|ButtonReleaseMask|PointerMotionMask|FocusChangeMask|StructureNotifyMask);XMapWindow(D,W);
 XShmSegmentInfo si{};XImage* im=XShmCreateImage(D,DefaultVisual(D,sc),DefaultDepth(D,sc),ZPixmap,nullptr,&si,w,h);if(!im||im->bits_per_pixel!=32)throw runtime_error("需要 32 位元色彩的 XShm");si.shmid=shmget(IPC_PRIVATE,size_t(im->bytes_per_line)*h,IPC_CREAT|0600);si.shmaddr=im->data=(char*)shmat(si.shmid,nullptr,0);XShmAttach(D,&si);XSync(D,0);shmctl(si.shmid,IPC_RMID,nullptr);
 GC gc=XCreateGC(D,W,0,nullptr);Pixmap bm=XCreatePixmap(D,W,1,1,1);XColor bk{};Cursor none=XCreatePixmapCursor(D,bm,bm,&bk,&bk,0,0);Bool rep;XkbSetDetectableAutoRepeat(D,True,&rep);
 bool look_=false,drag=false,focus=true,quit=false,skip=false;int mx=0,my=0,still=0;std::array<bool,256> key{};float bob=0,shown=0;int nshot=0;V vel{};
 auto lock=[&](bool on){if(on==look_)return;look_=on;if(on){XDefineCursor(D,W,none);XGrabPointer(D,W,True,PointerMotionMask|ButtonPressMask|ButtonReleaseMask,GrabModeAsync,GrabModeAsync,W,none,CurrentTime);XWarpPointer(D,None,W,0,0,0,0,w/2,h/2);skip=true;}else{XUngrabPointer(D,CurrentTime);XUndefineCursor(D,W);}};
  bool sk=false;float intro=9;bool rmb=false;Score SC;Goals GL;GL.load("save/goals.txt");Hud HD;bool dirty=false;bool props=true;auto props_=[&](bool on){if(on!=PL.shown){PL.show(gd,on);PL.place(pput);L.first=true;}};auto mount=[&](V p,float yaw){props_(props);R.place(gd,p,yaw);SC.reset();GL.pend.clear();C.reset();L.actor(R,gd,1/60.f,!C.chase,true);sk=true;L.first=true;};
 auto dismount=[&]{sk=false;props_(false);R.v=0;R.lean=0;R.yawRate=0;R.pushT=0;if(R.mode!=ROLL)R.place(gd,R.p,R.head);L.actor(R,gd,1/60.f,true,true);L.hideRider();V r{cosf(R.head*deg),0,sinf(R.head*deg)};V p=gd.nearest(R.p+r*.45f);e.p={p.x,gd.height(p.x,p.z)+EYE,p.z};e.yaw=C.hd+C.look;e.pitch=-6;L.fov=fov;L.first=true;vel={};snd.quiet();};
 array<float,3> st0{st[START].x,st[START].z,st[START].yaw};int spot=START;place(st[START]);if(skate){mount({st[START].x,0,st[START].z},st[START].yaw);if(!C.chase)intro=0;}auto jumpTo=[&](int n){spot=n;S q=st[n];intro=9;st0={q.x,q.z,q.yaw};if(sk)mount({q.x,0,q.z},q.yaw);else place(q);L.first=true;cerr<<"→ "<<SPOTS[n].name<<"\n";};signal(SIGPIPE,SIG_IGN);if(!mute)snd.start();double lt=now(),ft=lt;int fc=0;
 cerr<<"B 上／下滑板。滑板上：W 蹬地、S 煞車（停住後再按是倒退）、A D 轉彎、空白鍵跳、H 操作表、U 隱藏畫面文字、C 切換第一人稱／跟拍、F 視線回正、M 靜音、- = 調音量\n";cerr<<"WASD 走路、Shift 快走、滑鼠看四周（點一下視窗鎖定滑鼠）、方向鍵也能轉頭、1–9 換位置、Tab／Shift+Tab 依序往北／往南跳到下一個地標、P 截圖、Esc 離開\n";
 while(!quit){
  float dx=0,dy=0;while(XPending(D)){XEvent ev;XNextEvent(D,&ev);
   if(ev.type==ClientMessage&&(Atom)ev.xclient.data.l[0]==del)quit=true;
   else if(ev.type==FocusOut&&ev.xfocus.mode==NotifyNormal){focus=false;key.fill(false);lock(false);}else if(ev.type==FocusIn)focus=true;
   else if(ev.type==ButtonPress){if(ev.xbutton.button==1)lock(true);else if(ev.xbutton.button==3){rmb=true;drag=!sk;mx=ev.xbutton.x;my=ev.xbutton.y;}}else if(ev.type==ButtonRelease){if(ev.xbutton.button==3)drag=rmb=false;}
   else if(ev.type==MotionNotify){int x=ev.xmotion.x,y=ev.xmotion.y;if(look_){if(x==w/2&&y==h/2){mx=x;my=y;skip=false;}else if(!skip){dx+=x-mx;dy+=y-my;}mx=x;my=y;}else if(drag){dx+=x-mx;dy+=y-my;mx=x;my=y;}}
   else if(ev.type==KeyPress||ev.type==KeyRelease){bool dn=ev.type==KeyPress;KeySym ks=XLookupKeysym(&ev.xkey,0);bool was=key[ev.xkey.keycode&255];key[ev.xkey.keycode&255]=dn;if(dn&&!was){if(ks==XK_Escape)quit=true;else if(ks>=XK_1&&ks<=XK_9){jumpTo(KEYS[ks-XK_1]);still=0;}else if(ks==XK_Tab||ks==XK_ISO_Left_Tab||ks==XK_bracketright||ks==XK_bracketleft){bool back=ks==XK_bracketleft||(ks!=XK_bracketright&&(ev.xkey.state&ShiftMask));jumpTo((spot+(back?NSPOT-1:1))%NSPOT);still=0;}else if(ks==XK_b){if(sk)dismount();else{mount(e.p,e.yaw);intro=C.chase?9:0;}still=0;}else if(ks==XK_c&&sk){C.chase=!C.chase;C.reset();intro=9;L.first=true;still=0;}else if(ks==XK_f&&sk){C.look=0;C.pitch=C.chase?RideCam::CP:RideCam::FPP;still=0;}else if(ks==XK_x&&sk){R.goofy=!R.goofy;}else if(ks==XK_r&&sk){if(ev.xkey.state&ShiftMask){V q=R.mode==ROLL?R.p:R.safe;st0={q.x,q.z,R.head};}else{mount({st0[0],0,st0[1]},st0[2]);intro=9;}still=0;}else if(ks==XK_t&&sk){props=!props;props_(props);if(R.mode==ROLL&&!gd.free(R.p.x,R.p.z)){V q=gd.nearest(R.p);R.p.x=q.x;R.p.z=q.z;}still=0;}else if(ks==XK_h){HD.help=!HD.help;HD.tip=9;dirty=true;still=0;}else if(ks==XK_u){HD.on=!HD.on;dirty=true;still=0;}else if(ks==XK_m)snd.on=!snd.on;else if(ks==XK_minus||ks==XK_KP_Subtract)snd.gain=max(.03f,snd.gain*.75f);else if(ks==XK_equal||ks==XK_KP_Add)snd.gain=min(1.f,snd.gain/.75f);else if(ks==XK_p){vector<u32> c(w*h);for(int i=0;i<w*h;i++){u32 q=L.pix()[i];c[i]=(q&0xff00)|(q>>16&255)|(q&255)<<16;}filesystem::create_directories("out/walk");char b[99];snprintf(b,99,"out/walk/shot_%ld_%d.png",long(time(nullptr)),nshot++);png(b,w,h,c.data());cerr<<b<<"\n";}}}}
  if(look_&&(abs(mx-w/2)>w/5||abs(my-h/2)>h/5)){XWarpPointer(D,None,W,0,0,0,0,w/2,h/2);skip=true;}
  double tn=now();float dt=min(.05,tn-lt);lt=tn;auto K=[&](KeySym s){return key[XKeysymToKeycode(D,s)&255];};
  dx=clamp(dx,-250.f,250.f);dy=clamp(dy,-250.f,250.f);F cam;bool moved;
  if(sk){
   float tx=dx*.10f+(K(XK_Right)-K(XK_Left))*80*dt,ty=-dy*.10f+(R.man?0:(K(XK_Up)-K(XK_Down))*55*dt);C.look+=tx;C.pitch=clamp(C.pitch+ty,C.chase?-40.f:-80.f,C.chase?25.f:80.f);if(tx||ty)intro=9;
   if(intro<1.9f){intro+=dt;float t=sat((intro-.4f)/1.4f);C.pitch=ler(-58.f,RideCam::FPP,t*t*(3-2*t));}   // 上板時先看一眼腳下的板子
   V op=R.p;float fv0=L.fov,oh=R.head,ol=R.lean;R.evs.clear();In in;if(focus){in.steer=float(K(XK_d)-K(XK_a));in.push=K(XK_w);in.brake=K(XK_s);in.jump=K(XK_space);in.q=K(XK_q);in.e=K(XK_e);in.grab=K(XK_g)||rmb;in.up=float(K(XK_Up)-K(XK_Down));}R.tick(gd,dt,in);snd.note(R);snd.extra(PL.brush,PL.knock,PL.crunch);SC.note(R,dt);GL.note(SC,R,dt);
   L.actor(R,gd,dt,!C.chase);PL.step(gd,R,dt,true,pput);cam=C.get(R,gd,dt,fov,L.fov,L.useSkin?&L.rd.eye:nullptr);moved=len(R.p-op)>1e-6f||R.head!=oh||R.lean!=ol||tx||ty||intro<1.9f||fabsf(C.roll)>1e-4f||fabsf(L.fov-fv0)>.002f||L.useSkin;
  }else{PL.step(gd,R,dt,false,pput);
   e.yaw+=dx*.10f+(K(XK_Right)-K(XK_Left))*80*dt;e.pitch=clamp(e.pitch-dy*.10f+(K(XK_Up)-K(XK_Down))*55*dt,-80.f,80.f);
   float a=e.yaw*deg;V fw{sinf(a),0,-cosf(a)},rt{cosf(a),0,sinf(a)},want=fw*float(K(XK_w)-K(XK_s))+rt*float(K(XK_d)-K(XK_a));if(len(want)>0)want=norm(want)*(K(XK_Shift_L)||K(XK_Shift_R)?3.2f:1.35f);
   vel=ler(vel,want,1-expf(-dt*9));if(len(vel)<.02f&&len(want)==0)vel={};V b4=e.p;walkMove(gd,e.p,vel*dt);float mv=len(V{e.p.x-b4.x,0,e.p.z-b4.z});bob+=mv*4.6f;
   float ty=gd.height(e.p.x,e.p.z)+EYE;e.p.y=fabsf(ty-e.p.y)<.0005f?ty:ler(e.p.y,ty,1-expf(-dt*12));Eye c=e;if(mv>0)shown=min(1.f,shown+dt*4);else shown=max(0.f,shown-dt*4);c.p.y+=sinf(bob)*.012f*shown;
   cam=c.f();moved=mv>0||dx||dy||shown>0||e.p.y!=ty||K(XK_Left)||K(XK_Right)||K(XK_Up)||K(XK_Down);}
  still=moved?0:still+1;
  if(still>900||!focus){this_thread::sleep_for(chrono::milliseconds(focus?16:60));if(still%30&&!dirty)continue;} // 已收斂或沒有焦點：讓出顯示卡
  L.draw(cam,true);memcpy(im->data,L.pix(),size_t(w)*h*4);HD.begin((u32*)im->data,w,h,true);if(sk)HD.skate(SC,GL,R,dt);else HD.walk(dt);dirty=false;XShmPutImage(D,W,gc,im,0,0,0,0,w,h,False);XSync(D,False);
  double left=1/60.-(now()-tn);if(left>0)this_thread::sleep_for(chrono::duration<double>(left));
  if(++fc;now()-ft>1){char sp[40]="";if(sk)snprintf(sp,40,"  %.0f km/h",fabsf(R.v)*3.6f);char b[160];snprintf(b,160,"%s  %d fps  (%.1f, %.1f)%s",sk?"Moon skate":"Moon walk",int(fc/(now()-ft)+.5),sk?R.p.x:e.p.x,sk?R.p.z:e.p.z,sp);XStoreName(D,W,b);fc=0;ft=now();}
 }
 lock(false);XShmDetach(D,&si);XDestroyWindow(D,W);XCloseDisplay(D);shmdt(si.shmaddr);
}catch(const exception& e){cerr<<"walk: "<<e.what()<<endl;return 1;}
