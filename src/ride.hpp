#pragma once
// 滑行與花式物理。固定步長 1/240 秒；head 是行進方向，byaw 是板子（和人）相對行進方向轉了幾度，落地後只會是 0 或 180（倒滑）
// ── 手感數值都在這裡 ──
struct SkateTune{
 float popMin=.26f,popMax=.85f,charge=.40f;            // 起跳高度（公尺）、蓄滿秒數
 float coyote=.10f,buffer=.12f;                        // 滑出邊緣後仍能跳、落地前先按跳
 float spinMax=460,spinAcc=4200,spinAssist=450,assistT=.11f; // 空中轉身（度／秒）；落地前自動補正
 float flipT=.36f,shuvT=.34f,treT=.46f,flipOK=.90f;    // 翻板秒數；轉到幾成以上落地算接到
 float snapR=.35f,snapUp=.24f,snapDn=.11f,snapAng=48,snapV=.9f; // 吸附：水平、上、下公尺；夾角；最低速度
 float landAng=35;                                     // 落地方向容許誤差
 float balK=5.2f,balSteer=10.5f,balNoise=1.15f,balGrow=.10f;   // 平衡：倒下加速、修正力、晃動、隨時間變難
 float lateMan=.09f;                                   // 落地前這麼短才按 Q／E 不再翻板，留給手動平衡（秒）
 float wallRate=230,wallWait=.10f;                      // 頂著牆還按 W：原地轉開的速度（度／秒）、頂多久才開始轉
 float walkV=1.55f,stairV=1.10f,walkTurn=2.3f,stepMax=.34f,dropV=2.2f;   // 下板走路：平地、樓梯速度；轉身（弧度／秒）；跨得過的一階；比 dropV 快就直接衝下樓梯
 float manAng=15,wallT=.62f,wallOut=2.5f,bailT=.95f;
 float frMetal=.55f,frStone=1.15f,frGrass=1.5f;        // 磨金屬、磨水泥、壓到草皮的減速
}TU;
struct In{float steer=0,up=0;bool push=false,brake=false,jump=false,q=false,e=false,grab=false;};
enum Mode{ROLL,AIR,GRIND,WALL,BAIL,FOOT};   // FOOT：遇到樓梯下板，手拿板子走
enum EvT{EV_PUSH,EV_POP,EV_LAND,EV_HIT,EV_FLIP,EV_CATCH,EV_GRIND,EV_GOFF,EV_MAN,EV_MOFF,EV_WALL,EV_BAIL,EV_UP,EV_GRAB,EV_SPIN,EV_RUSTLE,EV_CLEAN,EV_STEP,EV_PICK,EV_PUT};
struct Ev{int t;int a=0;float f=0;};   // a：招式編號或種類
enum Trick{T_KICK,T_HEEL,T_SHUV,T_FSHUV,T_TRE,T_LASER,T_INDY,T_NOSEG,T_TAILG,T_5050,T_BOARD,T_NOSE,T_TAIL,T_NOSEG2,T_FIVEO,T_MAN,T_NMAN,T_WALL,T_OLLIE,T_180,NTRICK};
const char*TRICK[NTRICK]={"Kickflip","Heelflip","Pop Shove-it","Frontside Shove-it","360 Flip","Laser Flip","Indy 抓板","抓板頭","抓板尾","50-50","Boardslide","Noseslide","Tailslide","Nosegrind","5-0","Manual","Nose Manual","貼牆","Ollie","轉身"};
struct Ride{
 static constexpr float G=9.81f,H=1/240.f;
 // 會被內插的姿態
 struct Pose{V p{};float head=0,byaw=0,flip=0,shuv=0,pitch=0,tilt=0,lean=0,off=0,lift=0;V bp{};float byb=0,bmix=0,carry=0;};Pose a{};   // flip 繞長軸、shuv 板子自轉、pitch 抬頭、tilt 側傾、off 板子往外掛；bp 摔倒時板子位置
 V p{};float head=0,v=0,lean=0,vy=0,yawRate=0,bump=0,pushT=0,travel=0,hop=0,shock=0;bool air=false,hold=false;
 bool evPush=false,evPop=false,evLand=false,evHit=false,scrape=false;vector<Ev> evs;
 int mode=ROLL;float byaw=0,omega=0,spun=0;            // spun：這次騰空轉了幾度
 bool pj=false,pq=false,pe=false,jh=false;float hT=0,chg=0,offT=9,bufT=0,bufC=0,qT=9,eT=9,airT=0,popA=9,landA=9,landV=0;bool popped=false,coy=false,elev=false;
 int flipK=-1;float flipP=0,flipD=.36f,shuvBase=0;int pend=-1;float grabP=0;int grabK=-1;bool grabHeld=false;
 int gl=-1,gk=-1,gmat=0;float gs=0,gdir=1,gT=0,bal=0,balV=0,gLock=0,gLen=0;V gOff{};int gLast=-1;float gYaw=0;
 int man=0;float manT=0,manP=0;
 V wn{};float wT=0,wd=0,wLock=0;
 float bt=0;V bv{},by{};float bspin=0;V hv{};
 float gvy=0,seed=0,t=0,slip=0,fr0=0;float hitT=9,blkT=0,turnH=0,turnV=0,turnT=9;int turnS=0;bool turning=false;   // 頂著牆時原地轉開：turnH 目標方向、turnS 轉向
 int fph=0,fTry=0,fBlkN=0;float fT=0,fTurn=0,fStuck=0,fFree=0,fAim=0,noGo=0,fOut=9,fInt=0,fEdge=9,fBlk=0,fStand=0,fWay=0,fGap=9,fs=1;bool onSt=false;   // 下板走路：階段 0 下板 1 走 2 上板；fs：人面向右 1、左 -1
 bool goofy=false,onGrass=false;V safe{},goP{};float safeH=0;
 V fwd()const{return {sinf(head*deg),0,-cosf(head*deg)};}
 void ev(int k,int x=0,float f=0){evs.push_back({k,x,f});}
 void place(const Walkable&g,V q,float yaw){bool go=goofy;*this=Ride{};goofy=go;p=g.nearest({q.x,0,q.z});p.y=g.height(p.x,p.z);head=yaw;safe=p;safeH=yaw;pose(g,H);a.pitch=a.tilt=0;}
 static float wrap(float x){return x-360*roundf(x/360);}
 float airLeft(const Walkable&g)const{float h=max(0.f,p.y-g.top(p.x+fwd().x*v*.2f,p.z+fwd().z*v*.2f,p.y));return (vy+sqrtf(max(0.f,vy*vy+2*G*h)))/G;}
 void pop(float c,float add=0){float h=ler(TU.popMin,TU.popMax,sat(c));vy=sqrtf(2*G*h)+add;air=true;mode=AIR;popped=true;offT=9;airT=0;popA=0;spun=0;omega=0;chg=0;man=0;evPop=true;ev(EV_POP,0,h);if(pend>=0){startFlip(pend);flipD=clamp(min(flipD,2*vy/G*.84f),.24f,.6f);pend=-1;}}
 void startFlip(int k){flipK=k;flipP=0;flipD=(k==T_TRE||k==T_LASER)?TU.treT:(k==T_SHUV||k==T_FSHUV)?TU.shuvT:TU.flipT;ev(EV_FLIP,k);}
 int pickFlip(const In&i,bool q)const{return i.brake?(q?T_SHUV:T_FSHUV):i.push?(q?T_TRE:T_LASER):q?T_KICK:T_HEEL;}
 void leave(float up,bool co){mode=AIR;air=true;vy=up;popped=false;offT=co?0:9;airT=0;spun=0;omega=0;man=0;coy=false;popA=9;}
 void bail(){if(mode==BAIL)return;mode=BAIL;air=false;bt=0;bv=fwd()*(v*.9f)+Y*max(0.f,vy*.3f);hv=fwd()*(v*.62f);by=p;bspin=(fabsf(omega)>40?omega:rndSign()*230);v=0;man=0;gl=-1;flipK=-1;pend=-1;grabK=-1;grabHeld=false;chg=0;shock=1;evHit=true;ev(EV_BAIL);bufT=0;}
 float rndSign()const{return sinf(p.x*17.3f+p.z*9.1f)>0?1.f:-1.f;}
 // 對外：一格畫面 dt 秒，內部切成固定步長；剩餘時間用內插補上
 float acc=0;Pose pa{};
 void tick(const Walkable&g,float dt,const In&in){evPush=evPop=evLand=evHit=false;acc+=dt;while(acc>=H){acc-=H;pa=a;step1(g,in);}}
 void step(const Walkable&g,float dt,float steer,bool push,bool brake,bool jump){In i;i.steer=steer;i.push=push;i.brake=brake;i.jump=jump;tick(g,dt,i);}
 Pose view()const{float k=sat(acc/H);Pose o=a;auto A=[&](float x,float y){return x+wrap(y-x)*k;};o.p=ler(pa.p,a.p,k);o.bp=ler(pa.bp,a.bp,k);o.head=A(pa.head,a.head);o.byaw=A(pa.byaw,a.byaw);o.flip=A(pa.flip,a.flip);o.shuv=A(pa.shuv,a.shuv);o.byb=A(pa.byb,a.byb);o.pitch=ler(pa.pitch,a.pitch,k);o.tilt=ler(pa.tilt,a.tilt,k);o.lean=ler(pa.lean,a.lean,k);o.off=ler(pa.off,a.off,k);o.lift=ler(pa.lift,a.lift,k);o.bmix=ler(pa.bmix,a.bmix,k);o.carry=ler(pa.carry,a.carry,k);if(len(a.p-pa.p)>1)o=a;return o;}
 void step1(const Walkable&g,const In&in){const float dt=H;t+=dt;
  bool press=in.jump&&!pj,rel=!in.jump&&pj,qe=in.q&&!pq,ee=in.e&&!pe;pj=in.jump;pq=in.q;pe=in.e;if(press)hT=0;if(in.jump)hT+=dt;qT=qe?0:qT+dt;eT=ee?0:eT+dt;
  popA+=dt;landA+=dt;hitT+=dt;turnT+=dt;if(mode!=ROLL)turning=false,blkT=turnV=0;bufT=max(0.f,bufT-dt);gLock=max(0.f,gLock-dt);wLock=max(0.f,wLock-dt);shock*=expf(-dt*6);hop*=expf(-dt*7);scrape=false;
  // 保險：按著 W 卻一直沒前進（卡在牆和台階中間之類），下板走開
  if(!in.push||in.brake||in.jump||man||mode==GRIND||mode==WALL||mode==BAIL||hypotf(p.x-goP.x,p.z-goP.z)>.55f)goP=p,noGo=0;else noGo+=dt;if(noGo>1.3f&&mode==ROLL){noGo=0;if(!g.free(p.x,p.z)){V n=g.nearest(p);p.x=n.x;p.z=n.z;}elev=false;startFoot(.5f);fOut=0;}
  if(mode==ROLL)roll(g,in,dt,press,rel,qe,ee);else if(mode==AIR)fly(g,in,dt,press,rel,qe,ee);else if(mode==GRIND)grind(g,in,dt,press,rel,qe,ee);else if(mode==WALL)wall(g,in,dt,press,rel);else if(mode==FOOT)walk(g,in,dt,press);else down(g,dt);
  pose(g,dt);}
 // ── 樓梯：下板，拿著板子走 ──
 float riseAt(const Walkable&g,V u,float s)const{return g.g(p.x+u.x*(s+.06f),p.z+u.z*(s+.06f))-g.g(p.x+u.x*(s-.06f),p.z+u.z*(s-.06f));}
 float edgeDist(const Walkable&g,V u,float a,float b)const{for(float s=a;s<=b;s+=.03f)if(fabsf(riseAt(g,u,s))>.065f)return s;return 9;}
 // 前方 far 公尺內有沒有走得上去（1）或走得下去（-1）的台階；dist 是距離。斜斜擦過、後面是牆的不算
 mutable int why=0;int stepAhead(const Walkable&g,float far,float&dist,float yaw=1e9f,float face=.34f)const{V u=yaw>1e8f?fwd():V{sinf(yaw*deg),0,-cosf(yaw*deg)};why=0;for(float s=.03f;s<=far;s+=.03f){V q=p+u*s;if(!g.free(q.x,q.z)){why=1;return 0;}float e=riseAt(g,u,s);if(fabsf(e)<=.065f)continue;q=p+u*(s+.02f);V n{};for(float c=-.2f;c<.21f;c+=.1f){V w=q+V{-u.z,0,u.x}*c;n=n+V{g.g(w.x+.10f,w.z)-g.g(w.x-.10f,w.z),0,g.g(w.x,w.z+.10f)-g.g(w.x,w.z-.10f)};}if(fabsf(dot(norm(n),u))<face){why=2;return 0;}float h0=g.g(p.x+u.x*(s-.05f),p.z+u.z*(s-.05f)),h1=g.g(p.x+u.x*(s+.11f),p.z+u.z*(s+.11f));if(fabsf(h1-h0)>TU.stepMax){why=3;return 0;}for(float t=.03f;t<.15f;t+=.04f)if(!g.free(p.x+u.x*(s+t),p.z+u.z*(s+t))){why=4;return 0;}dist=s;return e>0?1:-1;}return 0;}
 bool tryFoot(const Walkable&g,const In&in){if(elev&&in.push&&fabsf(v)<.15f&&!in.jump&&!man){fStuck+=H;if(fStuck>.30f){fStuck=0;V n=g.nearest(p);p.x=n.x;p.z=n.z;elev=false;startFoot(.5f);return true;}}else fStuck=0;   // 架在矮物上滑不動：下板走開
  if(!in.push||in.brake||in.jump||in.q||in.e||elev||man||v<-1.3f||chg>0)return false;float d=0;int k=stepAhead(g,.62f+.14f*max(0.f,v),d);if(!k)return false;if(k<0){if(v>=TU.dropV)return false;V u=fwd();float d2=edgeDist(g,u,d+.20f,d+.75f),bk=edgeDist(g,-u,.05f,.5f);if(d2>8&&bk>8)return false;}   // 只有一階的路緣直接滑下去
  startFoot(d);return true;}
 void startFoot(float d){mode=FOOT;fph=0;fT=0;fEdge=d;fBlk=fStand=fWay=fTurn=0;fOut=9;fBlkN=fTry=0;fAim=fInt=head;fPath.clear();onSt=true;turning=false;blkT=turnV=0;pushT=0;scrape=false;hold=false;v=clamp(v,0.f,2.2f);byaw=180*roundf(byaw/180);fs=(goofy?-1:1)*(cosf(byaw*deg)<0?-1.f:1.f);gvy=0;ev(EV_PICK);}
 // 走路被擋住時在附近 4 公尺內找路（前面 1 公尺就沒路的死巷扣分）：可上下台階，挑「往 yaw 方向前進最多、又不繞太遠」的終點；找不到回傳空的
 vector<P2> fPath;size_t fPi=0;
 static vector<P2> detour(const Walkable&g,V p,float yaw){const int R=80,N=2*R+1;vector<float> D(N*N,1e9f);vector<int> pr(N*N,-1);V I{sinf(yaw*deg),0,-cosf(yaw*deg)};int ci=int((p.x-g.X0)/g.C),cj=int((p.z-g.Z0)/g.C);auto id=[&](int x,int y){int i=ci+x,j=cj+y;return i<2||j<2||i>=g.nx-2||j>=g.nz-2?-1:j*g.nx+i;};
  using Q=pair<float,int>;priority_queue<Q,vector<Q>,greater<Q>> q;int s0=R*N+R;D[s0]=0;q.push({0,s0});int best=-1;float bs=.25f;
  while(!q.empty()){auto[d,k]=q.top();q.pop();if(d>D[k])continue;int x=k%N-R,y=k/N-R,m=id(x,y);float pg=(x*I.x+y*I.z)*g.C,sc=pg-.30f*d*g.C;if(sc>bs){float hp=g.H[m];for(float a=.05f;a<1.f;a+=.05f){int z=g.at(p.x+x*g.C+I.x*a,p.z+y*g.C+I.z*a);if(z<0||g.block[z]||fabsf(g.H[z]-hp)>.24f){sc-=1.2f;break;}hp=g.H[z];}if(sc>bs)bs=sc,best=k;}
   const int nb[8][2]={{1,0},{-1,0},{0,1},{0,-1},{1,1},{1,-1},{-1,1},{-1,-1}};for(int n=0;n<8;n++){int a=x+nb[n][0],b=y+nb[n][1];if(abs(a)>R||abs(b)>R||a*a+b*b>R*R)continue;int w=id(a,b);if(w<0||g.block[w]||m<0||fabsf(g.H[w]-g.H[m])>.24f)continue;int e=(b+R)*N+a+R,near=0;for(int z:{2,-2})near+=(g.block[w+z]!=0)+(g.block[w+z*g.nx]!=0);float c=d+(n<4?1.f:1.4142f)*(1+.6f*near);if(c<D[e]){D[e]=c;pr[e]=k;q.push({c,e});}}}
  vector<P2> o;for(int k=best;k>=0;k=pr[k])o.push_back({g.X0+(ci+k%N-R+.5f)*g.C,g.Z0+(cj+k/N-R+.5f)*g.C});reverse(o.begin(),o.end());return o;}
 bool flatHere(const Walkable&g)const{V u=fwd();if(edgeDist(g,u,-.46f,.50f)<8)return false;for(float s=-.38f;s<=.45f;s+=.06f){int k=g.at(p.x+u.x*s,p.z+u.z*s);if(k<0||g.T[k]>12)return false;}return true;}
 void walk(const Walkable&g,const In&in,float dt,bool press){fT+=dt;V u=fwd();float tg=in.push?(onSt?TU.stairV:TU.walkV):in.brake?-.7f:0;
  if(fph==0)tg=min(tg,max(0.f,(fEdge-.36f-max(0.f,v)*.05f)/max(.06f,.30f-fT)));if(fph==0&&fT>.26f)tg=in.push?TU.stairV:0;if(fph==2)tg=min(max(tg,0.f),1.1f);
  float ac=fph==0?16.f:6.f;v+=clamp(tg-v,-ac*dt,ac*dt);yawRate+=((fph==2?0:in.steer*TU.walkTurn*(v<-.05f?-1:1))-yawRate)*(1-expf(-dt*10));head+=yawRate*dt/deg;u=fwd();lean*=1-min(1.f,dt*8);
  bool mv=fabsf(v)>.01f;if(mv){V d=u*(v*dt),q=p;V e=u*copysignf(.08f,v);float h=g.g(p.x+e.x,p.z+e.z)-g.g(p.x-e.x*.4f,p.z-e.z*.4f);if(!fPath.empty()||fabsf(h)<TU.stepMax+.02f)go(g,q,d);float L=hypotf(q.x-p.x,q.z-p.z);p.x=q.x;p.z=q.z;travel+=L;fWay+=L;fOut+=L;fBlk=L<fabsf(v)*dt*.5f?fBlk+dt:0;fFree+=L;if(fFree>.35f)fBlkN=0;float st=onSt?.33f:.62f;if(fWay>st){fWay-=st;ev(EV_STEP);}}
  // 走路能走多遠（會上下台階，遇到牆或太高的落差才停）
  auto cl=[&](float yw,float far){V w{sinf(yw*deg),0,-cosf(yw*deg)};for(float s=.03f;s<=far;s+=.05f){V x=p+w*s;if(!g.free(x.x,x.z))return s;if(fabsf(g.g(x.x+w.x*.04f,x.z+w.z*.04f)-g.g(x.x-w.x*.04f,x.z-w.z*.04f))>TU.stepMax)return s;}return far;};
  // 樓梯方向（周圍地面的平均坡向）：沒按方向鍵時慢慢走正
  if(onSt&&fph<2&&in.push){V n{};for(float a=-.45f;a<.46f;a+=.15f)for(float b=-.45f;b<.46f;b+=.15f){float X=p.x+a,Z=p.z+b;if(!g.free(X,Z))continue;V e{g.g(X+.06f,Z)-g.g(X-.06f,Z),0,g.g(X,Z+.06f)-g.g(X,Z-.06f)};float l=hypotf(e.x,e.z);if(l>.05f&&l<.36f)n=n+e;}if(hypotf(n.x,n.z)>.15f){float e=wrap(atan2f(n.x,-n.z)/deg-head);if(fabsf(e)>90)e=wrap(e+180);fAim=head+e;if(in.steer==0&&fTurn==0&&fPath.empty()&&fabsf(e)<62&&cl(head+e,.30f)>=.30f)head+=clamp(e*3.f,-75.f,75.f)*dt;}else fAim=head;}else fAim=head;
  if(in.steer!=0||!in.push)fPath.clear();if(fBlk==0&&fPath.empty()&&fTurn==0)fInt=onSt?fAim:head;
  if(fBlk>.10f&&in.push&&fph==1&&in.steer==0&&fTry<3){fPath=detour(g,p,fInt);fPi=0;fBlk=0;fTry++;}
  if(!fPath.empty()){while(fPi<fPath.size()&&hypotf(fPath[fPi][0]-p.x,fPath[fPi][1]-p.z)<.17f)fPi++;if(fPi>=fPath.size()){fPath.clear();fTry=0;}else{float e=wrap(atan2f(fPath[fPi][0]-p.x,-(fPath[fPi][1]-p.z))/deg-head);head+=clamp(e*8.f,-260.f,260.f)*dt;v*=1-sat((fabsf(e)-35)/60)*min(1.f,dt*9);}}
  if(fBlk>.10f&&in.push&&fph==1&&fPath.empty()){fTry=0;float to=0,bs=-1e9f;for(float q=-180;q<180;q+=12){if(fabsf(q)<11+24*min(fBlkN,4))continue;float c=cl(head+q,1.f),sc=min(c,.8f)*2.2f-fabsf(q)*.006f-fabsf(wrap(head+q-fAim))*.006f*(fBlkN<3);if(c>.25f&&sc>bs)bs=sc,to=q;}fTurn=to;fBlk=0;fBlkN++;fFree=0;}
  if(fTurn!=0){float q=copysignf(min(fabsf(fTurn),125*dt),fTurn);head+=q;fTurn-=q;if(!in.push||in.steer!=0)fTurn=0;}   // 走路頂到側牆：往最近走得過去的方向轉
  fStand=!in.push&&!in.brake&&fabsf(v)<.08f&&fabsf(yawRate)<.1f?fStand+dt:0;
  float a=0;for(int i=-3;i<=3;i++){float s=i*.1f+v*.085f;a+=g.g(p.x+u.x*s,p.z+u.z*s)/7;}p.y+=(a-p.y)*(1-expf(-dt*12));onSt=edgeDist(g,u,-.34f,.46f)<8;
  if(fph==0&&fT>.58f)fph=1,fT=0;
  else if(fph==1&&fT>.12f&&(in.push||press||fStand>.35f)&&flatHere(g)){bool go_=press||fStand>.35f||(edgeDist(g,u,.45f,1.15f)>8&&cl(head,.8f)>=.8f&&fOut>.5f&&fPath.empty());if(go_)fph=2,fT=0,ev(EV_PUT);}
  else if(fph==2&&fT>=.56f){mode=ROLL;fph=0;fT=0;v=max(v,0.f);yawRate=0;pushT=0;p.y=g.height(p.x,p.z);safe=p;safeH=head;landA=9;hT=0;}}
 float carryNow()const{return mode!=FOOT?0:fph==0?sat((fT-.24f)/.34f):fph==1?1:1-sat(fT/.30f);}
 // ── 地上 ──
 // 朝某方向走多遠會被擋（牆、上不去的階緣），最多量到 far 公尺
 float clearLen(const Walkable&g,float yaw,float far)const{V d{sinf(yaw*deg),0,-cosf(yaw*deg)};auto h=[&](float s){return g.g(p.x+d.x*s,p.z+d.z*s);};for(float s=0;s<=far;s+=.04f){if(s>0&&!g.free(p.x+d.x*s,p.z+d.z*s))return s-.04f;if(h(s+.17f)-h(s+.05f)>.066f)return s;}return far;}   // 階緣的標準跟 roll() 裡擋住滑板的一樣
 // 頂著牆還按著 W：往最近的空曠方向（有按 A／D 就往那邊）原地轉開；回傳 true 時這一步不蹬地
 // 撞到樓梯口的柱子、扶手：繞一下就能上下樓梯的話，下板走過去
 bool stairPast(const Walkable&g){auto w=detour(g,p,head);if(w.size()<12||w.size()>170)return false;int n=0;float a=g.g(p.x,p.z),b=a;for(size_t i=0;i<w.size();i+=2){float h=g.g(w[i][0],w[i][1]);if(fabsf(h-b)>.065f)n++,b=h;else b+=(h-b)*.5f;}float e=g.g(w.back()[0],w.back()[1]);if(n<2||fabsf(e-a)<.2f)return false;float h0=head;startFoot(.5f);fInt=h0;fPath=w;fPi=0;fOut=0;return true;}
 bool wallTurn(const Walkable&g,const In&in,bool push,float dt){
  if(!push||elev||fabsf(v)>.9f){blkT=0;turning=false;turnV=0;return false;}
  int sd=in.steer>.3f?1:in.steer<-.3f?-1:turnT<4?turnS:0;   // 剛轉過又碰到：繼續同一邊，才不會在角落左右來回
  if(!turning){if(clearLen(g,head,.40f)>=.40f){blkT=0;return false;}blkT+=dt;if(blkT<TU.wallWait)return true;if(!sd&&stairPast(g))return true;}
  if(!turning||(sd&&sd!=turnS)){float best=-1;int bs=sd?sd:1;turnH=head+bs*90;for(int a=10;a<=180&&best<1.5f;a+=10)for(int q:{1,-1}){if(sd&&q!=sd)continue;float c=clearLen(g,head+q*a,1.6f),sd_=0;if(c<1.5f&&stepAhead(g,.75f,sd_,head+q*a,.86f))c=1.55f;   // 正對著走得上去的樓梯也算通
   if(c>best+.02f){best=c;bs=q;turnH=head+q*(a+(c>=1.5f&&sd_==0?8:0));}if(best>=1.5f)break;}turnS=bs;turning=true;pushT=0;}
  float left=(turnH-head)*turnS;turnV+=(min(TU.wallRate,left*9+25)-turnV)*(1-expf(-dt*18));if(left<=2){turning=false;blkT=0;turnV=0;turnT=0;return false;}
  head+=turnS*turnV*dt;return true;}
 // 停在牆邊時板頭、板尾不插進牆裡：慢慢往反方向退
 void noseOut(const Walkable&g,float dt){if(elev||man||fabsf(v)>1.2f)return;V f=fwd();auto in_=[&](float s){int k=g.at(p.x+f.x*s,p.z+f.z*s);return k>=0&&g.T[k]>12;};bool a=in_(.40f)||in_(.32f),b=in_(-.40f)||in_(-.32f);if(a==b)return;V q=p;go(g,q,f*((a?-1:1)*.9f*dt));p.x=q.x;p.z=q.z;}
 void roll(const Walkable&g,const In&in,float dt,bool press,bool rel,bool qe,bool ee){
  if(tryFoot(g,in))return;
  auto gh=[&](float x,float z){return elev?g.top(x,z,p.y):g.height(x,z);};auto g1=[&](float x,float z){return elev?g.top(x,z,p.y):g.g(x,z);};
  V f=fwd();float sl=(gh(p.x+f.x*.3f,p.z+f.z*.3f)-gh(p.x-f.x*.3f,p.z-f.z*.3f))/.6f;if(elev&&fabsf(sl)>.2f)sl=0;sl=clamp(sl,-.35f,.35f);float gy0=gh(p.x,p.z);
  {float n=180*roundf(byaw/180);byaw=n+(byaw-n)*expf(-dt*13);}
  float acl=-G*sl/sqrtf(1+sl*sl),fr=.105f+.010f*v*v;onGrass=!elev&&g.grass(p.x,p.z);if(onGrass)fr+=TU.frGrass;                 // 重力沿坡分量；滾動阻力＋風阻
  bool push=in.push&&!man&&!in.jump;if(wallTurn(g,in,push&&!in.brake,dt)){if(mode==FOOT)return;push=false;pushT=0;fr+=2.5f;}
  if(push&&!in.brake&&sl>0)acl+=G*sl*.82f;                         // 按住 W 時幫忙抵掉大半坡度，長坡才上得去
  pushT=max(0.f,pushT-dt);if(push&&pushT<=0&&v<4.3f&&!in.brake){pushT=v<1?.72f:.95f;evPush=true;ev(EV_PUSH);}if(!push&&pushT>0&&in.jump)pushT=0;
  if(pushT>.45f&&v<5)acl+=(v<1?3.1f:2.4f)*(1-max(0.f,v)/6.2f);       // 蹬地的出力段
  bool brake=in.brake&&!man&&!in.jump;
  if(!brake)hold=false;else if(v>.05f)hold=true;
  if(brake&&hold){fr+=2.7f;scrape=v>.4f;}else if(brake)acl-=1.6f*sat((.9f+v)*2);  // 停住後再按住：慢慢往後推
  if(fabsf(v)<.12f&&!push&&!brake&&pushT<=0&&fabsf(acl)<.55f)acl=0,fr=2;   // 緩坡上停住時腳踩著地，不會自己溜走
  float nv=v+acl*dt,d0=fr*dt;v=fabsf(nv)<=d0?0:nv-copysignf(d0,nv);v=clamp(v,-3.f,8.2f);
  float st=in.steer*(man?.22f:1);lean+=(st-lean)*(1-expf(-dt*5.5f));float k=min(.62f,3.6f/max(.01f,v*v)),piv=sat(1-fabsf(v)/.9f)*75*deg; // 轉彎半徑隨速度放大；幾乎不動時抬前輪原地轉
  if(turning)lean*=1-min(1.f,dt*12);yawRate=turning?0:lean*(v*k+piv);head+=yawRate*dt/deg;f=fwd();
  // 手動平衡：按住 Q 抬前輪、E 抬後輪
  if(!man){bool mq=in.q&&(qT<.3f||manT<0)&&!in.jump,me=in.e&&(eT<.3f||manT<0)&&!in.jump;if((mq||me)&&v>1.0f){man=mq?1:-1;manT=0;bal=rndSign()*.06f;balV=0;ev(EV_MAN,mq?T_MAN:T_NMAN);}}
  else{manT+=dt;bool h=man>0?in.q:in.e;balance(-in.up+in.steer,dt,manT,.85f);if(!h||fabsf(bal)>1||v<.5f){ev(EV_MOFF,fabsf(bal)>1,manT);if(fabsf(bal)>1){v*=.6f;shock=.35f;}man=0;manT=0;}}
  // 台階：前方 0.1 公尺內高低差超過 7 公分。往上擋住（擦邊就順著階緣轉），往下就離地落下
  if(fabsf(v)>1e-4f){V u=f*copysignf(1.f,v);float ha=g1(p.x+u.x*.05f,p.z+u.z*.05f),hb=g1(p.x+u.x*.17f,p.z+u.z*.17f);
   if(!elev&&hb-ha>.07f)curb(g,u,dt,ha);
   else if(g1(p.x,p.z)-g1(p.x+u.x*.07f,p.z+u.z*.07f)>.07f&&fabsf(v)>.25f){float y=max(p.y,g1(p.x,p.z));leave(clamp(gvy,0.f,4.f),true);p.y=y;elev=false;}f=fwd();}
  move(g,f*(v*dt),dt);if(evHit&&hitT>.02f){hitT=0;pushT=0;}noseOut(g,dt);
  if(mode==ROLL){float ny=gh(p.x,p.z);if(elev&&p.y-ny>.06f)leave(0,true);else{gvy+=(clamp((ny-p.y)/dt,-4.f,4.f)-gvy)*.12f;p.y=ny;}if(elev&&fabsf(ny-g.height(p.x,p.z))<.03f)elev=false;}
  else if(!elev)p.y=max(p.y,g.height(p.x,p.z));
  // 蓄力與起跳
  if(in.jump){chg=min(1.f,hT/TU.charge);if(qe)pend=pickFlip(in,true);else if(ee)pend=pickFlip(in,false);}else if(!rel)chg=0;
  if(mode==ROLL){if(bufT>0){float c=bufC;bufT=0;pop(c,max(0.f,v*sl*.5f));}else if(rel)pop(hT/TU.charge,max(0.f,v*sl*.5f));}
  if(mode==ROLL&&!elev&&v>-.1f&&g.free(p.x,p.z)){safe=p;safeH=head;}(void)press;}
 // 上不去的階緣
 void curb(const Walkable&g,V u,float dt,float){V n{g.g(p.x+u.x*.11f+.07f,p.z+u.z*.11f)-g.g(p.x+u.x*.11f-.07f,p.z+u.z*.11f),0,g.g(p.x+u.x*.11f,p.z+u.z*.11f+.07f)-g.g(p.x+u.x*.11f,p.z+u.z*.11f-.07f)};n=norm(n);float c=dot(u,n);
  if(c>.55f){evHit=fabsf(v)>.5f;if(evHit)ev(EV_HIT);shock=min(1.f,fabsf(v)/4);v=evHit?-v*.18f:0;if(!evHit){V q=p;go(g,q,-u*.004f);p.x=q.x;p.z=q.z;}}
  else if(c>0){V t=norm(u-n*c)*copysignf(1.f,v);float e=wrap(atan2f(t.x,-t.z)/deg-head);head+=e*min(1.f,dt*14)+copysignf(min(fabsf(e),40*dt),e);v*=1-dt*1.2f;V q=p;go(g,q,-n*(fabsf(v)*c*dt*1.1f));p.x=q.x;p.z=q.z;scrape=true;}}
 bool ok(const Walkable&g,float x,float z)const{return air||elev?g.freeAt(x,z,p.y):g.free(x,z);}
 void go(const Walkable&g,V&q,V d)const{float L=len(d);if(L<1e-8f)return;int n=max(1,int(ceilf(L/.03f)));d=d/float(n);for(int i=0;i<n;i++){float a0=atan2f(d.z,d.x),l=len(d);bool k=false;for(float da:{0.f,.35f,-.35f,.7f,-.7f,1.05f,-1.05f,1.35f,-1.35f}){V w=q+V{cosf(a0+da),0,sinf(a0+da)}*(l*cosf(da));if(ok(g,w.x,w.z)){q.x=w.x;q.z=w.z;k=true;break;}}if(!k)break;}}
 void move(const Walkable&g,V d,float dt){if(fabsf(v)<=1e-4f)return;V b4=p,q=p;
  if(air&&!ok(g,q.x,q.z)){p.x+=d.x;p.z+=d.z;V n=g.nearest(p);V e{n.x-p.x,0,n.z-p.z};float l=len(e);if(l>1e-4f){V s=e*min(1.f,3.f*dt/l);p.x+=s.x;p.z+=s.z;}travel+=len(d);return;}   // 已經陷在矮物上緣裡：往最近的空地推出去
  go(g,q,d);p.x=q.x;p.z=q.z;V m{p.x-b4.x,0,p.z-b4.z};float L=len(m),want=fabsf(v)*dt;travel+=L;
  if(L<want*.97f){float c=L/want;if(c<.55f){evHit=fabsf(v)>.5f;if(evHit)ev(EV_HIT);shock=min(1.f,fabsf(v)/4);if(air&&fabsf(v)>3.2f&&popped){bail();return;}v=evHit?-v*.18f:0;}   // 正面撞上：彈回一點；擦邊：順著牆轉並掉速
   else{V dir=m/L*copysignf(1.f,v);float e=wrap(atan2f(dir.x,-dir.z)/deg-head);head+=e*min(1.f,dt*9);if(air)byaw=wrap(byaw-e*min(1.f,dt*9));v*=1-dt*2.2f*(1-c)*4;scrape=true;}}}
 void balance(float in_,float dt,float T,float k){float gr=1+T*TU.balGrow*2;balV+=(bal*TU.balK*k*gr+TU.balNoise*gr*(sinf(t*2.7f+p.x)+.6f*sinf(t*4.9f+1.3f)+.3f*sinf(t*9.1f))*.9f+in_*TU.balSteer-balV*1.6f)*dt;bal+=balV*dt;}
 // ── 空中 ──
 void fly(const Walkable&g,const In&in,float dt,bool press,bool rel,bool qe,bool ee){airT+=dt;offT+=dt;V f=fwd();
  if(press){coy=!popped&&offT<TU.coyote;if(!coy&&wLock<=0&&airT>.04f&&tryWall(g))return;}
  if(rel){if(!popped&&(offT<TU.coyote||(coy&&hT<.16f))){float keep=max(vy,0.f);pop(hT/TU.charge);vy=max(vy,keep);}else{bufT=TU.buffer;bufC=hT/TU.charge;}}
  chg=in.jump?min(1.f,chg+dt/TU.charge):0;
  // 翻板
  if(flipK<0&&grabP<.2f&&(qe||ee)&&airLeft(g)>TU.lateMan){int k=pickFlip(in,qe);startFlip(k);float left=airLeft(g)*.84f;flipD=clamp(min(flipD,left),.24f,.6f);}   // 快落地才按：當成落地要接手動平衡
  if(flipK>=0&&grabK!=-2){flipP+=dt/flipD;if(flipP>=1)catchFlip();}
  // 抓板
  if(in.grab&&flipK<0&&!grabHeld&&airT>.05f){grabHeld=true;grabK=in.push?T_NOSEG:in.brake?T_TAILG:T_INDY;ev(EV_GRAB,grabK);}if(!in.grab)grabHeld=false;grabP=clamp(grabP+(grabHeld?dt/.17f:-dt/.14f),0.f,1.f);if(!grabHeld&&grabP<=0)grabK=-1;
  // 轉身：沒按方向時慢慢擺正；落地前補正到最近的 0／180
  float left=airLeft(g);bool sp=fabsf(in.steer)>.3f;float tg=sp?in.steer*TU.spinMax:0;omega+=clamp(tg-omega,-TU.spinAcc*dt,TU.spinAcc*dt);float o0=byaw;byaw+=omega*dt;float near=180*roundf(byaw/180),e=near-byaw;
  if(!sp||left<TU.assistT){float r=(left<TU.assistT?TU.spinAssist:sp?0:150.f)*dt;byaw+=clamp(e,-r,r);if(left<TU.assistT)omega*=1-min(1.f,dt*20);}spun+=byaw-o0;
  lean+=(in.steer*.4f-lean)*(1-expf(-dt*3));yawRate*=1-dt;
  if(vy<0&&g.planter(p.x,p.z)&&p.y-g.g(p.x,p.z)<.5f&&slip<=0){slip=.5f;ev(EV_RUSTLE);}slip=max(0.f,slip-dt);
  {V u=f*copysignf(1.f,v);float hb=g.g(p.x+u.x*.17f,p.z+u.z*.17f);if(fabsf(v)>1e-3f&&hb-max(p.y,g.g(p.x+u.x*.05f,p.z+u.z*.05f))>.07f){curb(g,u,dt,0);if(evHit&&popped&&fabsf(v)*5.5f>3.4f&&airT>.06f){v/=-.18f;bail();return;}f=fwd();}}
  vy-=G*dt;move(g,f*(v*dt),dt);if(mode!=AIR)return;p.y+=vy*dt;
  if(tryGrind(g,in))return;
  if(g.planter(p.x,p.z)&&p.y<=g.soil(p.x,p.z)&&vy<0){p.y=g.soil(p.x,p.z);ev(EV_RUSTLE);bail();return;}
  float ny=g.height(p.x,p.z),ty=g.top(p.x,p.z,p.y);bool flat=true;if(ty>ny+.05f){V r{f.z,0,-f.x};for(float q:{-.16f,.16f})flat&=fabsf(g.top(p.x+f.x*q,p.z+f.z*q,p.y+.05f)-ty)<.04f;for(float q:{-.07f,.07f})flat&=fabsf(g.top(p.x+r.x*q,p.z+r.z*q,p.y+.05f)-ty)<.04f;}
  if(vy<0&&ty>ny+.05f&&p.y<=ty+.004f){if(flat){elev=true;land(g,in,ty);}else{p.y=ty+.004f;vy=.9f;v=max(v*.8f,1.f);ev(EV_HIT);shock=.3f;V n=g.nearest(p),q=norm(V{n.x-p.x,0,n.z-p.z});float h2=atan2f(q.x,-q.z)/deg;head+=wrap(h2-head)*.35f;}return;}
  if(p.y<=ny&&vy<0){elev=false;if(!g.free(p.x,p.z)){V n=g.nearest(p);if(hypotf(n.x-p.x,n.z-p.z)>.5f){p.y=ny;bail();return;}p.x=n.x;p.z=n.z;ny=g.height(p.x,p.z);}land(g,in,ny);}}
 void catchFlip(){ev(EV_CATCH,flipK);if(flipK==T_SHUV||flipK==T_FSHUV)shuvBase=wrap(shuvBase+180);flipK=-1;flipP=0;}
 void land(const Walkable&g,const In&in,float ny){p.y=ny;bool bad=false;if(flipK>=0){if(flipP>=TU.flipOK)catchFlip();else bad=true;}if(grabHeld&&grabP>.5f)bad=true;float near=180*roundf(byaw/180);if(fabsf(byaw-near)>TU.landAng)bad=true;if(-vy>9.2f)bad=true;landV=-vy;
  if(bad){bail();return;}
  int half=int((fabsf(spun)+45)/180)*(spun<0?-1:1);if(half)ev(EV_SPIN,half);byaw=wrap(near)+(byaw-near);air=false;mode=ROLL;evLand=true;ev(EV_LAND,popped,landV);hop=min(1.f,landV/3);landA=0;vy=0;gvy=0;omega=0;spun=0;popped=false;grabK=-1;grabP=0;gLast=-1;manT=(in.q&&qT<.35f)||(in.e&&eT<.35f)?-1:0;if(in.jump&&hT>TU.buffer)hT=min(hT,.02f);(void)g;}
 // ── 磨邊 ──（從一條邊跳出來後，同一條水泥緣要往它那邊按才會再吸回去；桿子則是往外按就離開）
 bool tryGrind(const Walkable&g,const In&in){if(!popped||vy>.25f||gLock>0||grabP>.3f||v<TU.snapV||(flipK>=0&&flipP<TU.flipOK))return false;int ci=int(p.x-g.X0),cj=int(p.z-g.Z0);if(ci<0||cj<0||ci>=g.LW||cj>=g.LH)return false;V f=fwd();float best=1e9f;int bi=-1;float bs=0,bd=0;V bt_{};
  for(int id:g.lgrid[size_t(cj)*g.LW+ci]){auto&l=g.lines[id];if(!l.on)continue;float d,s=l.nearS(p.x,p.z,d);if(id==gLast){V w=l.at(s)-p;float sd=dot(w,V{cosf(head*deg),0,sinf(head*deg)});if(l.kind==GR_RAIL||len(l.out)<.1f?in.steer*sd<-.02f:in.steer*sd<.02f)continue;}if(d>TU.snapR||s<.06f&&dot(f,l.p[1]-l.p[0])<0||s>l.L-.06f&&dot(f,l.p[1]-l.p[0])>0)continue;V tn,q=l.at(s,&tn);float dy=p.y-q.y;if(dy>TU.snapUp||dy<-TU.snapDn)continue;if(l.kind==GR_STEP&&dy<-.02f)continue;V th=norm(V{tn.x,0,tn.z});float c=dot(f,th);if(fabsf(c)<cosf(TU.snapAng*deg))continue;float left=c>0?l.L-s:s;if(left<.35f)continue;float sc=d+fabsf(dy)*.6f+(1-fabsf(c))*.5f;if(sc<best){best=sc;bi=id;bs=s;bd=c>0?1:-1;bt_=th;}}
  if(bi<0)return false;auto&l=g.lines[bi];if(flipK>=0)catchFlip();gl=bi;gs=bs;gdir=bd;gT=0;gLen=0;bal=0;balV=rndSign()*.12f;V f2=bt_*gdir;float wy=head+byaw;v*=max(.86f,dot(f,f2));head=atan2f(f2.x,-f2.z)/deg;
  float rel=wrap(wy-head);bool side=fabsf(fabsf(rel)-90)<42;bool solid=l.kind!=GR_RAIL&&len(l.out)>.1f;
  if(side){gYaw=rel>0?90:-90;gk=solid?((dot(V{cosf((head)*deg),0,sinf((head)*deg)},l.out)>0)==(rel>0)?T_TAIL:T_NOSE):T_BOARD;}else{gYaw=180*roundf(rel/180);gk=in.push&&in.up>0?T_NOSEG2:in.brake?T_FIVEO:T_5050;}byaw=rel;
  int half=int(roundf((spun-(side?copysignf(90.f,spun):0))/180));if(half&&fabsf(spun)>120)ev(EV_SPIN,half);spun=0;omega=0;
  V tg=gpos(g);gOff=p-tg;mode=GRIND;gmat=l.kind;air=false;vy=0;popped=false;elev=false;chg=0;grabP=0;grabK=-1;hT=in.jump?min(hT,TU.buffer):hT;evLand=true;landA=0;landV=2;ev(EV_GRIND,gk,l.kind);return true;}
 V gpos(const Walkable&g)const{return g.lines[gl].at(gs);}
 void grind(const Walkable&g,const In&in,float dt,bool press,bool rel,bool qe,bool ee){auto&l=g.lines[gl];gT+=dt;V tn;l.at(gs,&tn);tn=tn*gdir;float sl=tn.y,fr=l.kind==GR_RAIL||l.kind==GR_PROP?TU.frMetal:TU.frStone;v+=(-G*sl-fr*(sl<-.1f?.6f:1.f))*dt;v=min(v,8.5f);gs+=gdir*v*dt;gLen+=v*dt;travel+=v*dt;scrape=true;
  float h2=atan2f(tn.x,-tn.z)/deg;head+=wrap(h2-head)*min(1.f,dt*18);byaw+=wrap(gYaw-byaw)*(1-expf(-dt*20));lean+=(0-lean)*(1-expf(-dt*8));gOff=gOff*expf(-dt/.045f);
  balance(in.steer,dt,gT,1);chg=in.jump?min(1.f,hT/TU.charge):0;if(in.jump){if(qe)pend=pickFlip(in,true);else if(ee)pend=pickFlip(in,false);}
  bool end=gs<=0||gs>=l.L;gs=clamp(gs,0.f,l.L);p=gpos(g)+gOff;
  auto off=[&]{gLock=.20f;gLast=gl;ev(EV_GOFF,gk,gLen);byaw=wrap(byaw);V o=l.out;if(len(o)>.1f&&!end){float s=dot(o,V{cosf(head*deg),0,sinf(head*deg)});head+=(s>0?1:-1)*9;}head+=in.steer*8;gl=-1;};
  if(rel||bufT>0){float c=bufT>0?bufC:hT/TU.charge;bufT=0;off();pop(c*.8f,max(0.f,v*sl));spun=0;return;}(void)press;
  if(end){off();leave(clamp(v*sl,-3.f,3.f),true);return;}
  if(fabsf(bal)>1){off();if(p.y-g.height(p.x,p.z)>.22f)bail();else leave(0,false);return;}
  if(v<.35f){off();v=max(v,.4f);leave(.4f,false);head+=len(l.out)>.1f?0:20;}}
 // ── 貼牆 ──
 bool tryWall(const Walkable&g){if(v<2.2f)return false;V f=fwd();double sx=0,sz=0,xx=0,zz=0,xz=0;int n=0;float bd=9;V bq{};for(float x=-.65f;x<=.66f;x+=.05f)for(float z=-.65f;z<=.66f;z+=.05f){if(x*x+z*z>.43f||!g.tall(p.x+x,p.z+z))continue;n++;sx+=x;sz+=z;xx+=x*x;zz+=z*z;xz+=x*z;float d=hypotf(x,z);if(d<bd){bd=d;bq={x,0,z};}}
  if(n<12)return false;sx/=n;sz/=n;xx=xx/n-sx*sx;zz=zz/n-sz*sz;xz=xz/n-sx*sz;float th=.5f*atan2(2*xz,xx-zz);V tg{cosf(th),0,sinf(th)};V nn{-tg.z,0,tg.x};if(dot(nn,bq)>0)nn=-nn;float a1=xx*tg.x*tg.x+zz*tg.z*tg.z+2*xz*tg.x*tg.z,sp=sqrtf(a1);if(sp<.20f)return false;float c=dot(f,tg);if(c<0){tg=-tg;c=-c;}float in=-dot(f,nn);if(in<.10f||c<.42f)return false;
  wn=nn;wd=max(.05f,-dot(bq,nn));wT=0;mode=WALL;air=true;if(flipK>=0)flipK=-1,flipP=0;head=atan2f(tg.x,-tg.z)/deg;byaw=180*roundf(byaw/180);v*=max(.8f,c);vy=max(vy*.4f,1.5f);popped=true;grabP=0;grabK=-1;grabHeld=false;omega=0;ev(EV_WALL,T_WALL);return true;}
 void wall(const Walkable&g,const In&in,float dt,bool press,bool rel){wT+=dt;airT+=dt;V f=fwd();vy-=G*.42f*dt;v*=1-dt*.35f;V q=p;go(g,q,f*(v*dt));float L=hypotf(q.x-p.x,q.z-p.z);travel+=L;bool st=L<v*dt*.5f;p.x=q.x;p.z=q.z;p.y+=vy*dt;bool on=false;for(float d=.05f;d<.75f;d+=.05f)on|=g.tall(p.x-wn.x*d,p.z-wn.z*d);scrape=true;float ny=g.height(p.x,p.z);
  if(p.y<=ny+.02f){p.y=ny+.02f;mode=AIR;vy=-.1f;wLock=.4f;return;}
  if((press&&wT>.1f)||wT>TU.wallT||!on||st){float out=on?1.f:.3f;V nv=f*v+wn*(TU.wallOut*out);v=min(8.f,len(nv));float h2=atan2f(nv.x,-nv.z)/deg;byaw=wrap(byaw);head=h2;mode=AIR;vy=press?2.6f:max(vy,.9f);wLock=.45f;popA=press?0:9;airT=0;spun=0;if(press){evPop=true;ev(EV_POP,1,.3f);}}(void)in;(void)rel;}
 // ── 摔倒：人往前翻滾、板子滑開，不到一秒站回板上 ──
 void down(const Walkable&g,float dt){bt+=dt;float gy_=g.soil(p.x,p.z);V q=p;bool sv=air,se=elev;air=elev=false;V d{hv.x*dt,0,hv.z*dt};if(g.free(p.x,p.z))go(g,q,d);else{V n=g.nearest(p);V e{n.x-p.x,0,n.z-p.z};float l=len(e);q=p+e*min(1.f,2.6f*dt/max(l,1e-4f));}air=sv;elev=se;p.x=q.x;p.z=q.z;hv=hv*(1-min(1.f,dt*3.6f));if(p.y>gy_){vy=min(vy,1.f)-G*dt;p.y=max(gy_,p.y+vy*dt);}else{p.y=gy_;vy=0;}
  V b=by+V{bv.x*dt,bv.y*dt,bv.z*dt};bv.y-=G*dt;float bg=g.soil(b.x,b.z);if(!g.freeAt(b.x,b.z,by.y+.02f)){bv.x*=-.3f;bv.z*=-.3f;b.x=by.x;b.z=by.z;bg=g.soil(b.x,b.z);}if(b.y<bg){b.y=bg;bv.y=bv.y<-1?-bv.y*.25f:0;}by=b;bv.x*=1-min(1.f,dt*1.8f);bv.z*=1-min(1.f,dt*1.8f);bspin*=1-min(1.f,dt*2.2f);
  if(bt>=TU.bailT){V n=g.nearest(p);if(!g.free(n.x,n.z)||hypotf(n.x-p.x,n.z-p.z)>2.f){n=safe;head=safeH;}p=n;p.y=g.height(p.x,p.z);mode=ROLL;air=false;elev=false;v=0;vy=0;byaw=180*roundf(wrap(byaw)/180);omega=spun=0;flipK=-1;flipP=0;pushT=0;ev(EV_UP);landA=0;landV=1.5f;popped=false;hT=0;manT=0;}}
 // ── 板子姿態（給畫面用）──
 void pose(const Walkable&g,float dt){a.p=p;a.carry=carryNow();a.head=head;a.byaw=byaw;a.lean=lean;float sg=flipK==T_HEEL||flipK==T_LASER?-1:1,e=flipP*flipP*(3-2*flipP);e=ler(flipP,e,.5f);a.flip=flipK>=0&&flipK!=T_SHUV&&flipK!=T_FSHUV?sg*360*e*(goofy?-1:1):0;a.shuv=wrap(shuvBase+(flipK==T_SHUV||flipK==T_FSHUV?(flipK==T_SHUV?1:-1)*180*e:flipK==T_TRE||flipK==T_LASER?sg*360*e:0)*(goofy?-1:1));
  float pt=0,tl=0,of=0;auto h=[&](float x,float z){return elev?g.top(x,z,p.y):g.height(x,z);};V f=fwd(),r{cosf(head*deg),0,sinf(head*deg)};
  if(mode==ROLL||mode==BAIL){pt=(h(p.x+f.x*.18f,p.z+f.z*.18f)-h(p.x-f.x*.18f,p.z-f.z*.18f))/.36f;tl=(h(p.x+r.x*.09f,p.z+r.z*.09f)-h(p.x-r.x*.09f,p.z-r.z*.09f))/.18f;if(elev){pt=clamp(pt,-.1f,.1f);tl=0;}pt=atanf(pt)/deg;tl=atanf(tl)/deg;manP+=((man?man*(TU.manAng+bal*7):turning?9*sat(turnV/120):0)-manP)*(1-expf(-dt*16));}
  else if(mode==FOOT)manP*=1-min(1.f,dt*16);
  else if(mode==AIR){manP*=1-min(1.f,dt*10);float k=popA<.6f?expf(-popA*8.5f):0;pt=26*k*sat(popA*30)+clamp(vy*2.2f,-7.f,6.f)*(1-k)-(grabK==T_NOSEG?-14:grabK==T_TAILG?16:0)*grabP;tl=grabK==T_INDY?14*grabP:0;}
  else if(mode==GRIND){auto&l=g.lines[gl];V tn;l.at(gs,&tn);float sl=tn.y*gdir;bool s=gk==T_BOARD||gk==T_NOSE||gk==T_TAIL;if(!s){pt=asinf(clamp(sl,-1.f,1.f))/deg+(gk==T_FIVEO?14:gk==T_NOSEG2?-14:0);if(len(l.out)>.1f){float o=dot(l.out,r);tl=copysignf(9.f,-o);}tl+=bal*9;}else{pt=asinf(clamp(sl,-1.f,1.f))/deg;tl=bal*8;if(gk!=T_BOARD)of=gk==T_NOSE?-.30f:.30f;}manP=0;}
  else if(mode==WALL){float o=dot(wn,r);tl=copysignf(74.f*sat(wT/.09f),-o);manP=0;}
  float q=mode==ROLL?1-expf(-dt*26):mode==WALL?1-expf(-dt*30):1-expf(-dt*22);if(mode==ROLL&&landA>.08f&&man==0)q=1-expf(-dt*60);a.pitch+=(pt-(a.pitch-a_man))*q;a.tilt+=(tl-a.tilt)*q;a.off+=(of-a.off)*(1-expf(-dt*22));a.pitch+=manP-a_man;a_man=manP;
  if(mode==ROLL)a.lift=.18f*fabsf(sinf((a.pitch-pt)*deg))+.085f*fabsf(sinf((a.tilt-tl)*deg));else if(mode==AIR)a.lift=max(0.f,.18f*fabsf(sinf(a.pitch*deg))+.085f*fabsf(sinf(a.tilt*deg))-(p.y-g.top(p.x,p.z,p.y)));else a.lift*=expf(-dt*20);
  if(mode==BAIL){a.bp=by;a.byb=wrap((bt<dt*1.5f?head+byaw:a.byb)+bspin*dt);a.bmix=1-smoothstep_((bt-.62f)/(TU.bailT-.62f));}else{a.bp=p;a.byb=head+byaw;a.bmix=0;}}
 float a_man=0;static float smoothstep_(float x){x=sat(x);return x*x*(3-2*x);}
 // 板子原點（輪底中央）與三軸
 F board(const Walkable&g)const{return board(g,view());}
 F board(const Walkable&g,const Pose&q)const{
  // 抬頭、側傾以行進方向為準，再轉到板子方向
  V f{sinf(q.head*deg),0,-cosf(q.head*deg)},r{cosf(q.head*deg),0,sinf(q.head*deg)};float cp=cosf(q.pitch*deg),sp=sinf(q.pitch*deg),ct=cosf(q.tilt*deg),st=sinf(q.tilt*deg);V F1=f*cp+Y*sp,U1=Y*cp-f*sp,R1=r*ct+U1*st,U2=U1*ct-r*st;
  float b=q.byaw*deg;V zf=F1*cosf(b)+R1*sinf(b),xr=R1*cosf(b)-F1*sinf(b);F o{q.p,xr,U2,-zf};
  if(mode==GRIND){auto&l=g.lines[gl];bool s=gk==T_BOARD||gk==T_NOSE||gk==T_TAIL;float k=sat(gT/.07f);bool solid=len(l.out)>.1f&&l.kind!=GR_RAIL;V u=o.y;if(!s){if(gk==T_FIVEO||gk==T_NOSEG2){float z=gk==T_FIVEO?.18f:-.18f;o.o=o.o-o.z*(z*k)*0.f+u*(.05f*k);}o.o=o.o-u*((solid?.008f:.0145f)*k);}else if(gk==T_BOARD)o.o=o.o-u*(.0865f*k);else o.o=o.o-u*(.1015f*k)+o.z*q.off*-1.f*1.f;}
  if(mode==WALL){float k=sat(wT/.09f);o.o=o.o-wn*((wd-.015f)*k);}
  o.o=o.o+Y*q.lift;   // 抬頭、側傾時以輪子著地點為支點，板子才不會插進地裡
  if(q.carry>0){float e=q.carry*q.carry*(3-2*q.carry),an=e*88*deg;V sd=r*-fs,z1=norm(o.z+Y*(-.16f*e*(dot(o.z,f)<0?-1.f:1.f)*-1.f)),y1=Y*cosf(an)-sd*sinf(an);y1=norm(y1-z1*dot(y1,z1));V c=ler(q.p+Y*.09f,q.p+sd*.262f+f*.04f+Y*.875f,e)+sd*(.10f*sinf(PI*e));o={c-y1*.09f,cross(y1,z1),y1,z1};}   // 板子在手上：板面朝身體、輪子朝外、直著夾在身側
  if(q.bmix>0){float y=q.byb*deg;V z1{-sinf(y),0,cosf(y)},x1{cosf(y),0,sinf(y)};F b1{q.bp,x1,Y,z1};float k=q.bmix;o.o=ler(o.o,b1.o,k);V x=norm(ler(o.x,b1.x,k)),u=norm(ler(o.y,b1.y,k));V z=norm(cross(x,u));o={o.o,cross(u,z),u,z};}
  if(q.flip!=0||q.shuv!=0){float y=.075f;F s=yaw(q.shuv);F fl=::roll(q.flip);F c{o.o+o.y*y,o.x,o.y,o.z};c=c*s*fl;o={c.o-c.y*y,c.x,c.y,c.z};}
  return o;}
 void parts(const Walkable&g,F out[3])const{Pose q=view();F b=board(g,q);float sw=cosf(q.byaw*deg);float tl=-q.lean*9*deg*sw,st=q.lean*7*sw;if(mode==GRIND||mode==WALL||mode==BAIL||mode==FOOT)tl=st=0;   // 板面往內側傾，前後輪架反向轉
  V piv{0,.055f,0};F t{{},{cosf(tl),sinf(tl),0},{-sinf(tl),cosf(tl),0},Z};t.o=piv-t.vec(piv);out[0]=b*t;out[1]=b*yaw(st,{0,0,-.18f});out[2]=b*yaw(180-st,{0,0,.18f});}
};
