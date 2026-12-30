#pragma once
// 褐色磁磚樓：南面 27.1 m、西面 12 m。沿面距離與高度由 30、200、600、640、1085 五格交會得出（誤差約 0.1 m）
void brownTower(){
 Local pose(F{{1.6073f,.0822f,.4537f},{1.00744f,0,-.02283f},{0,1.0184f,0},{.02283f,0,1.00744f}}); // 用 23 格局部對位求得的整棟修正：轉 1.3°、放大 0.8％、略後移
 M w=mt(0x968072,.85f,5,.225f,.06f,.18f,.09f),tr=mt(0x6d5b4e,.85f,4,.4f),st=mt(0x776659,.8f,5,1.15f,.98f,.30f,.05f),pl=mt(0xa8968a,.8f,4,.3f),dk=mt(0x1c1917,.8f),fr=mt(0x3c3632,.5f),rl=mt(0x24211f,.6f),bk=mt(0x5e4a3b,.9f,5,.24f,.07f,.2f,.1f),cl=mt(0x8a7f74,.8f);
 const V e=norm(V{.98655f,0,-.16347f}),O{10,0,-60.46f};const float fl=3.345f,Y0=9.3f;int k0=0;
 // 帶框的窗：o 為外框；深色鐵窗欄在下半
 auto rail=[&](float x0,float x1,float y,float h,float z){for(float x=x0+.05f;x<x1;x+=.115f)bounds({x,y,z},{x+.022f,y+h,z+.022f},rl);bounds({x0,y+h,z-.01f},{x1,y+h+.05f,z+.045f},rl);};
 auto trim=[&](const Op&o,float d,float p){bounds({o.x0-d,o.y0-d,-.02f},{o.x1+d,o.y0,p*1.25f},tr);bounds({o.x0-d,o.y1,-.02f},{o.x1+d,o.y1+d,p},tr);bounds({o.x0-d,o.y0,-.02f},{o.x0,o.y1,p},tr);bounds({o.x1,o.y0,-.02f},{o.x1+d,o.y1,p},tr);};
 auto win=[&](const Op&o,bool big){Seed sd(3000+k0++);pane(o.x0,o.y0,o.x1,o.y1,-.24f,glassM(.62f,.09f),fr,big?3:2,1,.07f,.06f);rail(o.x0,o.x1,o.y0+.02f,big?.62f:.55f,big?-.02f:.02f);};
 auto bal=[&](const Op&o){Seed sd(3300+k0++);M in_=rnd()<.5f?bk:mt(0x4a3e36,.9f,4,.3f);bounds({o.x0-.3f,o.y0-.05f,-1.75f},{o.x1+.3f,o.y0+.02f,0},tr);bounds({o.x0-.3f,o.y0,-1.8f},{o.x1+.3f,o.y1,-1.75f},in_);for(float x:{o.x0-.02f,o.x1})bounds({x,o.y0,-1.75f},{x+.02f,o.y1,-.3f},bk);bounds({o.x0-.1f,o.y1,-1.75f},{o.x1+.1f,o.y1+.02f,-.3f},bk);pane(o.x0+.4f,o.y0+.1f,o.x1-.5f,o.y1-.25f,-1.72f,glassM(.45f,.08f),fr,3,1,.06f);rail(o.x0,o.x1,o.y0+.03f,.85f,-.06f);
  if(rnd()<.4f){float x=rnd(o.x0+.4f,o.x1-1.2f);bounds({x,o.y0+.9f,-1.1f},{x+rnd(.4f,1.0f),o.y1-.3f,-1.05f},cl);}if(rnd()<.35f){vector<int> lv;for(int i=0;i<2;i++)lv.push_back(hedgeSprig({0x4f6f2c,0x7d8a2e},.09f,16,.22f,3400+i));for(int i=0;i<26;i++)putL(lv[i%2],{rnd(o.x0+.2f,o.x1-.2f),o.y0+rnd(.5f,1.5f),-rnd(.1f,.6f)},norm(rndDir()+Y*.6f+Z*.4f),rnd(.8f,1.5f),rnd(0,TAU),rng());}};
 // 外凸或平齊的一段牆：x0..x1、y0..y1、凸出 d
 auto sect=[&](float x0,float x1,float y0,float y1,float d,vector<Op> op,M m,int kind){Local q(F{{0,0,d},X,Y,Z});holed(x0,y0,x1,y1,.4f+d,op,m);for(auto&o:op){if(o.y0<y0||o.y1>y1)continue;if(kind==2||kind==4)bal(o);else win(o,kind==1);if(kind>2)continue;if(kind)trim(o,kind==2?.17f:.24f,kind==2?.14f:.12f);else{bounds({o.x0-.05f,o.y0-.42f,-.02f},{o.x1+.05f,o.y0-.24f,.13f},pl);bounds({o.x0-.08f,o.y1,-.02f},{o.x1+.08f,o.y1+.16f,.08f},tr);}if(kind==1){float x=(o.x0+o.x1)/2;bounds({x-.12f,o.y0-.52f,-.02f},{x+.12f,o.y0-.24f,.12f},tr);bounds({x-.08f,o.y0-.68f,-.02f},{x+.08f,o.y0-.52f,.07f},tr);}}};
 auto band=[&](float x0,float x1,float y,float h,float d){Local q(F{{0,0,d},X,Y,Z});bounds({x0,y,-.5f},{x1,y+h*.24f,.16f},tr);bounds({x0,y+h*.24f,-.5f},{x1,y+h*.34f,.06f},dk);bounds({x0,y+h*.34f,-.5f},{x1,y+h*.56f,.26f},tr);bounds({x0,y+h*.56f,-.5f},{x1,y+h*.66f,.12f},dk);bounds({x0,y+h*.66f,-.5f},{x1,y+h,.42f},tr);};
 auto top=[&](float x0,float x1,float y,float d){band(x0,x1,y-.75f,.75f,d);Local q(F{{0,0,d},X,Y,Z});for(float x=x0+.2f;x<x1-.1f;x+=.36f)bounds({x,y,.02f},{x+.16f,y+.55f,.20f},pl);bounds({x0,y+.55f,-.05f},{x1,y+.72f,.28f},pl);for(float x=x0;x<x1;x+=2.9f)bounds({x,y,-.02f},{x+.42f,y+.72f,.27f},pl);};
 auto rows=[&](float x0,float x1,float lo,float h,int a,int b){vector<Op> v;for(int k=a;k<=b;k++)v.push_back({x0,Y0+k*fl+lo,x1,Y0+k*fl+lo+h});return v;};
 auto cat=[](vector<Op> a,const vector<Op>&b){a.insert(a.end(),b.begin(),b.end());return a;};
 // 壁龕線：牆角的淺刻線框
 auto niche=[&](float x0,float x1){for(int k=0;k<=9;k++){float y=Y0+k*fl+.1f;bounds({x0,y+2.0f,-.01f},{x1,y+2.10f,.10f},tr);bounds({x0,y,-.01f},{x0+.03f,y+2.0f,.03f},w);bounds({x1-.03f,y,-.01f},{x1,y+2.0f,.03f},w);}for(int k=0;k<11;k++)bounds({.25f,Y0+k*fl-.42f,-.01f},{2.85f,Y0+k*fl-.38f,.012f},tr);};
 {Local l(F{O,e,Y,V{.16347f,0,.98655f}});
  // 角落、凸窗 1、小窗 1、中段陽台、小窗 2、凸窗 2、東端
  sect(.25f,2.9f,5.6f,45,0,{},w,0);niche(1.35f,2.7f);
  {auto b1=rows(3.52f,6.12f,.24f,1.8f,-1,10);b1.push_back({3.52f,2.99f,6.12f,4.82f});sect(2.85f,6.7f,2.15f,45,.5f,b1,w,1);bounds({3.2f,1.86f,0},{6.4f,2.16f,.42f},w);bounds({3.0f,2.10f,0},{6.6f,2.2f,.56f},pl);}
  sect(6.7f,9.75f,5.6f,45,0,rows(7.0f,9.35f,.50f,1.70f,-1,10),w,0);
  {auto m=rows(10.78f,13.72f,.10f,2.02f,-1,10);sect(9.75f,14.3f,5.6f,47.2f,.25f,m,w,2);sect(14.3f,18.6f,5.6f,47.2f,.25f,rows(14.92f,18.08f,.10f,2.02f,-1,10),w,2);
   Local q(F{{0,0,.25f},X,Y,Z});bounds({10.7f,45.15f,-.02f},{18.1f,46.75f,.02f},mt(0x4b413b,.7f));for(int i=0;i<30;i++)bounds({10.8f+i*.245f,45.2f,.02f},{10.84f+i*.245f,46.7f,.05f},rl);bounds({10.5f,45.0f,-.02f},{18.3f,45.16f,.14f},tr);bounds({10.5f,46.72f,-.02f},{18.3f,46.9f,.12f},tr);}
  sect(18.6f,21.9f,5.6f,45,0,rows(19.12f,21.35f,.50f,1.70f,-1,10),w,0);
  {auto b2=rows(22.65f,25.15f,.24f,1.8f,-1,10);b2.push_back({22.65f,2.99f,25.15f,4.82f});sect(21.9f,25.9f,1.95f,45,.35f,b2,w,1);bounds({22.1f,1.70f,0},{25.7f,1.98f,.30f},pl);}
  sect(25.9f,27.1f,5.6f,45,0,{},w,0);for(int k=0;k<=10;k++){bounds({26.3f,Y0+k*fl+.2f,.0f},{26.42f,Y0+k*fl+2.2f,.03f},tr);}
  // 腰線與頂緣（隨牆面進退轉折）
  band(-.1f,3.6f,5.68f,.88f,.05f);band(6.72f,9.75f,5.68f,.88f,0);band(9.45f,18.9f,5.68f,.88f,.25f);band(18.9f,21.88f,5.68f,.88f,0);
  band(-.1f,2.85f,39.0f,.95f,.0f);band(2.65f,6.9f,39.0f,.95f,.5f);band(6.9f,9.75f,39.0f,.95f,0);band(9.45f,18.9f,39.0f,.95f,.25f);band(18.9f,21.9f,39.0f,.95f,0);band(21.7f,26.1f,39.0f,.95f,.35f);band(26.1f,27.4f,39.0f,.95f,0);
  top(-.1f,2.85f,45,0);top(2.65f,6.9f,45,.5f);top(6.9f,9.75f,45,0);band(9.4f,18.95f,47.0f,.85f,.3f);top(18.9f,21.9f,45,0);top(21.7f,26.1f,45,.35f);top(26.1f,27.4f,45,0);
  // 石材基座：平拱、二樓凹廊、一樓門廳
  auto arch=[&](float x0,float x1,float ys,float yt,float y1){const int N=22;float xm=(x0+x1)/2,hw=(x1-x0)/2;auto Yh=[&](float t){return ys+(yt-ys)*sqrtf(max(0.f,1-t*t*.92f));};for(int i=0;i<N;i++){float a=-1+2.f*i/N,b=-1+2.f*(i+1)/N;V p{xm+a*hw,Yh(a),0},q{xm+b*hw,Yh(b),0};face(p,q,{q.x,y1,0},{p.x,y1,0},st);face({p.x,p.y,-.6f},{q.x,q.y,-.6f},q,p,st);V pu{xm+a*(hw+.22f),p.y+.30f,.07f},qu{xm+b*(hw+.22f),q.y+.30f,.07f};face(p+Z*.07f,q+Z*.07f,qu,pu,pl);face(pu,qu,qu-Z*.09f,pu-Z*.09f,pl);face(p-Z*.02f,q-Z*.02f,q+Z*.07f,p+Z*.07f,pl);}for(float x:{x0-.22f,x1})bounds({x,-1.2f,-.02f},{x+.22f,ys+.06f,.07f},pl);};
  auto stone=[&](float x0,float x1,float y0,float y1){tb({x0,y0,-.6f},{x1,y1,0},st);};
  bounds({.27f,-1.2f,-.02f},{.45f,5.6f,.05f},pl);bounds({1.5f,-1.2f,-.02f},{1.62f,2.4f,.03f},pl);for(float y:{4.35f,2.85f})bounds({1.5f,y,-.02f},{2.85f,y+.32f,.06f},pl);
  stone(.25f,1.9f,-1.2f,5.7f);stone(8.7f,9.75f,-1.2f,5.7f);arch(1.9f,8.7f,1.05f,1.75f,2.3f);stone(1.9f,7.1f,2.3f,5.7f);stone(8.7f,9.75f,2.3f,5.7f);stone(7.1f,8.72f,2.3f,3.0f);stone(7.1f,8.72f,4.2f,5.7f);{Op o{7.1f,3.0f,8.72f,4.2f};win(o,false);bounds({7.0f,2.72f,-.02f},{8.85f,2.98f,.14f},pl);bounds({7.0f,4.2f,-.02f},{8.85f,4.42f,.12f},pl);}
  bounds({1.9f,-1.2f,-1.6f},{8.7f,1.8f,-1.55f},mt(0x3a322d,.8f));stone(1.95f,2.0f,-1.2f,1.2f);bounds({2.0f,-1.2f,-1.5f},{4.1f,1.75f,-1.0f},st);bounds({4.1f,-1.2f,-1.35f},{4.75f,1.75f,-.7f},mt(0x9a8672,.85f,4,.4f));pane(4.75f,-1.0f,8.4f,1.5f,-1.1f,glassM(0,.10f),mt(0x15171a,.4f),4,1,.06f);bounds({4.75f,-1.2f,-1.12f},{8.6f,-1.0f,-.9f},pl);
  {Local q(F{{0,0,.25f},X,Y,Z});stone(9.75f,10.3f,-1.2f,5.7f);stone(18.4f,18.7f,-1.2f,5.7f);arch(10.3f,18.4f,4.25f,4.95f,5.7f);stone(10.3f,18.4f,1.75f,2.65f);bounds({10.2f,1.5f,-.6f},{18.5f,1.78f,.05f},pl);bounds({10.3f,2.62f,-.5f},{13.6f,2.95f,.06f},pl);bounds({14.9f,2.62f,-.5f},{18.4f,2.95f,.06f},pl);stone(13.6f,14.9f,2.65f,4.95f);bounds({14.0f,4.9f,.0f},{14.55f,5.5f,.16f},pl);bounds({10.3f,2.6f,-2.3f},{18.4f,2.65f,-.5f},tr);bounds({10.3f,2.6f,-2.4f},{18.4f,5.6f,-2.3f},mt(0x5a4c42,.85f,4,.3f));
   bounds({10.3f,-1.2f,-4.0f},{18.4f,1.75f,-3.9f},mt(0x4a3c33,.8f));bounds({10.3f,-1.2f,-3.9f},{12.6f,1.6f,-1.6f},mt(0x93887c,.85f,4,.3f));bounds({14.6f,-1.05f,-1.9f},{17.6f,1.25f,-1.8f},mt(0xc89a3c,.7f,4,.25f));bounds({13.2f,-1.1f,-3.7f},{14.5f,1.4f,-3.6f},dk);
   vector<int> vn;for(int i=0;i<3;i++)vn.push_back(hedgeSprig({0x4f7a2c,0x7fa03a},.10f,18,.24f,3500+i));Seed sd(3501);for(float cx:{11.3f,13.4f})for(int i=0;i<44;i++)putL(vn[i%3],{cx+rnd(-.3f,.3f),rnd(-.6f,1.1f),-1.45f+rnd(-.2f,.2f)},norm(rndDir()+Y*.3f+Z*.5f),rnd(.7f,1.3f),rnd(0,TAU),rng());}
  stone(18.7f,20.6f,-1.2f,3.0f);stone(18.7f,19.12f,3.0f,4.2f);stone(18.7f,21.9f,4.2f,5.7f);{Op o{19.12f,3.0f,20.7f,4.2f};win(o,false);bounds({19.0f,2.72f,-.02f},{20.8f,2.98f,.14f},pl);bounds({19.0f,4.2f,-.02f},{20.8f,4.42f,.12f},pl);}stone(20.6f,26.3f,1.7f,3.0f);stone(20.7f,26.3f,3.0f,4.3f);arch(20.6f,26.3f,.85f,1.4f,1.72f);stone(26.3f,27.1f,-1.2f,5.7f);stone(21.9f,26.3f,4.2f,5.7f);bounds({20.6f,-1.2f,-1.7f},{26.3f,1.5f,-1.6f},dk);pane(21.2f,-1.1f,25.8f,1.0f,-1.4f,glassM(0,.09f),fr,3,1);
  // 木條壁燈
  M wd=mt(0xc8b08c,.7f,3,.25f),wd2=mt(0x3b2f24,.8f);for(float x:{.95f,9.95f,19.15f,26.5f}){float z=x>9&&x<11?.25f:0;for(int i=0;i<4;i++)bounds({x,.36f+i*.29f,z},{x+.72f,.60f+i*.29f,z+.30f},wd);bounds({x+.08f,.34f,z},{x+.64f,1.5f,z+.22f},wd2);}
 }
 // 西面與背面
 {const float LW=15.6f;Local l(F{O+e*.25f+V{-.16347f,0,-.98655f}*LW,V{.16347f,0,.98655f},Y,-e});auto X_=[&](float s){return LW-s;}; // s 由西南角往北量：兩排框窗、窄窗、內縮陽台、北端框窗（525、535、550 三格）
  auto col=[&](float s0,float s1,float lo,float h,int a,int b){return rows(X_(s1),X_(s0),lo,h,a,b);};
  sect(X_(4.4f),LW,5.6f,45,0,col(1.12f,3.02f,.24f,1.8f,0,10),w,1);sect(X_(8.2f),X_(4.4f),5.6f,45,0,col(5.62f,7.58f,.24f,1.8f,0,10),w,1);
  {auto nr=col(8.62f,9.30f,.30f,1.95f,0,10);sect(X_(9.95f),X_(8.2f),5.6f,45,0,nr,w,3);for(auto&o:nr)bounds({o.x0-.12f,o.y0-.22f,-.02f},{o.x1+.12f,o.y0-.02f,.14f},tr);}
  {auto bl=col(10.35f,11.85f,.12f,1.75f,0,10);sect(X_(12.75f),X_(9.95f),5.6f,45,-.32f,bl,w,4);bounds({X_(9.95f)-.02f,5.6f,-.4f},{X_(9.95f),45,0},w);bounds({X_(12.75f),5.6f,-.4f},{X_(12.75f)+.02f,45,0},w);for(auto&o:bl)bounds({o.x0-.15f,o.y0-.20f,-.34f},{o.x1+.15f,o.y0,-.14f},tr);}
  sect(0,X_(12.75f),5.6f,45,0,col(13.5f,15.1f,.24f,1.8f,0,10),w,1);
  band(X_(8.2f),LW+.4f,5.68f,.88f,0);for(float y:{5.68f,39.0f}){float h=y<9?.88f:.95f;band(X_(9.95f),X_(8.3f),y,h,0);band(X_(12.75f),X_(9.8f),y,h,-.32f);band(-.2f,X_(12.6f),y,h,0);}top(X_(9.95f),LW+.4f,45,.0f);top(X_(12.8f),X_(9.9f),45,-.32f);top(-.2f,X_(12.7f),45,0);
  {vector<Op> op={{X_(3.4f),4.0f,X_(1.3f),5.3f},{X_(7.4f),4.0f,X_(5.6f),5.3f},{X_(3.6f),-1.2f,X_(1.2f),1.9f},{X_(8.2f),-1.2f,X_(5.0f),1.9f}};holed(0,-1.2f,LW,5.7f,.5f,op,st);for(int i=0;i<2;i++)win(op[i],false);for(int i=2;i<4;i++){auto&o=op[i];pane(o.x0,o.y0,o.x1,o.y1,-.35f,glassM(0,.1f),fr,3,2);bounds({o.x0-.2f,o.y1,-.02f},{o.x1+.2f,o.y1+.3f,.08f},pl);}}
 } // 核心、屋頂、其餘兩面
 {Local l(F{O,e,Y,V{.16347f,0,.98655f}});tb({.3f,-2.2f,-15.6f},{27.08f,-1.19f,-.02f},st);tb({3.2f,-1,-11.9f},{26.9f,45,-3.2f},dk);bounds({2.9f,-1,-15.4f},{26.9f,45,-11.9f},dk);bounds({.4f,44.6f,-15.4f},{26.9f,45,-.3f},st);tb({9.8f,44.9f,-9},{18.5f,47.2f,-.3f},w);tb({11,47.2f,-8},{17,50.5f,-3},w);tb({26.7f,-1,-15.6f},{27.1f,45,-.3f},w);tb({.3f,-1,-15.85f},{27.1f,45,-15.4f},w);}
}
