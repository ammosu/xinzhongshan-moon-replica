#pragma once
// 滑板：模型（板面＋前後輪架，三個會動的實例）、滑行物理、鏡頭、輪子聲音
// 板子座標：x 右、y 上、z 後（前進方向 -z），原點在板子正下方的地面
struct SkateModel{int deck,truck;};
SkateModel skateModel(){
 M grip(0x17171a,.93f),ply(0xc79a62,.55f),under(0x2f7f86,.32f),steel(0xb4b8bc,.34f,1),dark(0x3a3c40,.5f,1),wheel(0xe6decb,.42f),bush(0xb5482e,.6f);
 const float HL=.402f,HW=.1025f,T=.0112f;SkateModel m{newPart(),newPart()};
 auto hw=[&](float z){float s=sat((fabsf(z)-.285f)/(HL-.285f));return HW*powf(max(0.f,1-powf(s,2.35f)),1/2.35f);};
 auto top=[&](float x,float z){float k=max(0.f,fabsf(z)-.225f)/.177f,c=x/HW;return .0985f+.052f*powf(k,1.55f)+.0075f*c*c*(1-.6f*sat(k));};
 auto at=[&](float u,float v,float d){float z=(v*2-1)*HL;z=HL*(z<0?-1:1)*(1-powf(1-fabsf(z)/HL,1.25f));float x=(u*2-1)*hw(z);return V{x,top(x,z)-d,z};};
 {Into i(m.deck);
  surface(16,90,grip,[&](float u,float v){return at(u,v,0);},true);
  surface(16,90,under,[&](float u,float v){return at(u,v,T);});
  for(float s:{0.f,1.f})surface(3,90,ply,[&](float u,float v){V a=at(s,v,0),b=at(s,v,T);V p=ler(a,b,u);p.x+=(s?1:-1)*.0014f*sinf(PI*u);return p;},s>0);
  for(float z:{-.18f,.18f}){for(float x:{-.0205f,.0205f})for(float dz:{-.027f,.027f}){float y=top(x,z);rod({x,y-.0006f,z+dz},{x,y+.0009f,z+dz},.0046f,steel,14);}
   block({-.029f,.0790f,z-.041f},{.029f,.0874f,z+.041f},dark,.003f);}}
 {Into i(m.truck);const float A=.027f; // 原點在輪軸正下方的地面
  rod({-.104f,A,0},{.104f,A,0},.0040f,steel,12);rod({-.062f,A,0},{0,A+.004f,0},.0085f,steel,14,.0125f);rod({.062f,A,0},{0,A+.004f,0},.0085f,steel,14,.0125f);
  rod({0,A+.002f,-.004f},{0,A+.026f,-.020f},.011f,steel,14);rod({0,A+.020f,.004f},{0,.080f,.013f},.0115f,bush,16);rod({0,A+.010f,.001f},{0,.082f,.014f},.0050f,dark,10);
  for(float s:{-1.f,1.f}){Local l(F{{s*.082f,A,0},Y,X,-Z});
   revolve(O,{{.012f,-.0165f},{.0195f,-.0165f},{.0245f,-.0135f},{.0268f,-.0085f},{.0270f,0},{.0268f,.0085f},{.0245f,.0135f},{.0195f,.0165f},{.012f,.0165f}},wheel,36);
   for(float q:{-1.f,1.f}){rod({0,q*.0135f,0},{0,q*.0150f,0},.0118f,dark,20);rod({0,q*.0135f,0},{0,q*.0205f,0},.0058f,steel,6);}}}
 return m;
}
#include "ride.hpp"
// 跟著滑板的鏡頭：第一人稱（眼睛在角色頭部）與跟拍（約 3 公尺，不穿牆，愈快愈遠）
struct RideCam{
 static constexpr float CP=-9,FPP=-14;float hd=0,roll=0,fov=68,y=0,sh=0;bool init=true;float look=0,pitch=FPP;bool chase=true;float sd=3,low=0,jolt=0;V ey{};V tg{};
 void reset(){init=true;look=0;pitch=chase?CP:FPP;}
 F get(const Ride&r,const Walkable&g,float dt,float base,float&fovOut,const V*eye=nullptr){auto q=r.view();
  if(init){hd=q.head;y=q.p.y;roll=0;fov=base;sd=2.9f;low=jolt=0;tg=q.p;}
  float e=Ride::wrap(q.head-hd);hd+=e*(1-expf(-dt*(chase?(r.mode==AIR?2.2f:3.6f):9)));y+=(q.p.y-y)*(1-expf(-dt*(r.mode==AIR?(chase?9:26):14)));
  float body=r.mode==ROLL?atanf(r.v*r.yawRate/9.81f):0;roll+=((chase?.16f:.36f)*body-roll)*(1-expf(-dt*6));fov+=(base+(chase?-6:4)+clamp((fabsf(r.v)-2)*1.8f,0.f,9.f)-fov)*(1-expf(-dt*2.5f));fovOut=fov;sh+=dt*(6+3.1f*fabsf(r.v));
  bool bl=r.mode==BAIL;low+=((bl?1.f:0.f)-low)*(1-expf(-dt*(bl?9:4)));if(r.shock>jolt)jolt=r.shock;jolt*=expf(-dt*5);
  float am=r.mode==ROLL?min(1.f,fabsf(r.v)/5):0,jy=am*.0014f*(sinf(sh*7.1f)+.6f*sinf(sh*11.7f+1)),jr=am*.045f*sinf(sh*5.3f+2)+jolt*1.6f*sinf(sh*3.1f+t0*31);t0+=dt;       // 洗石子路面的細震、撞擊時晃一下
  float yw=(hd+look)*deg,pt=pitch*deg-(chase?.012f:.05f)*r.hop-r.shock*.03f;V d{sinf(yw)*cosf(pt),sinf(pt),-cosf(yw)*cosf(pt)},rt{cosf(yw),0,sinf(yw)},up=cross(rt,d),o;
  if(!chase){V want=eye?*eye-q.p:V{0,1.5f,0};if(init)ey=want;ey=ey+(want-ey)*(1-expf(-dt*22));o=q.p+ey+Y*jy;}
  else{V c{q.p.x,y+1.02f-.42f*low,q.p.z};if(init)tg=c;tg=V{c.x,c.y,c.z};float D=2.95f+clamp((fabsf(r.v)-3)*.13f,0.f,.55f)-.35f*low;V bk=-d;c=tg+Y*(.20f*(1-low));   // 沿視線往後找，碰到比視線高的東西就停在前面
   float s=D;for(float t=.35f;t<=D+.15f;t+=.04f){V w=c+bk*t;int k=g.at(w.x,w.z);if(k<0){s=max(.8f,t-.2f);break;}float gh=g.H[k];int T=g.T[k];if((T==255&&w.y<gh+3.2f)||(T&&gh+T*.01f>w.y-.10f)||gh+.18f>w.y){s=max(.8f,t-.22f);break;}}
   sd+=(s-sd)*(1-expf(-dt*(s<sd?16:2.6f)));o=c+bk*sd;o.y=max(o.y,g.height(o.x,o.z)+.22f)+jy*.5f;}
  init=false;float a=roll+jr*deg;return {o,rt*cosf(a)-up*sinf(a),up*cosf(a)+rt*sinf(a),-d};}
 float t0=0;
};
// 聲音：滾動、起跳、落地用 assets/sound/ 的實錄（CC0）；接板、摔板由同一批實錄切短、變速、濾波；磨水泥是碎粒雜訊，磨金屬是雜訊敲一組不成音階、衰減很快的共振；都不用正弦音
struct Sound{
 static constexpr int SR=48000;std::atomic<float> speed{0},scrape{0},gain{.33f},gLv{0},brushLv{0},grassLv{0};std::atomic<int> gKind{0};std::atomic<bool> air{false},on{true};
 // 事件佇列（主執行緒寫、聲音執行緒讀）
 enum Sh{SH_PUSH,SH_POP,SH_LAND,SH_HIT,SH_FLIP,SH_CATCH,SH_LOCK,SH_BAIL,SH_SEAM,SH_LEAF,SH_KNOCK,SH_STEP};struct Q{int k;float v;int x;};Q q[64];std::atomic<u32> qw{0};u32 qr=0;void shot(int k,float v=1,int x=0){u32 w=qw.load();q[w&63]={k,v,x};qw.store(w+1);}
 float sp=0,sc=0,ga=0,ai=0,gl=0,br_=0,gs=0;uint64_t s=88172645463325252ull;std::atomic<bool> run{false};thread th;FILE* pipe=nullptr;
 struct BP{float a=0,b=0;float go(float x,float f,float q){float g=2*sinf(PI*min(f,9000.f)/SR);float h=x-a-q*b;b+=g*h;a+=g*b;return b*q;}}; // 狀態變數帶通
 struct Ch{BP r1,r2,r3,w,am,le,p1,c1,c2,g1,g2,g3,md[7],wd[3],lf;float br=0,gr=0,tick=0,gg=0,l1=0,l2=0;}ch[2];double gp=0;float ePush=0,eC=0,eT=0,eLeaf=0,eFlip=0,eMetal=0,eWood=0,eBody=0;float swell=.5f,sw=.5f;int gk=0;
 vector<float> wRoll,wPop,wLand;double rp=0;float lpf[2]{};
 struct Voice{const vector<float>*w=nullptr;double p=0,rate=1;float g=0,lp=1,hp=0,y=0,z=0,pan=0;int wait=0,fade=0;}vo[12];
 void play(const vector<float>&w,float g,float rate=1,float lp=1,float hp=0,int wait=0,int len=1<<30,float pan=0){Voice*b=&vo[0];for(auto&v:vo)if(!v.w){b=&v;break;}else if(v.p>b->p)b=&v;*b={&w,0,rate,g,lp,hp,0,0,pan,wait,len};}
 static vector<float> wav(const char*f){vector<float> o;ifstream i(string("assets/sound/")+f,ios::binary);if(!i)return o;i.seekg(44);int16_t v;while(i.read((char*)&v,2))o.push_back(v/32768.f);return o;} // 固定 48 kHz 單聲道 16 位元
 Sound():wRoll(wav("roll.wav")),wPop(wav("pop.wav")),wLand(wav("land.wav")){if(wRoll.empty()||wPop.empty()||wLand.empty()){wRoll.clear();cerr<<"找不到 assets/sound，改用合成聲\n";}}
 float n(){s^=s<<13;s^=s>>7;s^=s<<17;return float(int32_t(s>>32))*4.6566e-10f;}
 float seamAt=1.2f;
 // 每格把滑板狀態與事件交給聲音；gap：這裡的鋪面切縫間距（公尺）
 void note(const Ride&r){speed=r.mode==BAIL||r.mode==FOOT||r.mode==GRIND||r.mode==WALL&&r.wT<.05f?0:fabsf(r.v);scrape=r.scrape&&r.mode!=GRIND?1.f:0.f;air=r.air;grassLv=r.onGrass&&r.mode==ROLL?1.f:0.f;bool g=r.mode==GRIND;gLv=g?sat(fabsf(r.v)/5):0;if(g){int k=r.gmat;bool sl=r.gk==T_BOARD||r.gk==T_NOSE||r.gk==T_TAIL;gKind=(k==GR_RAIL||k==GR_PROP?1:0)|(sl?2:0);}
  for(auto&e:r.evs)switch(e.t){case EV_PUSH:shot(SH_PUSH);break;case EV_POP:shot(SH_POP,.6f+.5f*sat(e.f/.85f));break;case EV_LAND:shot(SH_LAND,.35f+.75f*sat(e.f/5.f));break;case EV_HIT:shot(SH_HIT,sat(fabsf(r.shock)+.2f));break;case EV_FLIP:shot(SH_FLIP);break;case EV_CATCH:shot(SH_CATCH);break;case EV_GRIND:shot(SH_LOCK,1,(e.f==GR_RAIL||e.f==GR_PROP)?1:0);break;case EV_GOFF:shot(SH_LOCK,.35f,2);break;case EV_BAIL:shot(SH_BAIL);break;case EV_MAN:shot(SH_SEAM,.7f);break;case EV_MOFF:shot(SH_CATCH,.8f);break;case EV_WALL:shot(SH_LAND,.5f);break;case EV_STEP:shot(SH_STEP);break;case EV_PICK:shot(SH_CATCH,.8f);break;case EV_PUT:shot(SH_LAND,.34f);break;case EV_RUSTLE:shot(SH_LEAF,1);break;}
  if(r.mode==ROLL&&!r.onGrass&&r.travel>seamAt){shot(SH_SEAM,sat(fabsf(r.v)/5)*(r.man?.6f:1.f),int(clamp(.36f/max(.5f,fabsf(r.v))*SR,600.f,20000.f)));seamAt=r.travel+1.5f+.9f*sinf(r.travel*3.7f)*sinf(r.travel*1.3f);}if(seamAt>r.travel+4)seamAt=r.travel+1;}
 void extra(float brush,float knock,float leaf){brushLv=brush;if(knock>0)shot(SH_KNOCK,knock);if(leaf>0)shot(SH_LEAF,leaf*.5f);}
 void quiet(){speed=0;scrape=0;air=false;gLv=0;brushLv=0;grassLv=0;}
 void on_(const Q&e){bool rec=!wRoll.empty();float r1=n(),r2=n();switch(e.k){
   case SH_PUSH:ePush=1;break;
   case SH_POP:if(rec)play(wPop,.55f*e.v,1+.05f*r1);else{eC=e.v;eT=.8f*e.v;}break;
   case SH_LAND:if(rec)play(wLand,.75f*e.v,1+.04f*r1,.35f+.65f*e.v);else{eC=.8f*e.v;eT=e.v;}break;
   case SH_HIT:eT=.9f*e.v;eC=.35f*e.v;if(rec)play(wLand,.35f*e.v,.86f+.05f*r1,.25f);break;
   case SH_FLIP:eFlip=1;if(rec)play(wPop,.16f,1.45f+.08f*r1,.7f,.25f,int(.02f*SR),int(.05f*SR));break;                                  // 腳尖刮過板緣
   case SH_CATCH:if(rec){play(wLand,.30f*e.v,1.32f+.06f*r1,.55f,.05f,0,int(.10f*SR));play(wLand,.20f*e.v,1.5f+.06f*r2,.5f,.05f,int((.018f+.02f*fabsf(r2))*SR),int(.08f*SR));}else eC=.4f;break;   // 兩隻腳先後踩上砂紙
   case SH_LOCK:if(e.x==1)eMetal=max(eMetal,.9f*e.v);if(e.x==2){eMetal=max(eMetal,(gk&1)?.35f:0.f);}if(rec)play(e.x==1?wPop:wLand,.42f*e.v,(e.x==1?.92f:.80f)+.05f*r1,.45f,0,0,int(.16f*SR));else eC=.5f*e.v;eWood=.7f*e.v;break;
   case SH_BAIL:eBody=1;if(rec){float t=.03f;for(int k=0;k<6;k++){float a=powf(.72f,k);play(k&1?wLand:wPop,.95f*a,.82f+.30f*fabsf(n()),.55f,.03f,int(t*SR),int((.10f+.06f*fabsf(n()))*SR),n()*.5f);t+=.10f+.09f*fabsf(n())+.01f*k;}}else{eC=1;eT=1;}break;             // 人著地悶響、板子彈跳幾下
   case SH_SEAM:if(rec){play(wLand,.13f*e.v,1.25f+.08f*r1,.5f,.10f,0,int(.035f*SR));if(e.x)play(wLand,.10f*e.v,1.32f+.08f*r2,.5f,.10f,e.x,int(.035f*SR));}else eC=.25f*e.v;break;   // 前後輪先後壓過切縫
   case SH_STEP:if(rec){play(wLand,.15f,.74f+.06f*r1,.16f,.03f,0,int(.07f*SR));play(wLand,.06f,1.15f+.1f*r2,.35f,.12f,int(.05f*SR),int(.05f*SR));}else eT=.15f;break;   // 腳步：悶的鞋底聲加一點沙沙
   case SH_LEAF:eLeaf=max(eLeaf,e.v);break;
   case SH_KNOCK:if(rec)play(wPop,.30f*e.v,.62f+.05f*r1,.22f,0,0,int(.22f*SR));eWood=1.f*e.v;break;}}
 void fill(float*o,int N){ // 交錯立體聲
  float ts=speed,tc=scrape,tg=on?gain.load():0,ta=air?1:0,tl=gLv,tb=brushLv,tr=grassLv;if(tl>0)gk=gKind;u32 w_=qw.load();if(w_-qr>63)qr=w_-63;while(qr!=w_)on_(q[qr++&63]);
  bool rec=!wRoll.empty();size_t RN=wRoll.size();static const float MF[7]={611,1043,1727,2459,3331,4597,6203},MQ[7]={.10f,.075f,.06f,.05f,.045f,.04f,.04f},MA[7]={.8f,1.1f,1.2f,1.f,.8f,.6f,.45f};
  for(int i=0;i<N;i++){sp+=(ts-sp)*.0004f;sc+=(tc-sc)*.0008f;ga+=(tg-ga)*.0005f;ai+=(ta-ai)*.004f;gl+=(tl-gl)*(tl>gl?.004f:.0015f);br_+=(tb-br_)*.0006f;gs+=(tr-gs)*.0008f;if(i%4800==0)sw=.35f+.65f*fabsf(n());swell+=(sw-swell)*.00002f;
   ePush*=.99988f;eC*=.9972f;eT*=.99925f;eLeaf*=.99990f;eFlip*=.99982f;eMetal*=.9990f;eWood*=.9988f;eBody*=.99955f;float roll=(1-ai)*powf(min(sp,7.f)/5,1.25f),k=min(1.f,sp/5);bool tk=fabsf(n())<.0011f*sp;float ta2=tk?fabsf(n()):0;
   float rg=0,al=0,vl[2]{};if(rec){rp+=.62+.48*k;if(rp>=RN)rp-=RN;rg=(1-ai)*powf(min(sp,7.f)/5,.85f)*sat(sp*3)*1.05f*(1-.72f*gs);al=1-expf(-TAU*(900+8500*k*k)*(1-.8f*gs)/SR);
    for(auto&v:vo)if(v.w){if(v.wait>0){v.wait--;continue;}size_t j=size_t(v.p);if(j+1>=v.w->size()||v.fade<=-1200){v.w=nullptr;continue;}float fr=float(v.p-j),x=ler((*v.w)[j],(*v.w)[j+1],fr);v.p+=v.rate;v.fade--;if(v.fade<0)x*=1+v.fade/1200.f;v.y+=(x-v.y)*v.lp;v.z+=(v.y-v.z)*v.hp*.2f;x=(v.y-(v.hp>0?v.z:0))*v.g;vl[0]+=x*(1-max(0.f,v.pan));vl[1]+=x*(1+min(0.f,v.pan));}}
   if(rec){gp+=1.25+.55*gl+((gk&1)?.25:0);if(gp>=RN)gp-=RN;}
   bool metal=gk&1,slide=gk&2;float gv=gl*gl*.35f+gl*.65f;
   for(int c=0;c<2;c++){Ch&q=ch[c];float w=n();q.gr+=(fabsf(n())-q.gr)*(.004f+.02f*k);float rough=.55f+1.1f*q.gr;q.tick=q.tick*.985f+ta2*(.6f+.4f*fabsf(n()));
    float x=rec?0:roll*rough*(1.5f*q.r1.go(w,150+90*k,.9f)+.95f*q.r2.go(w,520+700*k,1.1f)+.34f*q.r3.go(w,2300+2600*k,1.2f))+roll*.5f*q.tick*n();
    if(rec){double u=rp+c*RN*.5;if(u>=RN)u-=RN;size_t j=size_t(u);float fr=float(u-j),y=ler(wRoll[j],wRoll[(j+1)%RN],fr);lpf[c]+=al*(y-lpf[c]);x=rg*2.6f*lpf[c]+vl[c];}   // 左右聲道取錄音的不同位置；愈快播得愈快、愈亮
    x+=.30f*k*k*q.w.go(n(),420+500*k,1.3f);                                          // 風
    x+=.30f*sinf(PI*min(1.f,(1-ePush)*2.2f))*ePush*(ePush>.02f)*q.p1.go(n(),1900,1.4f)+.42f*sc*k*q.c2.go(n(),2600,1.3f); // 蹬地、煞車鞋底摩擦
    x+=1.5f*eC*eC*q.c1.go(n(),1500,1.1f)+1.6f*eT*q.am.go(n(),170,.8f);                 // 木板敲地
    // 磨邊：顆粒大小隨機的刮擦；水泥粗而寬，金屬薄而亮，板身滑過去的比較悶
    if(gv>.002f||eMetal>.002f||eWood>.002f){float gn=fabsf(n());q.gg+=((gn>.93f?1.f+gn:.32f)-q.gg)*(metal?.05f:.11f);float ex=n()*q.gg,cut=.75f+.45f*gl;
     float tx=0;if(rec){double u=gp+c*RN*.37;while(u>=RN)u-=RN;size_t j=size_t(u);float fr=float(u-j);tx=ler(wRoll[j],wRoll[(j+1)%RN],fr)*(.45f+1.5f*q.gg);}   // 滾動實錄加速播放當質地，再用顆粒包絡切碎
     float gy=0;if(!metal){float hi=slide?.45f:1;gy=.50f*q.g1.go(ex,310*cut,1.0f)+.50f*q.g2.go(ex,900*cut,1.1f)+.26f*hi*q.g3.go(ex,2500*cut,1.0f)+(slide?1.7f:2.1f)*tx;}
     else gy=.20f*q.g1.go(ex,420*cut,1.1f)+.24f*(slide?.7f:1.f)*q.g3.go(ex,3600*cut,1.0f)+1.7f*tx;
     float in=metal?gv*ex*(slide?.26f:.42f):0;in+=eMetal*eMetal*n()*1.3f;float my=0;if(in!=0||eMetal>.002f)for(int m=0;m<7;m++)my+=MA[m]*q.md[m].go(in,MF[m]*(1+(c?.013f:0)),MQ[m]*(slide?3.6f:2.6f));
     float la=1-expf(-TAU*(metal?5200:slide?2600:3600)*cut/SR);q.l1+=la*(gv*gy*1.7f+my-q.l1);q.l2+=la*(q.l1-q.l2);x+=q.l2;
     float wi=(slide?gv*ex*.30f:0)+eWood*eWood*n()*.8f;x+=1.1f*q.wd[0].go(wi,205,.55f)+.8f*q.wd[1].go(wi,467,.5f)+.45f*q.wd[2].go(wi,1130,.6f);}
    x+=(.22f*br_+.50f*eLeaf*eLeaf+.22f*gs*k)*q.lf.go(n()*(fabsf(n())>.55f?1.4f:.25f),4300,1.1f)+.10f*eFlip*eFlip*q.p1.go(n(),900,1.2f)+3.4f*eBody*eBody*q.am.go(n(),105,.8f);   // 枝葉、草皮、翻板帶風、人著地
    q.br=q.br*.9985f+n()*.02f;x+=.10f*swell*q.br+.010f*swell*q.le.go(n(),3800,1.4f);   // 遠處車流、樹葉
    o[i*2+c]=tanhf(x*.55f)*ga;}}}
 void start(){pipe=popen("exec pacat --raw --format=s16le --rate=48000 --channels=2 --latency-msec=50 --client-name='Moon skate' 2>/dev/null","w");if(!pipe)return;fcntl(fileno(pipe),F_SETPIPE_SZ,4096);setvbuf(pipe,nullptr,_IONBF,0);run=true;
  th=thread([this]{vector<float> f(960);vector<int16_t> b(960);while(run){fill(f.data(),480);for(int i=0;i<960;i++)b[i]=int16_t(f[i]*32000);if(fwrite(b.data(),2,960,pipe)!=960)break;}});}
 ~Sound(){run=false;if(th.joinable())th.join();if(pipe)pclose(pipe);}
};
// 自動滑行（--ride、--bench 用）：沿影片路線倒著從 R9 滑下廣場，再上南側坡道
struct Pilot{   // 自動駕駛：沿 way 滑，轉彎前減速，終點煞停
 vector<P2> way;size_t i=1;float vmax=3.9f;bool done=false;
 void drive(const Ride&r,float&steer,bool&push,bool&brake){float ah=.85f+.36f*fabsf(r.v);while(i+1<way.size()&&(hypotf(way[i][0]-r.p.x,way[i][1]-r.p.z)<ah||hypotf(way[i+1][0]-r.p.x,way[i+1][1]-r.p.z)<hypotf(way[i][0]-r.p.x,way[i][1]-r.p.z)))i++;
  float a=atan2f(way[i][0]-r.p.x,-(way[i][1]-r.p.z))/deg-r.head;a-=360*roundf(a/360);steer=clamp(a/13,-1.f,1.f);
  float bend=0;if(i+1<way.size()){float h0=atan2f(way[i+1][0]-way[i][0],-(way[i+1][1]-way[i][1]));for(size_t k=i+1;k+1<way.size()&&k<i+9;k++){float h=atan2f(way[k+1][0]-way[k][0],-(way[k+1][1]-way[k][1]))-h0;bend=max(bend,fabsf(remainderf(h,TAU)));}}
  float lim=vmax-1.9f*sat((max(bend,fabsf(a)*deg)-.35f)/.9f);bool end=i+3>=way.size();done=end&&fabsf(r.v)<.05f;push=!end&&r.v<lim-.5f&&fabsf(a)<50;brake=end||r.v>lim+.7f;}
};
