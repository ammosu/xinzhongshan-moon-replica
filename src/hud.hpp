#pragma once
// 畫面疊字：直接畫在輸出畫面上（算圖結束之後），不進場景、不影響曝光與截圖。H 操作表、U 全部隱藏
struct Hud{
 bool on=true,help=false;float tip=0;
 struct Gl{int w=0,h=0,l=0,t=0;float adv=0;vector<unsigned char> a,s;int pad=0;};map<u32,Gl> cache;   // s：字的柔影，亮鋪面上才讀得清楚
 u32*px=nullptr;int W=0,H=0;bool bgr=false;float k=1;
 void begin(u32*p,int w,int h,bool b){px=p;W=w;H=h;bgr=b;k=h/720.f;}
 void mix(int x,int y,int c,float a){if(x<0||y<0||x>=W||y>=H||a<=.003f)return;u32&q=px[y*W+x];int r=(c>>16)&255,g=(c>>8)&255,b=c&255;if(bgr)swap(r,b);auto m=[&](int s,int v){int o=(q>>s)&255;return u32(int(o+(v-o)*min(1.f,a)+.5f))<<s;};q=m(0,r)|m(8,g)|m(16,b)|0xff000000u;}
 const Gl& glyph(int f,int sz,unsigned code){u32 key=u32(f)<<26^u32(sz)<<20^code;auto it=cache.find(key);if(it!=cache.end())return it->second;Gl&g=cache[key];auto F=font(f);FT_Set_Pixel_Sizes(F,0,sz);if(FT_Load_Char(F,code,FT_LOAD_RENDER))return g;auto s=F->glyph;auto&b=s->bitmap;g.pad=max(2,sz/8);g.w=b.width+2*g.pad;g.h=b.rows+2*g.pad;g.l=s->bitmap_left-g.pad;g.t=s->bitmap_top+g.pad;g.adv=s->advance.x/64.f;g.a.assign(g.w*g.h,0);
  for(unsigned y=0;y<b.rows;y++)for(unsigned x=0;x<b.width;x++)g.a[(y+g.pad)*g.w+x+g.pad]=b.buffer[y*b.pitch+x];g.s=g.a;int r=max(1,g.pad/2);for(int n=0;n<2;n++){vector<unsigned char> o(g.s.size());for(int y=0;y<g.h;y++)for(int x=0;x<g.w;x++){int v=0;for(int j=-r;j<=r;j++)for(int i=-r;i<=r;i++){int X=x+i,Y=y+j;if(X>=0&&Y>=0&&X<g.w&&Y<g.h)v+=g.s[Y*g.w+X];}o[y*g.w+x]=min(255,v/((2*r+1)*(2*r+1)));}g.s=o;}return g;}
 static unsigned next(const string&s,size_t&i){unsigned c=(unsigned char)s[i++];if(c>=192){int n=c<224?1:c<240?2:3;c&=127>>(n+1);for(int j=0;j<n&&i<s.size();j++)c=(c<<6)|(s[i++]&63);}return c;}
 float width(int f,float sz,const string&s){float x=0;for(size_t i=0;i<s.size();)x+=glyph(f,int(sz*k+.5f),next(s,i)).adv;return x/k;}
 // x、y 用 720p 的座標；al 0 靠左、.5 置中、1 靠右；y 是字的基線
 float text(float x,float y,float sz,const string&s,int c,float a=1,int f=HEI_MED,float al=0){if(a<=.01f||s.empty())return x;int z=int(sz*k+.5f);x-=width(f,sz,s)*al;for(int pass=0;pass<2;pass++){float u=x*k;for(size_t i=0;i<s.size();){auto&g=glyph(f,z,next(s,i));int X=int(u+.5f)+g.l,Y=int(y*k+.5f)-g.t;auto&m=pass?g.a:g.s;if(!m.empty())for(int j=0;j<g.h;j++)for(int q=0;q<g.w;q++)if(int v=m[j*g.w+q])mix(X+q,Y+j+(pass?0:1),pass?c:0x0a0c10,a*(pass?v/255.f:min(1.f,v/255.f*1.7f)*.62f));u+=g.adv;}}return x+width(f,sz,s);}
 void bar(float x0,float y0,float x1,float y1,int c,float a,float r=0){float X0=x0*k,Y0=y0*k,X1=x1*k,Y1=y1*k,R=min(r*k,min(X1-X0,Y1-Y0)*.5f);for(int y=int(Y0)-1;y<=int(Y1)+1;y++)for(int x=int(X0)-1;x<=int(X1)+1;x++){float px_=x+.5f,py=y+.5f,dx=max(max(X0+R-px_,px_-(X1-R)),0.f),dy=max(max(Y0+R-py,py-(Y1-R)),0.f),d=R>0?hypotf(dx,dy)-R:max(max(X0-px_,px_-X1),max(Y0-py,py-Y1));mix(x,y,c,a*sat(.5f-d));}}
 static string num(double v){char b[40];snprintf(b,40,"%.0f",v);string s=b,o;int n=s.size();for(int i=0;i<n;i++){o+=s[i];if((n-i-1)%3==0&&i<n-1)o+=',';}return o;}
 static constexpr int WH=0xf6f7f5,AC=0xffd15c,DIM=0xc9cdd0,BAD=0xf08a74;
 void seg(float x0,float y0,float x1,float y1,float w,int c,float a){x0*=k;y0*=k;x1*=k;y1*=k;w*=k*.5f;for(int y=int(min(y0,y1)-w)-1;y<=int(max(y0,y1)+w)+1;y++)for(int x=int(min(x0,x1)-w)-1;x<=int(max(x0,x1)+w)+1;x++)mix(x,y,c,a*sat(.5f+w-segD(x+.5f,y+.5f,{x0,y0},{x1,y1})));}
 // 小勾或小圈，基線在 y；回傳下一個字的起點
 float box_(float x,float y,float sz,bool d,float a){float r=sz*.36f,cx=x+r+1,cy=y-sz*.36f;for(int p=0;p<2;p++){float o=p?0:1.f;int c=p?(d?AC:WH):0x0a0c10;float al=a*(p?1:.45f);if(d){seg(cx-r*.8f,cy+o,cx-r*.15f,cy+r*.7f+o,sz*.13f,c,al);seg(cx-r*.15f,cy+r*.7f+o,cx+r,cy-r*.7f+o,sz*.13f,c,al);}else{const int n=20;for(int i=0;i<n;i++){float u=TAU*i/n,v=TAU*(i+1)/n;seg(cx+r*.8f*cosf(u),cy+r*.8f*sinf(u)+o,cx+r*.8f*cosf(v),cy+r*.8f*sinf(v)+o,sz*.09f,c,al*.9f);}}}return x+2*r+sz*.45f;}
 // 平衡指示：細軌與一個點，快倒時變色
 void balance(float b,float a){float cx=640,y=628,w=58,t=sat((fabsf(b)-.45f)/.45f);int c=mixc(WH,BAD,t);bar(cx-w,y-1.2f,cx+w,y+1.2f,0x101316,a*.55f,1.2f);bar(cx-w,y-.8f,cx+w,y+.8f,DIM,a*.75f,.8f);bar(cx-.8f,y-5,cx+.8f,y+5,DIM,a*.8f,.8f);float x=cx+clamp(b,-1.f,1.f)*w;bar(x-5,y-5,x+5,y+5,0x101316,a*.5f,5);bar(x-4,y-4,x+4,y+4,c,a,4);}
 struct Row{const char*k,*t;};
 void table(const vector<Row>&r,const char*title,float x,float y,float w,float kw){bar(x,y,x+w,y+44+r.size()*22.f,0x0d1013,.62f,8);text(x+18,y+27,15,title,AC,1,HEI_BLACK);float q=y+52;for(auto&e:r){text(x+18,q,13,e.k,WH,1,HEI_MED);text(x+18+kw,q,13,e.t,DIM,1,HEI_MED);q+=22;}}
 float bal=0,balA=0,sc=0;
 void skate(const Score&s,const Goals&g,const Ride&r,float dt){tip+=dt;bool b=r.mode==GRIND||r.man;balA+=((b?1.f:0.f)-balA)*(1-expf(-dt*(b?18:9)));if(b)bal=r.bal;if(!on)return;
  const float L=36,B=684;
  // 左下：招式與分數
  if(!s.combo.empty()){text(L,B-34,16,s.names(),WH,.95f);float x=text(L,B,30,num(floor(s.sum()/10)*10),WH,1,LATO_BLACK);if(s.mult()>1)text(x+10,B,21,"×"+to_string(s.mult()),AC,1,LATO_BLACK);}
  else if(s.shownT<2.4f){float a=sat((2.4f-s.shownT)/.7f);text(L,B-34,16,s.shownName,s.shownBad?DIM:WH,a*(s.shownBad?.6f:.95f));if(s.shownBad)text(L,B-2,19,"摔了，不算分",BAD,a,HEI_MED);else text(L,B,30+4*sat(1-s.shownT*5),num(s.shownPts),AC,a,LATO_BLACK);}
  // 右下：速度與總分
  float R=1280-36;float w=width(HEI_MED,13,"km/h");text(R,B,13,"km/h",DIM,.95f,HEI_MED,1);text(R-w-6,B,30,to_string(int(fabsf(r.v)*3.6f+.5f)),WH,1,LATO_BLACK,1);if(s.total>0)text(R,B-36,15,num(s.total),DIM,.95f,LATO,1);
  if(balA>.02f)balance(bal,balA);
  // 左上：附近的地點挑戰
  float y=50;if(g.flash<3.2f&&g.last>=0){float a=sat(g.flash*6)*sat((3.2f-g.flash)/.6f);auto&q=GOALS[g.last];float x=box_(L,y,19,true,a);x=text(x,y,18,string(q.place)+"　"+q.what,WH,a);text(x+14,y,15,to_string(g.count())+" / "+to_string(NGOAL),AC,a,LATO_BLACK);}
  else if(g.show>.02f&&g.near_>=0){auto&q=GOALS[g.near_];bool d=g.done[g.near_];float a=g.show*(d?.6f:1.f);float x=box_(L,y,17,d,a);text(x,y,16,string(q.place)+"　"+q.what,WH,a);}
  if(help){table({{"W","蹬地；到樓梯會下板用走的"},{"S","煞車；停住再按是倒退"},{"A  D","轉彎；空中轉身；平衡"},{"空白鍵","按住蓄力，放開起跳"},{"空中 Q  E","Kickflip、Heelflip"},{"空中 S + Q  E","Shove-it"},{"空中 W + Q  E","360 Flip、Laser Flip"},{"G 或右鍵","抓板，落地前放開"},{"地上 Q  E","手動平衡：抬前輪、抬後輪"},{"靠近邊緣跳","磨邊；側身是橫著磨"},{"貼近牆再按跳","貼牆"},{"R","回到起點；Shift + R 設起點"},{"X","換腳"},{"C  F","切換視角、視線回正"},{"1–9","跳到地標；Tab ] 往北，[ 往南"},{"T","道具收放"},{"B","下板走路"},{"U","隱藏所有畫面文字"},{"M  -  =","靜音、音量"},{"P  Esc","截圖、離開"}},"操作",36,92,316,104);
   float x=1004,yy=92;bar(x,yy,x+240,yy+44+NGOAL*36.f,0x0d1013,.62f,8);text(x+18,yy+27,15,"地點挑戰",AC,1,HEI_BLACK);text(x+222,yy+27,14,to_string(g.count())+" / "+to_string(NGOAL),AC,1,LATO_BLACK,1);float q=yy+54;for(int i=0;i<NGOAL;i++){float u=box_(x+18,q+4,16,g.done[i],g.done[i]?1:.7f);text(u,q-3,12,GOALS[i].place,DIM,.9f);text(u,q+13,13,GOALS[i].what,WH,g.done[i]?.65f:1);q+=36;}}
  else if(tip<7)text(640,B,14,"H  操作表",DIM,sat(tip*2)*sat((7-tip)),HEI_MED,.5f);}
 void walk(float dt){tip+=dt;if(!on)return;if(help)table({{"W A S D","走路"},{"Shift","快走"},{"滑鼠","看四周；點一下視窗鎖定"},{"方向鍵","轉頭"},{"B","上滑板"},{"1–9","跳到地標；Tab ] 往北，[ 往南"},{"U","隱藏所有畫面文字"},{"P  Esc","截圖、離開"}},"操作",36,92,316,96);else if(tip<7)text(640,684,14,"H  操作表",DIM,sat(tip*2)*sat((7-tip)),HEI_MED,.5f);}
};
