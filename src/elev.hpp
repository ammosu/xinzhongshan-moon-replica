#pragma once
// 電梯前的紅葉花台、平台與兩道扶手（走路版）。a_0350–a_0358 交會加地面正射（誤差多在 2 像素內）：
// 牆腳直直在 x≈3.8（z 22–29.5）、牆頂平在 2.17，走道往北一路降，所以牆愈往北愈高；平台平在 2.05，z 31 以南與走道同高。平台西、北側沒拍到近景，為推估
void redBedR(){auto&g=F2();const float P=2.05f,T=2.17f;
 static M wl(0x6b6f75,.75f,0,0,0,2,1,.30f,.6f,.15f),cp(0x8b8f94,.72f,0,0,0,2,1,.2f,.6f,.1f),jt=mt(0x26282a,.9f),st=mt(0xc7c9cb,.22f,10,.12f,0,0,0,1),po=mt(0x5d554c,.45f,10,.2f,0,0,0,.6f),pv(0xa6a8ab,.74f,0,0,0,2,1,.12f,.5f,.0f),dk(0x74787d,.74f,0,0,0,2,1,.12f,.5f,.2f),soil=mt(0x4a3a2c,.95f,14);
 auto deck=[=](float z){return z>31.3f?sR(z)+.006f:z>29.6f?ler(P,sR(31.3f)+.006f,(z-29.6f)/1.7f):z>24.2f?P:ler(1.40f,P,sat((z-20.55f)/3.65f));};
 // 花台外緣：由東南角往北、繞過北端、沿平台回到南端
 Poly o=smoothPoly({{3.60f,29.36f},{3.67f,28.2f},{3.70f,26.0f},{3.70f,23.6f},{3.62f,22.65f},{3.30f,22.02f},{2.60f,21.70f},{1.90f,21.56f},{1.35f,21.72f},{1.12f,22.25f},{1.28f,23.0f},{1.80f,23.85f},{2.36f,24.7f},{2.62f,25.6f},{2.66f,27.4f},{2.66f,29.25f}},8,true);
 int n=o.size();while(n>2&&hypotf(o[n-1][0]-o[0][0],o[n-1][1]-o[0][1])<.01f)n--;o.resize(n);float A=area2(o)>0?1.f:-1.f;vector<V> p(n),e(n);
 for(int i=0;i<n;i++){auto&a=o[(i+n-1)%n];auto&b=o[(i+1)%n];V t=norm(V{b[0]-a[0],0,b[1]-a[1]});e[i]=V{t.z*A,0,-t.x*A};p[i]={o[i][0],T,o[i][1]};}
 auto low=[&](int i){V q=p[i]+e[i]*.2f;return q.x>2.9f&&q.z>21.9f?2:q.z<22.6f?1:0;};   // 2 走道側、1 北端、0 平台側
 // 北端與轉角的牆腳外撇成弧，走道側只帶一點斜
 auto fl=[&](int i){float a=smooth(23.3f,21.9f,p[i].z)*sat(.25f+e[i].x*.5f-e[i].z*.9f);return .10f+.46f*a;};
 auto S=[&](int i,int k){i%=n;V b=p[i];if(k<10){float t=1-k/9.f,f=low(i)?fl(i):.03f,y0=low(i)?sR(b.z)-.03f:deck(b.z)-.05f;return b+e[i]*(f*t*t*(.35f+.65f*t))+Y*((y0-T+.022f)*t-.022f);}const float q[][2]={{-.007f,-.007f},{-.024f,0},{-.15f,0},{-.15f,-.40f}};k-=10;return b+e[i]*q[k][0]+Y*q[k][1];};
 float run=0;for(int i=0;i<n;i++){for(int k=0;k<13;k++){V a=S(i,k),b=S(i+1,k),c=S(i+1,k+1),d=S(i,k+1);auto N=[&](int i,int k){i=(i+n)%n;V u=S(i+1,k)-S(i+n-1,k),v=k<9?S(i,min(9,k+1))-S(i,max(0,k-1)):S(i,min(13,k+1))-S(i,k);V q=norm(cross(u,v));V w=k<11?e[i]+Y*.3f:Y;return dot(q,w)<0?-q:q;};M m=k<9?wl:cp;if(k<9)quad(vertex(a,N(i,k),run,a.y),vertex(b,N(i+1,k),run+len(b-a),b.y),vertex(c,N(i+1,k+1),run+len(b-a),c.y),vertex(d,N(i,k+1),run,d.y),m);else{V nn=k<11?norm(e[i]+Y):k==11?Y:-e[i];if(dot(cross(b-a,d-a),nn)<0)face(b,a,d,c,m);else face(a,b,c,d,m);}}run+=len(p[(i+1)%n]-p[i]);}
 // 走道側每 1.05 公尺一道牆縫，和地面切縫對齊
 auto near=[&](float z){int b=0;for(int i=0;i<n;i++)if(low(i)==2&&fabsf(p[i].z-z)<fabsf(p[b].z-z)-(low(b)==2?0:9))b=i;return b;};
 for(float z:{29.22f,28.25f,27.2f,26.18f,25.1f,24.0f,23.0f}){int i=near(z);V off{0,0,z-p[i].z};for(int k=0;k<9;k++)beam(S(i,k)+off+e[i]*.001f,S(i,k+1)+off+e[i]*.001f,.007f,.004f,jt,.0005f,e[i]);beam(S(i,11)+off+Y*.001f,S(i,12)+off+Y*.001f,.006f,.003f,jt,.0005f,Y);}
 {vector<V> v;for(int i=0;i<n;i++)if(low(i)==2)v.push_back(p[i]);sort(v.begin(),v.end(),[](V a,V b){return a.z<b.z;});vector<V> w;for(size_t i=0;i<v.size();i+=6)w.push_back(v[i]);w.push_back(v.back());grindAdd(w,GR_LEDGE);}
 // 土面、草與落葉、灌木：南段一排，北段（樹腳四周）成片
 Poly in;for(int i=0;i<n;i++){V q=p[i]-e[i]*.145f;in.push_back({q.x,q.z});}const Top h=[=](float x,float z){return 2.095f+.018f*vnoise(V{x*3,1,z*3});};fillClip(in,h,.12f,soil);
 carpet({{3.14f,22.4f},{3.56f,22.6f},{3.56f,29.2f},{3.14f,29.2f}},h,g.weed,2,8231,.35f,.6f,.17f,.42f);carpet(in,[=](float x,float z){return h(x,z)+.012f;},g.litter,4,8232,.5f,.9f,.34f,.7f);
 {Seed sd(207);const vector<vector<int>> pal={{0x4a2420,0x5a2b24,0x3a1d1b,0x663226},{0x5e2c25,0x733a2a,0x46231e},{0x3c1f1b,0x502824,0x301a18},{0x7e452c,0x663226,0x885433}};vector<int> rp,sm,tw;
  // 裸莖 15–20 公分，上面是一球球暗紅褐的橢圓葉（a_0351–a_0354）
  for(int i=0;i<8;i++)rp.push_back(leafPart([&]{const auto&c=pal[i%4];const int L=22;for(int k=0;k<L;k++){float t=(k+.5f)/L,a=k*2.39996f+rnd(-.3f,.3f),el=ler(1.35f,-.25f,t)+rnd(-.2f,.2f),R=ler(.045f,.10f,sinf(t*2.3f));V d{cosf(a)*cosf(el),sinf(el),sinf(a)*cosf(el)},q{d.x*R*.7f,.055f*(1-t)+R*.35f*d.y,d.z*R*.7f};leafE(q,d,norm(Y*1.f+d*-.35f),rnd(.055f,.080f),rnd(.028f,.040f),lf(c[rng()%c.size()],.14f,.35f,.42f),.25f,.18f,.52f);}}));
  for(int i=0;i<4;i++)sm.push_back(hedgeSprig(vector<int>{0x743e2d,0x5c3126,0x845034,0x4e4029},.040f,34,.17f,1700+i,.6f));
  M bk=mt(0x4a3a30,.9f);for(int i=0;i<3;i++)tw.push_back(leafPart([&]{for(int k=0;k<4;k++){float a=k*TAU/4+rnd(-.5f,.5f),s=rnd(.03f,.09f);wire({{0,-.03f,0},{cosf(a)*s*.4f,.10f,sinf(a)*s*.4f},{cosf(a)*s,.24f,sinf(a)*s}},.0045f,bk,3,5,.0028f);}}));
  auto bush=[&](V b,float H,bool big){put(tw[rng()%3],b,Y,H,rnd(0,TAU),rng());int m=big?4:3;for(int k=0;k<m;k++){float a=rnd(0,TAU),s=rnd(.02f,.10f);put(big?rp[rng()%8]:sm[rng()%4],b+V{cosf(a)*s,rnd(.15f,.30f)*H,sinf(a)*s},norm(V{cosf(a)*.35f,1,sinf(a)*.35f}),rnd(.85f,1.2f)*H,rnd(0,TAU),rng());}};
  for(float z=29.0f;z>24.5f;z-=.20f)for(int r=0;r<2;r++){if(rnd()<.10f)continue;V b{(r?3.10f:2.88f)+rnd(-.05f,.05f),0,z+rnd(-.05f,.05f)+r*.1f};b.y=h(b.x,b.z);bush(b,rnd(.95f,1.35f),true);}
  Poly q;for(int i=0;i<n;i++){V v=p[i]-e[i]*.30f;q.push_back({v.x,v.z});}for(float z=21.6f;z<24.6f;z+=.21f)for(float x=1.2f;x<3.6f;x+=.21f){V b{x+rnd(-.07f,.07f),0,z+rnd(-.07f,.07f)};if(!inside(q,b.x,b.z)||rnd()<.06f||hypotf(b.x-1.8f,b.z-22.35f)<.24f)continue;b.y=h(b.x,b.z);bush(b,rnd(.85f,1.2f),b.x>2.4f&&rnd()<.3f);}}
 // 平台：洗石子面、深色塊、切縫；南邊接走道，東北角與北端是矮牆
 const float xw=-3.12f,zn=20.53f;{Poly k{{xw,zn},{.80f,zn},{.92f,21.2f},{1.16f,22.2f},{1.4f,23.1f},{2.0f,24.0f},{2.75f,25.2f},{2.75f,29.2f},{3.60f,29.33f},{3.52f,30.0f},{3.32f,30.7f},{3.25f,31.3f},{3.52f,33.2f},{xw,33.2f}};fillClip(k,[=](float,float z){return deck(z);},.30f,pv);
  for(int i=0;i<8;i++){auto E=[](float t){return V{ler(3.25f,3.52f,t),0,ler(31.3f,33.2f,t)};};V a=E(i/8.f),b=E((i+1)/8.f);a.y=deck(a.z)+.001f;b.y=deck(b.z)+.001f;V d{.03f,-.05f,0};face(b+d,a+d,a,b,pv);}   // 與走道的接縫
  auto up=[&](Poly q,float d){fillClip(q,[=](float,float z){return deck(z)+d;},.15f,dk);};up({{-1.6f,31.4f},{.8f,31.5f},{3.285f,31.58f},{3.45f,32.76f},{1.2f,32.5f},{-.8f,32.25f}},.006f);up(smoothPoly({{-2.95f,23.0f},{-1.6f,24.6f},{-.4f,25.1f},{.5f,24.6f},{-.3f,23.6f},{-1.7f,22.6f},{-2.3f,22.1f}},3,true),.006f);
  for(float z:{21.9f,24.9f,26.4f}){float x=z<23?1.1f:z<25?2.5f:2.6f;face({xw+.16f,deck(z)+.004f,z+.005f},{x,deck(z)+.004f,z+.005f},{x,deck(z)+.004f,z-.005f},{xw+.16f,deck(z)+.004f,z-.005f},jt);}face({3.2f,deck(30.9f)+.004f,30.905f},{3.2f,deck(30.9f)+.004f,30.895f},{-1.5f,deck(30.4f)+.004f,30.395f},{-1.5f,deck(30.4f)+.004f,30.405f},jt);
  // 走道側的矮邊（往南收到零）、東北角與北端、西緣
  auto wall=[&](vector<V> w,float base,float cw){for(size_t i=0;i+1<w.size();i++){V a=w[i],b=w[i+1],t=norm(V{b.x-a.x,0,b.z-a.z}),x{-t.z,0,t.x};V lo{0,base,0};auto D=[&](V q){return V{q.x,base>0?base:sR(q.z)-.04f,q.z};};face(D(b),D(a),a,b,wl);face(a,a-x*cw,b-x*cw,b,cp);V k=Y*-.10f;face(a-x*cw,a-x*cw+k,b-x*cw+k,b-x*cw,cp);(void)lo;}};
  {vector<V> w;for(P2 q:Poly{{3.25f,31.3f},{3.32f,30.7f},{3.52f,30.0f},{3.60f,29.33f}})w.push_back({q[0],deck(q[1])+.004f+.03f*sat((31.3f-q[1])*1.5f),q[1]});wall(w,0,.13f);}
  {vector<V> w;for(P2 q:Poly{{1.16f,22.2f},{.92f,21.2f},{.80f,zn},{xw-.02f,zn}})w.push_back({q[0],deck(q[1])+.06f,q[1]});wall(w,.2f,.18f);}
  {vector<V> w;for(float z=zn;z<33.3f;z+=1.2f)w.push_back({xw-.02f,deck(z)+.06f,z});wall(w,.2f,.18f);}
  for(int i=0;i<7;i++){float a=20.85f+i*1.6f;loopPanel({xw+.07f,deck(a)+.06f,a},{xw+.07f,deck(a+1.5f)+.06f,a+1.5f},.88f,st);}loopPanel({xw+.2f,deck(zn)+.06f,20.62f},{.35f,deck(zn)+.06f,20.62f},.88f,st);}
 // 走道側單管扶手：離地約 70 公分，隨走道往北降；南端彎回去接平台側那道
 {vector<V> a=curve({V{3.60f,1.80f,22.32f},V{3.70f,1.86f,22.55f},V{3.72f,1.92f,23.2f},V{3.72f,2.03f,24.2f},V{3.72f,2.24f,26.0f},V{3.70f,2.42f,28.0f},V{3.62f,2.56f,29.4f},V{3.46f,2.68f,30.5f}},6),b=curve({V{2.99f,2.725f,30.4f},V{2.99f,2.72f,28.0f},V{2.95f,2.72f,25.4f},V{2.70f,2.70f,24.5f},V{2.05f,2.60f,23.6f},V{1.52f,2.40f,22.8f},V{1.33f,2.22f,22.2f}},6);
  {vector<V> w;for(size_t i=6;i<a.size();i+=3)w.push_back(a[i]+Y*.0225f);w.push_back(a.back()+Y*.0225f);grindAdd(w,GR_RAIL,true);}
  vector<V> r{V{3.52f,1.62f,22.24f},V{3.55f,1.74f,22.26f}};r.insert(r.end(),a.begin(),a.end());for(int k=1;k<8;k++){float t=k/8.f*PI;r.push_back(V{ler(3.46f,2.99f,.5f-.5f*cosf(t)),2.70f+.025f*k/8,30.5f-.1f*k/8+.34f*sinf(t)});}r.insert(r.end(),b.begin(),b.end());r.push_back(V{1.31f,2.12f,22.12f});r.push_back(V{1.30f,1.95f,22.10f});tube(r,.0225f,st,14);
  auto at=[&](const vector<V>&c,float z){for(size_t i=1;i<c.size();i++)if((c[i-1].z-z)*(c[i].z-z)<=0)return ler(c[i-1],c[i],(z-c[i-1].z)/(c[i].z-c[i-1].z+1e-6f));return c.back();};
  auto post=[&](V f,V t){V u=norm(t-f),w=norm(cross(u,X)),x=cross(w,u);(void)x;for(float s:{-.017f,.017f})beam(f+w*s,t+w*s-u*.02f,.045f,.010f,po,.001f,X);};
  for(float z:{30.25f,29.45f,28.35f,27.28f,26.23f,25.17f,24.05f,22.9f}){V t=at(a,z+.24f);post(V{z>29.5f?ler(3.80f,3.62f,(z-29.5f)/.8f):3.80f,sR(z)-.02f,z},t);}
  for(float z:{30.3f,29.52f,28.59f,27.66f,26.73f,25.82f,24.9f}){V t=at(b,z);post(V{2.86f,z>29.4f?deck(z)-.02f:2.08f,z-.28f},t);}for(auto q:{array<float,2>{2.42f,24.1f},{1.70f,23.1f}}){V t=at(b,q[1]);post(V{t.x-.12f,deck(q[1])-.03f,q[1]-.24f},t);}}
 // 塔身的細裂紋與底部接縫（a_0352）
 {M cr=mt(0x66686b,.95f),lt=mt(0x77797d,.9f);Seed s(8240);const float x=1.5535f;auto Wk=[&](P2 a,float ang,float L,float w,M m){P2 q=a;for(float l=0;l<L;){float d=rnd(.05f,.13f);ang+=rnd(-.75f,.75f)*.6f;P2 b{q[0]+cosf(ang)*d,q[1]+sinf(ang)*d};if(b[0]<27.45f||b[0]>29.68f||b[1]>6.0f||b[1]<2.0f)break;V u{0,b[1]-q[1],b[0]-q[0]},n_=norm(cross(u,X))*(w*.5f);face(V{x,q[1],q[0]}-n_,V{x,q[1],q[0]}+n_,V{x,b[1],b[0]}+n_,V{x,b[1],b[0]}-n_,m);q=b;l+=d;}};
  for(int i=0;i<16;i++)Wk({27.5f+rnd(.0f,.35f),rnd(4.5f,5.0f)},rnd(0,TAU),rnd(.20f,.45f),.0032f,cr);for(int i=0;i<9;i++)Wk({rnd(27.7f,29.5f),rnd(4.8f,5.9f)},rnd(-2.2f,-.9f),rnd(.3f,.8f),.0032f,cr);for(int i=0;i<10;i++){float z=rnd(27.6f,29.5f),y=rnd(2.9f,4.3f),h=rnd(.15f,.6f),w=rnd(.004f,.012f);face({x,y-h,z+w*.3f},{x,y-h,z-w*.3f},{x,y,z-w},{x,y,z+w},lt);}   // 滲水的淡痕
  bounds({x-.02f,2.345f,27.41f},{x+.0005f,2.352f,29.71f},cr);}
}
