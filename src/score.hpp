#pragma once
// 連段計分與地點挑戰（只看滑板的事件，不影響物理，也不影響畫面以外的東西）
// ── 分數都在這裡 ──
struct ScoreTune{
 float grace=.55f;                        // 落地後多久內接上手動平衡或再起跳，連段還算數（秒）
 float flip[6]={300,300,250,250,800,850}; // Kickflip、Heelflip、Shove-it、Frontside Shove-it、360 Flip、Laser Flip
 float grab=200,grabS=250,ollie=80,wall=350,drop=260;   // 抓板與每秒加分、Ollie、貼牆、落差每公尺
 float grind=150,grindM=80,manual=80,manualM=35;        // 磨邊與手動平衡：起手分、每公尺加分
 float spin[4]={0,150,450,900},decay=.72f,floor_=.25f;  // 轉 180／360／540；同一招最近每出現一次打的折、最低幾折
 int memory=12,maxMult=10;                              // 記最近幾招；倍數上限
}ST;
struct Score{
 struct It{string key,name;float pts=0;bool open=false;};vector<It> combo;deque<string> hist;double total=0,best=0;float grace=0;int air0=0;bool rail=false,inAir=false,popd=false;float y0=0,popH=0;V p0{};
 // 結算後留在畫面上的那一行
 string shownName;double shownPts=0;float shownT=9;bool shownBad=false;float tr0=0;int lastN=0;double lastPts=0;vector<string> lastKeys;bool settled=false,lost=false;
 struct Done{string key;float amt;V from,at;int half;bool rail=false;};vector<Done> fresh;   // 這一格完成的動作，給地點挑戰看
 void reset(){combo.clear();grace=0;inAir=false;popd=false;air0=0;shownT=9;}
 float fade(const string&k)const{float f=1;for(auto&q:hist)if(q==k)f*=ST.decay;return max(ST.floor_,f);}
 void add(const string&k,const string&n,float p,bool open=false){float f=fade(k);combo.push_back({k,n,p*f,open});hist.push_back(k);while(int(hist.size())>ST.memory)hist.pop_front();}
 double sum()const{double s=0;for(auto&c:combo)s+=c.pts;return s;}int mult()const{return clamp(int(combo.size()),1,ST.maxMult);}
 string names(size_t lim=5)const{string s;size_t n=combo.size(),a=n>lim?n-lim:0;if(a)s="… ";for(size_t i=a;i<n;i++)s+=(i>a?"  +  ":"")+combo[i].name;return s;}
 void settle(){if(combo.empty())return;double t=floor(sum()/10)*10*mult();total+=t;best=max(best,t);shownName=names();shownPts=t;shownT=0;shownBad=false;settled=true;lastN=combo.size();lastPts=t;lastKeys.clear();for(auto&c:combo)lastKeys.push_back(c.key);combo.clear();}
 void fail(){if(!combo.empty()){shownName=names();shownPts=0;shownT=0;shownBad=true;}combo.clear();lost=true;}
 void note(const Ride&r,float dt){settled=lost=false;fresh.clear();shownT+=dt;bool landed=false;
  for(auto&e:r.evs)switch(e.t){
   case EV_POP:if(!combo.empty()&&combo.back().open&&combo.back().key.find("Manual")!=string::npos)fresh.push_back({"手動",r.travel-tr0,r.p,r.p,0});close();inAir=true;popd=true;air0=combo.size();y0=r.p.y;p0=r.p;popH=e.a?0:e.f;break;
   case EV_CATCH:if(e.a>=0&&e.a<6){add(TRICK[e.a],TRICK[e.a],ST.flip[e.a]);fresh.push_back({TRICK[e.a],1,p0,r.p,0});}break;
   case EV_GRAB:add(TRICK[e.a],TRICK[e.a],ST.grab,true);fresh.push_back({"抓板",1,p0,r.p,0});break;
   case EV_SPIN:{int h=min(3,abs(e.a));string d=to_string(h*180);float p=ST.spin[h];int k=-1;for(int i=air0;i<int(combo.size());i++)if(combo[i].key.find("lip")!=string::npos||combo[i].key.find("Shove")!=string::npos||combo[i].key.find("抓板")!=string::npos)k=i;
     if(k>=0){combo[k].name=d+" "+combo[k].name;combo[k].pts+=p*fade(d);hist.push_back(d);}else add(d,"轉身 "+d,p);fresh.push_back({"轉身",float(h*180),p0,r.p,h});break;}
   case EV_GRIND:close();rail=e.f==GR_RAIL;add(TRICK[e.a],TRICK[e.a],ST.grind,true);tr0=r.travel;inAir=false;fresh.push_back({"上緣",float(e.a),p0,r.p,0});break;
   case EV_GOFF:close();fresh.push_back({TRICK[e.a],e.f,p0,r.p,0,rail});y0=r.p.y;p0=r.p;air0=combo.size();break;
   case EV_MAN:close();add(TRICK[e.a],TRICK[e.a],ST.manual,true);tr0=r.travel;break;
   case EV_MOFF:{float L=r.travel-tr0;if(e.a){if(!combo.empty()&&combo.back().open)combo.pop_back();}else fresh.push_back({"手動",L,r.p,r.p,0});close();grace=ST.grace;break;}
   case EV_WALL:add("貼牆","貼牆",ST.wall);fresh.push_back({"貼牆",1,r.p,r.p,0});break;
   case EV_BAIL:fail();inAir=false;popd=false;break;
   case EV_LAND:landed=true;close();if(popd){float d=y0-r.p.y;char b[40];if(int(combo.size())==air0&&popH>.42f&&d<.45f)add("Ollie","Ollie",ST.ollie);if(d>=.45f){snprintf(b,40,"跳落差 %.1f 公尺",d);add("落差",b,ST.drop*d);fresh.push_back({"落差",d,p0,r.p,0});}}inAir=popd=false;grace=ST.grace;break;}
  if(!combo.empty()&&combo.back().open){It&c=combo.back();float f=fade(c.key)/ST.decay;f=min(1.f,f);if(r.mode==GRIND)c.pts+=fabsf(r.v)*dt*ST.grindM*f;else if(r.man)c.pts+=fabsf(r.v)*dt*ST.manualM*f;else if(r.grabHeld)c.pts+=dt*ST.grabS*f;}
  if((r.mode==ROLL||r.mode==FOOT)&&!r.man&&!landed){grace-=dt;if(grace<=0&&!combo.empty())settle();}(void)landed;}
 void close(){for(auto&c:combo)c.open=false;}
};
// 地點挑戰：每處一個小目標。做到就打勾，記在 save/goals.txt（不進 git）
enum GoalT{G_GRIND,G_RAIL,G_SLIDE,G_DROP,G_SPIN,G_GRAB,G_MAN,G_COMBO};
struct Goal{const char*id,*place,*what;int type;float x,z,r,arg;};
const Goal GOALS[]={
 {"xmas","聖誕樹廣場","一次磨花台邊 5 公尺",G_GRIND,21.5f,184,15,5},
 {"seats","階梯座位","從座位平台往下跳",G_DROP,13.5f,150.5f,9,.6f},
 {"tree","大樹花台","板身打橫磨 2 公尺",G_SLIDE,9.5f,132,12,2},
 {"doll","充氣娃娃廣場","空中轉 360 落地",G_SPIN,16.5f,94,15,360},
 {"ramp","長坡道","磨扶手 6 公尺",G_RAIL,6,63,13,6},
 {"moon","月亮前","抓板跳過去",G_GRAB,-1.5f,-4,13,1},
 {"trees","樹陣廣場","手動平衡滑 8 公尺",G_MAN,-6.5f,-79,14,8},
 {"stairs","大階梯","從最上面跳下去",G_DROP,-7.4f,-105.5f,6,1.0f},
 {"arch","燈飾拱廊","手動平衡滑 15 公尺",G_MAN,-13.5f,-128,20,15},
 {"seven","25 巷口","跳過七階",G_DROP,-24.5f,-167.5f,7,.9f},
 {"rail","汽水瓶花台","磨完整條長扶手",G_RAIL,-21.8f,-181,13,15},
 {"stand","看台","從平台頂跳下去",G_DROP,-37,-249.5f,8,.9f},
 {"finish","雙連站","一次連段接三招",G_COMBO,-46,-298,16,3}};
const int NGOAL=sizeof GOALS/sizeof*GOALS;
struct Goals{bool done[NGOAL]{};int near_=-1;float show=0,flash=9;int last=-1;string file;
 void load(const string&f){file=f;ifstream i(f);string s;while(i>>s)for(int k=0;k<NGOAL;k++)if(s==GOALS[k].id)done[k]=true;}
 int count()const{int n=0;for(bool b:done)n+=b;return n;}
 void save()const{if(file.empty())return;error_code e;filesystem::create_directories(filesystem::path(file).parent_path(),e);ofstream o(file);for(int k=0;k<NGOAL;k++)if(done[k])o<<GOALS[k].id<<"\n";}
 vector<Score::Done> pend;   // 空中做到的先記著，平安落地才算
 static bool in(const Goal&g,V p){return hypotf(p.x-g.x,p.z-g.z)<g.r;}
 bool hit(const Goal&g,const Score::Done&d)const{if(!in(g,d.at)&&!in(g,d.from))return false;const string&k=d.key;auto T=[&](int t){return k==TRICK[t];};bool sl=T(T_BOARD)||T(T_NOSE)||T(T_TAIL);
  switch(g.type){case G_RAIL:if(!d.rail)return false;case G_GRIND:return (sl||T(T_5050)||T(T_NOSEG2)||T(T_FIVEO))&&d.amt>=g.arg;case G_SLIDE:return sl&&d.amt>=g.arg;case G_DROP:return k=="落差"&&d.amt>=g.arg&&in(g,d.from);case G_SPIN:return k=="轉身"&&d.amt>=g.arg;case G_GRAB:return k=="抓板";case G_MAN:return k=="手動"&&d.amt>=g.arg;}return false;}
 void win(int k){if(done[k])return;done[k]=true;last=k;flash=0;save();}
 void note(const Score&s,const Ride&r,float dt){flash+=dt;for(auto&d:s.fresh)pend.push_back(d);if(s.lost)pend.clear();
  if(r.mode==ROLL){for(auto&d:pend)for(int k=0;k<NGOAL;k++)if(!done[k]&&hit(GOALS[k],d))win(k);pend.clear();}
  if(s.settled)for(int k=0;k<NGOAL;k++)if(GOALS[k].type==G_COMBO&&!done[k]&&in(GOALS[k],r.p)&&s.lastN>=GOALS[k].arg)win(k);
  int n=-1;float bd=1e9f;for(int k=0;k<NGOAL;k++){float d=hypotf(r.p.x-GOALS[k].x,r.p.z-GOALS[k].z);if(d<GOALS[k].r+(k==near_?4.f:1.f)&&d<bd)bd=d,n=k;}if(n!=-1){if(near_!=n&&show>.05f)show=max(0.f,show-dt*5);else{near_=n;show=min(1.f,show+dt*3);}}else show=max(0.f,show-dt*2);}
};
