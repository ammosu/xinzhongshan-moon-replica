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
struct Ride{
 static constexpr float G=9.81f;
 V p{};float head=0,v=0,lean=0,vy=0,yawRate=0,bump=0,pushT=0,travel=0,hop=0,shock=0;bool air=false,hold=false; // head 方位（度），v 前進速度，lean -1..1
 bool evPush=false,evPop=false,evLand=false,evHit=false,scrape=false;
 V fwd()const{return {sinf(head*deg),0,-cosf(head*deg)};}
 void place(const Walkable&g,V q,float yaw){*this=Ride{};p=g.nearest({q.x,0,q.z});p.y=g.height(p.x,p.z);head=yaw;}
 void step(const Walkable&g,float dt,float steer,bool push,bool brake,bool jump){
  evPush=evPop=evLand=evHit=false;V f=fwd();float sl=(g.height(p.x+f.x*.3f,p.z+f.z*.3f)-g.height(p.x-f.x*.3f,p.z-f.z*.3f))/.6f;sl=clamp(sl,-.35f,.35f);
  float gy0=g.height(p.x,p.z);scrape=false;
  if(!air){
   float a=-G*sl/sqrtf(1+sl*sl),fr=.105f+.010f*v*v;                 // 重力沿坡分量；滾動阻力＋風阻
   pushT=max(0.f,pushT-dt);if(push&&pushT<=0&&v<4.3f&&!brake){pushT=v<1?.72f:.95f;evPush=true;}
   if(pushT>.45f&&v<5)a+=(v<1?3.1f:2.4f)*(1-max(0.f,v)/6.2f);         // 蹬地的出力段
   if(!brake)hold=false;else if(v>.05f)hold=true;
   if(brake&&hold){fr+=2.7f;scrape=v>.4f;}else if(brake)a-=1.6f*sat((.9f+v)*2);  // 停住後再按住：慢慢往後推
   if(fabsf(v)<.12f&&!push&&!brake&&pushT<=0&&fabsf(a)<.55f)a=0,fr=2;   // 緩坡上停住時腳踩著地，不會自己溜走
   float nv=v+a*dt;float d=fr*dt;v=fabsf(nv)<=d?0:nv-copysignf(d,nv);v=clamp(v,-3.f,7.5f);
   lean+=(steer-lean)*(1-expf(-dt*5.5f));float k=min(.62f,3.6f/max(.01f,v*v)),piv=sat(1-fabsf(v)/.9f)*75*deg; // 轉彎半徑隨速度放大；幾乎不動時抬前輪原地轉
   yawRate=lean*(v*k+piv);
   if(jump){air=true;evPop=true;vy=2.45f+v*sl;p.y=gy0;}
  }else{vy-=G*dt;lean+=(steer*.4f-lean)*(1-expf(-dt*3));yawRate*=1-dt;}
  head+=yawRate*dt/deg;f=fwd();V b4=p,d=f*(v*dt);
  if(fabsf(v)>1e-4f){V q=p;walkMove(g,q,d);p.x=q.x;p.z=q.z;V m{p.x-b4.x,0,p.z-b4.z};float L=len(m),want=fabsf(v)*dt;travel+=L;
   if(L<want*.97f){float c=L/want;if(c<.55f){evHit=fabsf(v)>.5f;shock=min(1.f,fabsf(v)/4);v=evHit?-v*.18f:0;}   // 正面撞上：彈回一點；擦邊：順著牆轉並掉速
     else{V dir=m/L*copysignf(1.f,v);float e=atan2f(dir.x,-dir.z)/deg-head;e-=360*roundf(e/360);head+=e*min(1.f,dt*9);v*=1-dt*2.2f*(1-c)*4;scrape=true;}}}
  float ny=g.height(p.x,p.z);
  if(air){p.y+=vy*dt;if(p.y<=ny&&vy<0){p.y=ny;air=false;evLand=true;hop=min(1.f,-vy/3);vy=0;}}else p.y=ny;
  shock*=expf(-dt*6);hop*=expf(-dt*7);
 }
 F board(const Walkable&g)const{ // 四輪著地的姿態
  V f=fwd(),r{cosf(head*deg),0,sinf(head*deg)};auto h=[&](float a,float b){return g.height(p.x+f.x*a+r.x*b,p.z+f.z*a+r.z*b);};
  float sf=(h(.18f,0)-h(-.18f,0))/.36f,sr=(h(0,.09f)-h(0,-.09f))/.18f;if(air){sf=sf*.3f+clamp(vy*.17f,-.12f,.40f);sr*=.3f;}
  V a=norm(f+Y*sf),q=norm(r+Y*sr),u=norm(cross(q,a));q=norm(cross(a,u));return {p,q,u,-a};}
 void parts(const Walkable&g,F out[3])const{
  F b=board(g);float tl=-lean*9*deg,st=lean*7;                       // 板面往內側傾，前後輪架反向轉
  V piv{0,.055f,0};F t{{},{cosf(tl),sinf(tl),0},{-sinf(tl),cosf(tl),0},Z};t.o=piv-t.vec(piv);out[0]=b*t;
  out[1]=b*yaw(st,{0,0,-.18f});out[2]=b*yaw(180-st,{0,0,.18f});}
};
// 跟著滑板的鏡頭：第一人稱與低機位跟拍
struct RideCam{
 float hd=0,roll=0,fov=68,y=0,sh=0,pushDip=0;V cp{};bool init=true;float look=0,pitch=-11;bool chase=false;
 void reset(){init=true;look=0;pitch=chase?-9:-11;}
 F get(const Ride&r,const Walkable&g,float dt,float base,float&fovOut){
  if(init){hd=r.head;y=r.p.y;roll=0;fov=base;}
  float e=r.head-hd;e-=360*roundf(e/360);hd+=e*(1-expf(-dt*(chase?4.2f:9)));y+=(r.p.y-y)*(1-expf(-dt*(r.air?30:16)));
  float body=atanf(r.v*r.yawRate/9.81f);roll+=((chase?.22f:.42f)*body-roll)*(1-expf(-dt*6));fov+=(base+(chase?6:0)+clamp((fabsf(r.v)-2)*1.7f,0.f,7.f)-fov)*(1-expf(-dt*2.5f));fovOut=fov;
  float dip=r.pushT>.45f?.045f:0;pushDip+=(dip-pushDip)*(1-expf(-dt*7));sh+=dt*(6+3.1f*fabsf(r.v));
  float am=r.air?0:min(1.f,fabsf(r.v)/5),jy=am*.0016f*(sinf(sh*7.1f)+.6f*sinf(sh*11.7f+1)),jr=am*.05f*sinf(sh*5.3f+2);       // 洗石子路面的細震
  float yw=(hd+look)*deg,pt=pitch*deg-r.shock*.05f;V d{sinf(yw)*cosf(pt),sinf(pt),-cosf(yw)*cosf(pt)},rt{cosf(yw),0,sinf(yw)},up=cross(rt,d),o;
  V side{cosf(hd*deg),0,sinf(hd*deg)};
  if(!chase)o=V{r.p.x,y+1.60f-pushDip-.10f*r.hop+jy,r.p.z}+side*(sinf(body)*.42f);
  else{V bk{-sinf(yw),0,cosf(yw)};float D=1.75f;V c{r.p.x,0,r.p.z};float s=D;for(float t=.3f;t<=D;t+=.05f){V q=c+bk*t;int k=g.at(q.x,q.z);if(k<0||(g.block[k]&1)){s=max(.75f,t-.12f);break;}}
   static float sd=D;if(init)sd=s;sd+=(s-sd)*(1-expf(-dt*(s<sd?14:3)));V q=c+bk*sd;o={q.x,max(y,g.height(q.x,q.z))+.62f+jy*.5f-min(0.f,sinf(pt))*.9f-.14f,q.z};}
  init=false;float a=roll+jr*deg;return {o,rt*cosf(a)-up*sinf(a),up*cosf(a)+rt*sinf(a),-d};}
};
// 聲音：滾動、起跳、落地用 assets/sound/ 的實錄（CC0）；蹬地、煞車、風和遠處車流是濾過的雜訊。缺錄音檔時全部退回合成
struct Sound{
 static constexpr int SR=48000;std::atomic<float> speed{0},scrape{0},gain{.33f};std::atomic<bool> air{false},on{true};std::atomic<int> push{0},pop{0},land{0},hit{0};
 int d1=0,d2=0,d3=0,d4=0;float sp=0,sc=0,ga=0,ai=0;uint64_t s=88172645463325252ull;std::atomic<bool> run{false};thread th;FILE* pipe=nullptr;
 struct BP{float a=0,b=0;float go(float x,float f,float q){float g=2*sinf(PI*min(f,9000.f)/SR);float h=x-a-q*b;b+=g*h;a+=g*b;return b*q;}}; // 狀態變數帶通
 struct Ch{BP r1,r2,r3,w,am,le,p1,c1,c2;float br=0,gr=0,tick=0;}ch[2];float ePush=0,eC=0,eT=0,eT2=0;int second=-1;float swell=.5f,sw=.5f;
 vector<float> wRoll,wPop,wLand;double rp=0;size_t pp=1u<<30,lp=1u<<30;float lg=1,lpf[2]{};
 static vector<float> wav(const char*f){vector<float> o;ifstream i(string("assets/sound/")+f,ios::binary);if(!i)return o;i.seekg(44);int16_t v;while(i.read((char*)&v,2))o.push_back(v/32768.f);return o;} // 固定 48 kHz 單聲道 16 位元
 Sound():wRoll(wav("roll.wav")),wPop(wav("pop.wav")),wLand(wav("land.wav")){if(wRoll.empty()||wPop.empty()||wLand.empty()){wRoll.clear();cerr<<"找不到 assets/sound，改用合成聲\n";}}
 float n(){s^=s<<13;s^=s>>7;s^=s<<17;return float(int32_t(s>>32))*4.6566e-10f;}
 void note(const Ride&r){speed=fabsf(r.v);scrape=r.scrape?1.f:0.f;air=r.air;if(r.evPush)push++;if(r.evPop)pop++;if(r.evLand)land++;if(r.evHit)hit++;}
 void quiet(){speed=0;scrape=0;air=false;}
 void fill(float*o,int N){ // 交錯立體聲
  float ts=speed,tc=scrape,tg=on?gain.load():0,ta=air?1:0;if(push!=d1){d1=push;ePush=1;}if(pop!=d2){d2=pop;if(wRoll.empty()){eC=1;eT=.8f;}else pp=0;}if(land!=d3){d3=land;if(wRoll.empty()){eC=.8f;eT=1;second=int(.021f*SR);}else lp=0;}if(hit!=d4){d4=hit;eT=.9f;eC=.35f;}
  bool rec=!wRoll.empty();size_t RN=wRoll.size();
  for(int i=0;i<N;i++){sp+=(ts-sp)*.0004f;sc+=(tc-sc)*.0008f;ga+=(tg-ga)*.0005f;ai+=(ta-ai)*.004f;if(i%4800==0)sw=.35f+.65f*fabsf(n());swell+=(sw-swell)*.00002f;
   if(second>=0&&second--==0)eC=1;ePush*=.99988f;eC*=.9972f;eT*=.99925f;float roll=(1-ai)*powf(min(sp,7.f)/5,1.25f),k=min(1.f,sp/5);bool tk=fabsf(n())<.0011f*sp;float ta2=tk?fabsf(n()):0;
   float shot=0,rg=0,al=0;if(rec){rp+=.62+.48*k;if(rp>=RN)rp-=RN;rg=(1-ai)*powf(min(sp,7.f)/5,.85f)*sat(sp*3)*1.05f;al=1-expf(-TAU*(900+8500*k*k)/SR);if(pp<wPop.size())shot+=.55f*wPop[pp++];if(lp<wLand.size())shot+=.75f*wLand[lp++];}
   for(int c=0;c<2;c++){Ch&q=ch[c];float w=n();q.gr+=(fabsf(n())-q.gr)*(.004f+.02f*k);float rough=.55f+1.1f*q.gr;q.tick=q.tick*.985f+ta2*(.6f+.4f*fabsf(n()));
    float x=rec?0:roll*rough*(1.5f*q.r1.go(w,150+90*k,.9f)+.95f*q.r2.go(w,520+700*k,1.1f)+.34f*q.r3.go(w,2300+2600*k,1.2f))+roll*.5f*q.tick*n();
    if(rec){double u=rp+c*RN*.5;if(u>=RN)u-=RN;size_t j=size_t(u);float fr=float(u-j),y=ler(wRoll[j],wRoll[(j+1)%RN],fr);lpf[c]+=al*(y-lpf[c]);x=rg*2.6f*lpf[c]+shot;}   // 左右聲道取錄音的不同位置；愈快播得愈快、愈亮
    x+=.30f*k*k*q.w.go(n(),420+500*k,1.3f);                                          // 風
    x+=.30f*sinf(PI*min(1.f,(1-ePush)*2.2f))*ePush*(ePush>.02f)*q.p1.go(n(),1900,1.4f)+.42f*sc*k*q.c2.go(n(),2600,1.3f); // 蹬地、煞車鞋底摩擦
    x+=1.5f*eC*eC*q.c1.go(n(),1500,1.1f)+1.6f*eT*q.am.go(n(),170,.8f);                 // 木板敲地
    q.br=q.br*.9985f+n()*.02f;x+=.10f*swell*q.br+.010f*swell*q.le.go(n(),3800,1.4f);   // 遠處車流、樹葉
    o[i*2+c]=tanhf(x*.55f)*ga;}}}
 void start(){pipe=popen("exec pacat --raw --format=s16le --rate=48000 --channels=2 --latency-msec=50 --client-name='Moon skate' 2>/dev/null","w");if(!pipe)return;fcntl(fileno(pipe),F_SETPIPE_SZ,4096);setvbuf(pipe,nullptr,_IONBF,0);run=true;
  th=thread([this]{vector<float> f(960);vector<int16_t> b(960);while(run){fill(f.data(),480);for(int i=0;i<960;i++)b[i]=int16_t(f[i]*32000);if(fwrite(b.data(),2,960,pipe)!=960)break;}});}
 ~Sound(){run=false;if(th.joinable())th.join();if(pipe)pclose(pipe);}
};
// 自動滑行（--ride、--bench 用）：沿影片路線倒著從 R9 滑下廣場，再上南側坡道
struct Pilot{
 vector<P2> way{{-8.6f,-44},{-8.6f,-40},{-8.55f,-36},{-8.5f,-32},{-8.35f,-28},{-8.35f,-25},{-7.9f,-22},{-6.6f,-19.2f},{-4.6f,-16.3f},{-2.7f,-13},{-1.3f,-9.3f},{-.4f,-5},{-.1f,-1},{.5f,2.5f},{1.9f,5.8f},{3.9f,8.8f},{5.0f,12.4f},{5.6f,16.5f},{6.0f,20},{6.1f,24}};size_t i=1;
 void drive(const Ride&r,float&steer,bool&push,bool&brake){float ah=1.0f+.45f*fabsf(r.v);while(i+1<way.size()&&hypotf(way[i][0]-r.p.x,way[i][1]-r.p.z)<ah)i++;
  float a=atan2f(way[i][0]-r.p.x,-(way[i][1]-r.p.z))/deg-r.head;a-=360*roundf(a/360);steer=clamp(a/16,-1.f,1.f);bool end=r.p.z>20.2f;push=!end&&r.v<3.1f;brake=end;}
};
