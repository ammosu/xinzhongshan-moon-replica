// 走路版：與影片版同一個場景的即時光線追蹤（X11 視窗；--shot／--bench 為無頭驗證）
#include "geo.hpp"
#include "art.hpp"
#include "png.hpp"
#include "sky.hpp"
#include "scene.hpp"
#include "vk.hpp"
#include "view.hpp"
#include "collide.hpp"
#include <atomic>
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
struct Live{GPU gpu;F bd[3],bf,bq;bool bOn=false,bMove=false,bNew=true;float bSpeed=0;V wb{1,1,1};int w,h,spp;float fov=68,g=.55f;u32 frame=0;int side=0,rest=0;bool first=true;F last;float lf=0;double ms=0;
 Live(int w,int h,int spp):w(w),h(h),spp(spp){gpu.live=true;gpu.ndyn=3;gpu.init(w,h);auto L=look();wb=L[34].v;memcpy(gpu.ctl.ptr,L.data(),L.size()*16);((V4*)gpu.ctl.ptr)[22]=V4{{0,0,1},0};}
 void board(const Ride&r,const Walkable&g){F f=r.board(g);bool mv=bNew||len(f.o-bf.o)>1e-6f||dot(f.x,bf.x)<1-1e-9f||dot(f.y,bf.y)<1-1e-9f||r.lean!=bLean;bq=bNew?f:bf;bf=f;bLean=r.lean;r.parts(g,bd);bMove=mv;bSpeed=fabsf(r.v);bNew=false;bOn=true;}float bLean=0;
 u32* pix(){return (u32*)gpu.result.ptr;}
 void draw(F c,bool bgr){
  float fl=h*.5f/tanf(fov*.5f*deg);struct{V4 e,r,u,b;int i[4];} q;bool still=!first&&!bMove&&len(c.o-last.o)<1e-5f&&dot(c.z,last.z)>1-1e-7f&&fl==lf;if(first){last=c;lf=fl;}
  rest=still?min(rest+1,4000):0;q.e={last.o,lf};q.r={last.x,0};q.u={last.y,0};q.b={last.z,0};side^=1;q.i[0]=side;q.i[1]=still;q.i[2]=first;q.i[3]=rest;memcpy(gpu.cam2.ptr,&q,sizeof q);{V4 b[8]={{bf.o,bOn&&bMove?1.f:0.f},{bf.x,.10f+bSpeed*.085f},{bf.y,0},{bf.z,0},{bq.o,0},{bq.x,0},{bq.y,0},{bq.z,0}};memcpy((char*)gpu.cam2.ptr+sizeof q,b,sizeof b);}
  Push pc{{c.o,fl},{c.x,g*wb.x},{c.y,g*wb.y},{c.z,g*wb.z},{},{},w,h,0,int(++frame),0,spp,0,bgr?3:1,{{.9f,.02f,1.05f},0}};double t=now();
  gpu.begin();if(bMove){gpu.moveInst(bd);bMove=false;}for(int y=0;y<h;y+=96){pc.y0=y;gpu.record(0,pc,min(96,h-y));}pc.y0=0;auto P=[&](int i,int p){pc.pass=p;gpu.record(i,pc,h);};
  P(2,0);for(int p:{0,1,9,10,2})P(1,p);P(2,3);P(2,1);P(2,2);for(int p=3;p<9;p++)P(1,p);gpu.submit();ms=(now()-t)*1000;first=false;last=c;lf=fl;meter();}
 void meter(){ // 自動曝光：下半部權重較高，慢慢調
  double s=0,n=0;auto*p=pix();for(int y=h/16;y<h;y+=h/45)for(int x=w/32;x<w;x+=w/64){u32 c=p[y*w+x];float l=(((c>>8)&255)*.6f+(c&255)*.2f+((c>>16)&255)*.2f)/255,k=y<h/3?.35f:1;s+=k*l;n+=k;}
  float m=s/n,t=clamp(g*powf(.47f/max(.05f,m),1.5f),.42f,4.5f);if(fabsf(logf(t/g))>.03f)g*=expf(logf(t/g)*.05f);}
};
int main(int argc,char**argv)try{
 int w=1280,h=720,spp=2;bool bench=false;string shot,map;float fov=68;int hold=160,trail=0;bool skate=false,mute=false,chase0=false;string ride;struct S{float x,z,yaw,pitch;};vector<S> shots;
 for(int i=1;i<argc;i++){string a=argv[i];auto next=[&]()->string{if(++i>=argc)throw runtime_error("缺少參數");return argv[i];};
  if(a=="--size"){if(sscanf(next().c_str(),"%dx%d",&w,&h)!=2)throw runtime_error("--size 寬x高");w=w/4*4;}else if(a=="--spp")spp=clamp(stoi(next()),1,8);else if(a=="--bench")bench=true;else if(a=="--hold")hold=stoi(next());else if(a=="--map")map=next();else if(a=="--trail")trail=stoi(next());else if(a=="--skate")skate=true;else if(a=="--chase")chase0=true;else if(a=="--mute")mute=true;else if(a=="--ride")ride=next();else if(a=="--fov")fov=stof(next());
  else if(a=="--shot"){shot=next();stringstream q(next());S s;while(q>>s.x>>s.z>>s.yaw>>s.pitch)shots.push_back(s);}
  else{cerr<<"walk [--size 1280x720] [--spp 2] [--fov 68] [--skate] [--chase] [--mute] | --ride 影片.mp4 | --shot 檔名%d.png \"x z 方位 仰角 …\" [--hold 格數] | --bench | --map 檔.png\n";return 1;}}
 double t=now();WALK=true;buildSky();scene();Walkable gd;gd.build();cerr<<"場景 "<<now()-t<<" 秒\n";if(!map.empty()){gd.dump(map);if(shots.empty()&&!bench)return 0;}
 {SkateModel m=skateModel();for(int i=0;i<3;i++)insts.push_back({F{{0,-50,0}},i?m.truck:m.deck,1});}Live L(w,h,spp);L.fov=fov;vector<Part>().swap(parts);Eye e;const float EYE=1.60f;auto place=[&](S s){V p=gd.nearest({s.x,0,s.z});e.p={p.x,gd.height(p.x,p.z)+EYE,p.z};e.yaw=s.yaw;e.pitch=s.pitch;};
 if(!shots.empty()){int i=0;for(auto s:shots){place(s);if(hypotf(e.p.x-s.x,e.p.z-s.z)>.01f)cerr<<"  ("<<s.x<<", "<<s.z<<") 站不住，移到 ("<<e.p.x<<", "<<e.p.z<<")\n";L.first=true;for(int k=trail;k>0;k--){Eye q=e;float a=(e.yaw-.35f*k)*deg;q.yaw=e.yaw-.35f*k;q.p=e.p-V{sinf(a),0,-cosf(a)}*(1.35f/60*k);q.p.y=e.p.y;L.draw(q.f(),false);}for(int k=0;k<hold;k++)L.draw(e.f(),false);char b[300];snprintf(b,300,shot.c_str(),i++);png(b,w,h,L.pix());cerr<<b<<" 增益 "<<L.g<<" "<<L.ms<<" ms\n";}if(!bench)return 0;}
 vector<S> st;for(int n:{0,170,-1,520,-2,960,1130,-3,-4}){if(n<0){st.push_back(n==-1?S{-.6f,-6.5f,176,-2}:n==-2?S{-8.5f,-27.5f,160,-1}:n==-3?S{5.4f,21.5f,342,-2}:S{5.6f,19.5f,186,1});continue;}auto&c=cams()[n].f;V d=-c.z;st.push_back({c.o.x,c.o.z,atan2f(d.x,-d.z)/deg,clamp(asinf(d.y)/deg,-12.f,8.f)});}   // 1–9：影片中的五個位置，加上 3、5、9 三個回頭往南看的角度與 8 南側坡道頂
 if(bench){ // 沿影片路線走並慢慢轉頭：量每格毫秒，另存走動中的畫面
  filesystem::create_directories("out/walk");vector<double> all;int id=0;
  for(size_t s=0;s<st.size();s++){place(st[s]);e.pitch=-3;L.first=true;vector<double> m;V o=e.p;float walked=0;for(int k=0;k<150;k++){float a=e.yaw*deg;V b=e.p;walkMove(gd,e.p,V{sinf(a),0,-cosf(a)}*(1.35f/60));walked+=len(V{e.p.x-b.x,0,e.p.z-b.z});e.p.y=gd.height(e.p.x,e.p.z)+EYE;if(k>=75)e.yaw+=1.2f;L.draw(e.f(),false);if(k>5)m.push_back(L.ms);if(k==74||k==149){char c[99];snprintf(c,99,"out/walk/bench%d.png",id++);png(c,w,h,L.pix());}}
   all.insert(all.end(),m.begin(),m.end());sort(m.begin(),m.end());fprintf(stderr,"  位置 %zu：走了 %.1f m，中位 %.1f ms，p95 %.1f ms\n",s+1,walked,m[m.size()/2],m[m.size()*95/100]);}
  sort(all.begin(),all.end());double md=all[all.size()/2],p=all[all.size()*95/100];fprintf(stderr,"%dx%d spp %d：中位 %.1f ms（%.0f fps），p95 %.1f ms（%.0f fps）\n",w,h,spp,md,1000/md,p,1000/p);return 0;}
 Ride R;RideCam C;C.chase=chase0;Sound snd;
 if(!ride.empty()){ // 自動滑一趟並錄成影片（每格 1/60 秒，聲音由同一份狀態合成）
  signal(SIGPIPE,SIG_IGN);string tmp=ride+".tmp.mp4",wav=ride+".tmp.f32";char c[600];snprintf(c,600,"ffmpeg -v error -y -f rawvideo -pix_fmt rgba -s %dx%d -r 60 -i - -c:v libx264 -crf 21 -preset fast -pix_fmt yuv420p -vf scale=out_color_matrix=bt709 -colorspace bt709 -color_primaries bt709 -color_trc bt709 '%s'",w,h,tmp.c_str());
  FILE*vf=popen(c,"w"),*af=fopen(wav.c_str(),"wb");if(!vf||!af)throw runtime_error("無法寫影片");Pilot pl;R.place(gd,{pl.way[0][0],0,pl.way[0][1]},180);C.reset();vector<float> a(1600);vector<double> ms;int hits=0,done=0;float vmax=0;const float dt=1/60.f;
  for(int k=0;k<60*45;k++){float st=0;bool pu=false,br=false,jp=false;if(k>70)pl.drive(R,st,pu,br);jp=k>70&&!R.air&&fabsf(R.p.z+6)<.06f&&R.v>1;R.step(gd,dt,st,pu,br,jp);hits+=R.evHit;vmax=max(vmax,R.v);
   bool ch=chase0?true:(R.p.z>-13.5f);if(ch!=C.chase){C.chase=ch;C.reset();L.first=true;}if(!C.chase){float t=sat((k*dt-.5f)/1.3f);C.pitch=ler(-58.f,-11.f,t*t*(3-2*t));}
   L.board(R,gd);F cam=C.get(R,gd,dt,fov,L.fov);L.draw(cam,false);if(k==0)for(int q=0;q<20;q++)L.draw(cam,false);if(k>5)ms.push_back(L.ms);snd.note(R);snd.fill(a.data(),800);fwrite(a.data(),4,1600,af);fwrite(L.pix(),4,size_t(w)*h,vf);
   if(k%60==0)fprintf(stderr,"%2d 秒 (%.1f, %.1f) %.1f m/s%s\n",k/60,R.p.x,R.p.z,R.v,C.chase?" 跟拍":"");if(R.p.z>19&&R.v<.05f&&++done>50)break;}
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
  bool sk=false,jump=false;float intro=9;auto mount=[&](V p,float yaw){R.place(gd,p,yaw);C.reset();L.bNew=true;L.board(R,gd);sk=true;L.first=true;};
 auto dismount=[&]{sk=false;R.v=0;R.lean=0;R.yawRate=0;R.pushT=0;if(R.air){R.air=false;R.p.y=gd.height(R.p.x,R.p.z);}L.board(R,gd);V r{cosf(R.head*deg),0,sinf(R.head*deg)};V p=gd.nearest(R.p+r*.45f);e.p={p.x,gd.height(p.x,p.z)+EYE,p.z};e.yaw=C.hd+C.look;e.pitch=-6;L.fov=fov;L.first=true;vel={};snd.quiet();};
 place(st[0]);if(skate){place(st[6]);mount({-8.6f,0,-44},180);if(!C.chase)intro=0;}signal(SIGPIPE,SIG_IGN);if(!mute)snd.start();double lt=now(),ft=lt;int fc=0;
 cerr<<"B 上／下滑板。滑板上：W 蹬地、S 煞車（停住後再按是倒退）、A D 轉彎、空白鍵跳、C 切換第一人稱／跟拍、F 視線回正、M 靜音、- = 調音量\n";cerr<<"WASD 走路、Shift 快走、滑鼠看四周（點一下視窗鎖定滑鼠）、方向鍵也能轉頭、1–9 換位置、P 截圖、Esc 離開\n";
 while(!quit){
  float dx=0,dy=0;while(XPending(D)){XEvent ev;XNextEvent(D,&ev);
   if(ev.type==ClientMessage&&(Atom)ev.xclient.data.l[0]==del)quit=true;
   else if(ev.type==FocusOut&&ev.xfocus.mode==NotifyNormal){focus=false;key.fill(false);lock(false);}else if(ev.type==FocusIn)focus=true;
   else if(ev.type==ButtonPress){if(ev.xbutton.button==1)lock(true);else if(ev.xbutton.button==3){drag=true;mx=ev.xbutton.x;my=ev.xbutton.y;}}else if(ev.type==ButtonRelease){if(ev.xbutton.button==3)drag=false;}
   else if(ev.type==MotionNotify){int x=ev.xmotion.x,y=ev.xmotion.y;if(look_){if(x==w/2&&y==h/2){mx=x;my=y;skip=false;}else if(!skip){dx+=x-mx;dy+=y-my;}mx=x;my=y;}else if(drag){dx+=x-mx;dy+=y-my;mx=x;my=y;}}
   else if(ev.type==KeyPress||ev.type==KeyRelease){bool dn=ev.type==KeyPress;KeySym ks=XLookupKeysym(&ev.xkey,0);bool was=key[ev.xkey.keycode&255];key[ev.xkey.keycode&255]=dn;if(dn&&!was){if(ks==XK_Escape)quit=true;else if(ks>=XK_1&&ks<=XK_9){S q=st[ks-XK_1];intro=9;if(sk)mount({q.x,0,q.z},q.yaw);else place(q);L.first=true;still=0;}else if(ks==XK_b){if(sk)dismount();else{mount(e.p,e.yaw);intro=C.chase?9:0;}still=0;}else if(ks==XK_c&&sk){C.chase=!C.chase;C.reset();intro=9;L.first=true;still=0;}else if(ks==XK_f&&sk){C.look=0;C.pitch=C.chase?-9:-11;still=0;}else if(ks==XK_space&&sk)jump=true;else if(ks==XK_m)snd.on=!snd.on;else if(ks==XK_minus||ks==XK_KP_Subtract)snd.gain=max(.03f,snd.gain*.75f);else if(ks==XK_equal||ks==XK_KP_Add)snd.gain=min(1.f,snd.gain/.75f);else if(ks==XK_p){vector<u32> c(w*h);for(int i=0;i<w*h;i++){u32 q=L.pix()[i];c[i]=(q&0xff00)|(q>>16&255)|(q&255)<<16;}filesystem::create_directories("out/walk");char b[99];snprintf(b,99,"out/walk/shot_%ld_%d.png",long(time(nullptr)),nshot++);png(b,w,h,c.data());cerr<<b<<"\n";}}}}
  if(look_&&(abs(mx-w/2)>w/5||abs(my-h/2)>h/5)){XWarpPointer(D,None,W,0,0,0,0,w/2,h/2);skip=true;}
  double tn=now();float dt=min(.05,tn-lt);lt=tn;auto K=[&](KeySym s){return key[XKeysymToKeycode(D,s)&255];};
  dx=clamp(dx,-250.f,250.f);dy=clamp(dy,-250.f,250.f);F cam;bool moved;
  if(sk){
   float tx=dx*.10f+(K(XK_Right)-K(XK_Left))*80*dt,ty=-dy*.10f+(K(XK_Up)-K(XK_Down))*55*dt;C.look+=tx;C.pitch=clamp(C.pitch+ty,C.chase?-40.f:-80.f,C.chase?25.f:80.f);if(tx||ty)intro=9;
   if(intro<1.9f){intro+=dt;float t=sat((intro-.4f)/1.4f);C.pitch=ler(-58.f,-11.f,t*t*(3-2*t));}   // 上板時先看一眼腳下的板子
   V op=R.p;float fv0=L.fov,oh=R.head,ol=R.lean;int n=max(1,int(ceilf(dt/.008f)));for(int i=0;i<n;i++){R.step(gd,dt/n,focus?float(K(XK_d)-K(XK_a)):0,focus&&K(XK_w),focus&&K(XK_s),jump&&!R.air);jump=false;snd.note(R);}if(fabsf(R.lean)<.002f)R.lean=0;
   L.board(R,gd);cam=C.get(R,gd,dt,fov,L.fov);moved=len(R.p-op)>1e-6f||R.head!=oh||R.lean!=ol||tx||ty||intro<1.9f||fabsf(C.roll)>1e-4f||fabsf(L.fov-fv0)>.002f||C.pushDip>1e-4f;
  }else{
   e.yaw+=dx*.10f+(K(XK_Right)-K(XK_Left))*80*dt;e.pitch=clamp(e.pitch-dy*.10f+(K(XK_Up)-K(XK_Down))*55*dt,-80.f,80.f);
   float a=e.yaw*deg;V fw{sinf(a),0,-cosf(a)},rt{cosf(a),0,sinf(a)},want=fw*float(K(XK_w)-K(XK_s))+rt*float(K(XK_d)-K(XK_a));if(len(want)>0)want=norm(want)*(K(XK_Shift_L)||K(XK_Shift_R)?3.2f:1.35f);
   vel=ler(vel,want,1-expf(-dt*9));if(len(vel)<.02f&&len(want)==0)vel={};V b4=e.p;walkMove(gd,e.p,vel*dt);float mv=len(V{e.p.x-b4.x,0,e.p.z-b4.z});bob+=mv*4.6f;
   float ty=gd.height(e.p.x,e.p.z)+EYE;e.p.y=fabsf(ty-e.p.y)<.0005f?ty:ler(e.p.y,ty,1-expf(-dt*12));Eye c=e;if(mv>0)shown=min(1.f,shown+dt*4);else shown=max(0.f,shown-dt*4);c.p.y+=sinf(bob)*.012f*shown;
   cam=c.f();moved=mv>0||dx||dy||shown>0||e.p.y!=ty||K(XK_Left)||K(XK_Right)||K(XK_Up)||K(XK_Down);}
  still=moved?0:still+1;
  if(still>900||!focus){this_thread::sleep_for(chrono::milliseconds(focus?16:60));if(still%30)continue;} // 已收斂或沒有焦點：讓出顯示卡
  L.draw(cam,true);memcpy(im->data,L.pix(),size_t(w)*h*4);XShmPutImage(D,W,gc,im,0,0,0,0,w,h,False);XSync(D,False);
  double left=1/60.-(now()-tn);if(left>0)this_thread::sleep_for(chrono::duration<double>(left));
  if(++fc;now()-ft>1){char sp[40]="";if(sk)snprintf(sp,40,"  %.0f km/h",fabsf(R.v)*3.6f);char b[160];snprintf(b,160,"%s  %d fps  (%.1f, %.1f)%s",sk?"Moon skate":"Moon walk",int(fc/(now()-ft)+.5),sk?R.p.x:e.p.x,sk?R.p.z:e.p.z,sp);XStoreName(D,W,b);fc=0;ft=now();}
 }
 lock(false);XShmDetach(D,&si);XDestroyWindow(D,W);XCloseDisplay(D);shmdt(si.shmaddr);
}catch(const exception& e){cerr<<"walk: "<<e.what()<<endl;return 1;}
