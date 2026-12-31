#pragma once
// 撐傘人偶旁的小廣場（z 33..47，a_0266–a_0340）：水泥塊與百葉、接到坡道花台的石砌長椅、彩葉草與燈花的花圃。
// 位置由 a_0270–a_0274、a_0315–a_0316、a_0330–a_0333 交會（誤差 3–5 像素）；水泥塊西面與內部沒拍到，為推估
struct Umb{int coleus[4],daisy[3];};
const Umb& UM(){static Umb*u=nullptr;if(u)return*u;u=new Umb;
 // 彩葉草：直立莖、對生葉，紅橘葉心鑲黃綠邊；3 為桃紅的一種
 for(int i=0;i<4;i++)u->coleus[i]=leafPart([&]{Seed s(8180+i);const M in[]={lf(0xa94a26,.35f,.35f,.4f),lf(0xc2662e,.35f,.35f,.4f),lf(0x96402a,.35f,.35f,.4f)},pk[]={lf(0xa82a3c,.3f,.35f,.3f),lf(0xc24452,.3f,.35f,.3f),lf(0x8c2434,.3f,.3f,.3f)},ed[]={lf(0xc0a544,.35f,.4f,.4f),lf(0x9aa04a,.35f,.4f,.4f)},st=mt(0x7a5a3a,.7f);
  int n=5+i%3;for(int k=0;k<n;k++){float a=k*2.4f+rnd(-.4f,.4f),L=rnd(.26f,.48f);V o{cosf(a)*rnd(.01f,.07f),-.01f,sinf(a)*rnd(.01f,.07f)},d=norm(V{cosf(a)*rnd(.05f,.38f),1,sinf(a)*rnd(.05f,.38f)});rod(o,o+d*L,.0034f,st,4,.0018f,false);V x=norm(cross(d,X)),z=cross(d,x);int m=5+int(L*8);
   for(int q=0;q<m;q++){float t=.30f+.70f*q/(m-1.f),b=q*PI/2+k;for(int h=0;h<2;h++){float c=b+h*PI+rnd(-.25f,.25f);V dd=norm(x*cosf(c)+z*sinf(c)+d*rnd(-.35f,.25f)-Y*rnd(.0f,.35f)),up=norm(d+rndDir()*.3f),p=o+d*(L*t);float l=rnd(.050f,.082f)*(1.1f-.35f*t),w=l*rnd(.44f,.54f),cu=rnd(.25f,.6f);M mi=i==3?pk[rng()%3]:in[rng()%3];leafE(p,dd,up,l,w,i==3?pk[2]:ed[rng()%2],cu,.12f,.42f);V u2=norm(cross(cross(dd,up),dd));leafE(p+dd*(l*.06f)+u2*.0018f,dd,up,l*.84f,w*.66f,mi,cu*.84f,.12f,.42f);}}
   for(int h=0;h<4;h++){float c=h*PI/2+k;leafE(o+d*L,norm(x*cosf(c)+z*sinf(c)+d*.9f),d,rnd(.024f,.036f),.014f,i==3?pk[1]:in[1],.2f,.15f,.45f);}}});
 // 燈花：竹籤、九到十片圓頭白瓣、黃花心
 for(int i=0;i<3;i++)u->daisy[i]=leafPart([&]{Seed s(8190+i);M wh[]={mt(0xeef1f8,.4f),mt(0xd3dcf0,.4f)},yc=mt(i==2?0xe9ecf2:0xe8bf3a,.5f),st=mt(0xb79a62,.7f),bk=mt(0x1a1b1c,.6f);const float H=.40f+.06f*i;V tp{rnd(-.03f,.03f),H,rnd(-.03f,.03f)};rod({0,-.03f,0},tp,.0042f,st,6);V ax=norm(Y+rndDir()*.22f),x=norm(cross(ax,Z)),z=cross(x,ax);int n=9+i%2;
  for(int k=0;k<n;k++){float a=k*TAU/n+rnd(-.05f,.05f),L=rnd(.052f,.060f);V d=x*cosf(a)+z*sinf(a),sd=norm(cross(ax,d));const float T[]={.10f,.40f,.72f,.93f,1.f},w[]={.0035f,.0098f,.0125f,.0092f,.0035f},y[]={0,.0055f,.0085f,.0085f,.0075f};for(int j=0;j<4;j++){auto P=[&](int j,float s_){return tp+d*(L*T[j]+.004f)+sd*(w[j]*s_)+ax*(y[j]+.002f*fabsf(s_));};V N=norm(ax-d*.12f);quad(vertex(P(j,-1),N,0,0),vertex(P(j,1),N,1,0),vertex(P(j+1,1),N,1,1),vertex(P(j+1,-1),N,0,1),wh[j==0||(k+i)%4==0]);}}
  ball(tp+ax*.006f,{.0125f,.0085f,.0125f},yc,12,8);rod(tp-ax*.012f,tp+ax*.002f,.008f,bk,8,.010f);});
 return*u;}
void umbrellaPlazaR(){auto&m=MT();auto&f=FL();auto&g=F2();const float T=4.90f,B=2.62f;
 static M hi=mt(0xb2b3af,.85f,3,.5f),lo=mt(0x84878a,.85f,3,.4f),dk=mt(0x2a2c2e,.8f),sl=mt(0xb9bbb8,.7f,3,.4f),stn(0x9b9c9d,.75f,0,0,0,2,1,.3f,.5f,.1f),jl=mt(0x4c4a46,.95f);
 // 水泥塊：下半公尺深一階；東面往北收，南面接百葉牆
 {const Poly b{{4.95f,42.40f},{3.80f,36.56f},{3.52f,33.15f},{-2.95f,33.15f},{-2.60f,43.35f},{.68f,42.87f}};prism(b,tc(.25f),tc(B),lo,lo);prism(b,tc(B),tc(T),hi,hi);
  // 東面的落水槽與接縫
  auto E=[](float z){return z>36.56f?ler(3.80f,4.95f,(z-36.56f)/5.84f):ler(3.52f,3.80f,(z-33.15f)/3.41f);};for(auto q:{array<float,2>{36.56f,.035f},{38.9f,.004f},{34.6f,.004f},{41.0f,.004f}}){float x=E(q[0])+.004f,w=q[1];face({x-w*.2f,1.95f,q[0]+w},{x+w*.2f,1.95f,q[0]-w},{x+w*.2f,T-(w>.01f?.16f:0),q[0]-w},{x-w*.2f,T-(w>.01f?.16f:0),q[0]+w},w>.01f?dk:jl);}
  for(float x:{3.4f,1.75f}){float z=ler(42.87f,42.40f,(x-.68f)/4.27f)+.004f;face({x-.004f,2.0f,z},{x+.004f,2.0f,z},{x+.004f,T,z},{x-.004f,T,z},jl);}
  // 牆頂投光燈與南面的監視器
  for(auto q:{array<float,3>{3.72f,37.4f,90},{4.55f,42.15f,160},{3.5f,34.7f,90}}){Local l(yaw(q[2],V{q[0],T,q[1]}));rod({0,0,0},{0,.09f,0},.012f,dk,8);box({0,.13f,.02f},{.22f,.10f,.07f},dk,.012f);bounds({-.095f,.09f,.055f},{.095f,.17f,.058f},mt(0x9fb0b8,.2f));}
  {M wh=mt(0xe6e7e4,.4f);V o{3.62f,4.30f,42.56f};bounds(o+V{-.05f,-.05f,-.02f},o+V{.05f,.05f,.02f},wh);wire({o,o+V{0,-.02f,.10f},o+V{-.05f,-.04f,.15f}},.014f,wh,3,8);V a=o+V{-.06f,-.05f,.15f},d=norm(V{-.92f,-.22f,.25f});rod(a-d*.09f,a+d*.12f,.036f,wh,16);rod(a+d*.12f,a+d*.155f,.040f,wh,16,.040f);ball(a+d*.150f,{.027f,.027f,.027f},dk,12,8);}
  // 百葉與下方凹槽
  Local l(wallF({-2.66f,0,43.365f},norm(V{3.28f,0,-.48f})));for(float x0:{.10f,1.72f}){float x1=x0+1.55f;bounds({x0,3.42f,-.02f},{x1,4.42f,.004f},dk);bounds({x0,2.95f,-.02f},{x1,3.34f,.004f},mt(0x4d5052,.85f,3,.8f));for(int i=0;i<9;i++){float y=3.46f+i*.108f;face({x0,y,.045f},{x1,y,.045f},{x1,y+.062f,.006f},{x0,y+.062f,.006f},sl);face({x0,y-.012f,.045f},{x1,y-.012f,.045f},{x1,y,.045f},{x0,y,.045f},sl);}for(float x:{x0-.03f,(x0+x1)*.5f-.02f,x1-.01f})bounds({x,3.40f,0},{x+.04f,4.45f,.05f},sl);bounds({x0-.03f,4.42f,0},{x1+.03f,4.47f,.055f},sl);bounds({x0-.03f,3.37f,0},{x1+.03f,3.42f,.06f},sl);}}
 // 石砌長椅：座高 45、靠背 82 公分，背後是接到坡道花台的土面與街樹；西側擋牆落到街道
 {auto y=[](float z){return sR(min(z,46.f));};auto run=[&](float x0,float x1,float h,float z0,float z1,M s){prism({{x0,z0},{x1,z0},{x1,z1},{x0,z1}},tc(.45f),[=](float,float z){return y(z)+h;},s,s);};run(-.10f,.74f,.45f,42.86f,46.62f,stn);run(-.12f,.30f,.82f,42.84f,46.63f,stn);
  for(float z=43.6f;z<46.4f;z+=1.05f){face({.7435f,y(z),z-.004f},{.7435f,y(z),z+.004f},{.7435f,y(z)+.45f,z+.004f},{.7435f,y(z)+.45f,z-.004f},jl);face({.304f,y(z)+.45f,z-.004f},{.304f,y(z)+.45f,z+.004f},{.304f,y(z)+.82f,z+.004f},{.304f,y(z)+.82f,z-.004f},jl);face({.3f,y(z)+.4515f,z-.004f},{.3f,y(z)+.4515f,z+.004f},{.74f,y(z)+.4515f,z+.004f},{.74f,y(z)+.4515f,z-.004f},jl);}
  bounds({.742f,y(44)+.355f,42.9f},{.752f,y(44)+.375f,46.6f},jl);grindAdd({{.74f,y(43)+.45f,42.95f},{.74f,y(46)+.45f,46.6f}},GR_LEDGE);
  tube(curve(vector<V>{{.10f,y(43)+.80f,43.05f},{.10f,y(43)+1.04f,43.10f},{.10f,y(44)+1.08f,43.4f},{.10f,y(46)+1.08f,46.2f},{.10f,y(46)+1.04f,46.45f},{.10f,y(46)+.80f,46.5f}},5),.020f,m.stl,9);for(float z:{44.4f,45.4f})rod({.10f,y(z)+.80f,z},{.10f,y(z)+1.07f,z},.016f,m.stl,8);
  Poly s{{-.10f,42.95f},{-.10f,47.1f},{-1.36f,47.1f},{-1.36f,43.15f}};fillClip(s,[=](float,float z){return y(z)+.42f;},.3f,m.soil);prism({{-1.36f,43.1f},{-1.36f,47.3f},{-1.54f,47.3f},{-1.54f,43.1f}},tc(.4f),[=](float,float z){return y(z)+.55f;},stn,stn);prism({{-1.5f,47.12f},{.6f,47.12f},{.6f,47.0f},{-1.5f,47.0f}},tc(.6f),tc(y(46)+.44f),stn,stn);
  plantR(s,[=](float,float z){return y(z)+.42f;},g.blade,2,15.f,.17f,5521,.75f,1.1f);putTree(f.umb[1],{-.72f,y(45)+.40f,45.1f},70,.95f);
  // 對街人行道的收頭（原本只有薄薄一片）
  face({-7.36f,.2f,46.80f},{-5.79f,.2f,46.54f},{-5.79f,1.18f,46.54f},{-7.36f,1.18f,46.80f},m.conc);}
 // 花圃：方邊石、褐土落葉、彩葉草、燈花、纏線樹
 Seed sd(5150);const Poly ed{{3.60f,33.80f},{4.5f,33.87f},{4.95f,34.1f},{5.3f,34.63f},{6.05f,35.95f},{7.2f,37.48f},{7.68f,38.2f},{7.78f,38.9f},{7.52f,40.2f},{6.6f,41.2f},{5.75f,41.95f},{5.0f,42.38f}};Poly es=smoothPoly(ed,4,false),b=es;b.push_back({4.92f,42.3f});b.push_back({3.84f,36.56f});b.push_back({3.58f,33.9f});
 auto h=[](float x,float z){return sR(z)+.030f+.045f*vnoise({x*1.3f,0,z*1.3f});};fillClip(b,h,.2f,m.soil);
 {vector<V> k;for(auto&q:es)k.push_back({q[0],sR(q[1])+.095f,q[1]});copeR(k,.20f,.24f,stn,.022f);float s=0;for(size_t i=1;i<k.size();i++){s+=len(k[i]-k[i-1]);if(s>1.15f){s=0;V t=norm(k[i]-k[i-1]),q{-t.z,0,t.x};V c=k[i]+Y*.001f;face(c-q*.10f-t*.004f,c+q*.10f-t*.004f,c+q*.10f+t*.004f,c-q*.10f+t*.004f,jl);for(float s_:{-1.f,1.f})face(c+q*(.101f*s_)-t*.004f-Y*.10f,c+q*(.101f*s_)+t*.004f-Y*.10f,c+q*(.101f*s_)+t*.004f,c+q*(.101f*s_)-t*.004f,jl);}}}
 Poly in{{4.3f,34.3f},{4.9f,34.35f},{5.25f,34.9f},{5.95f,36.15f},{7.05f,37.65f},{7.5f,38.4f},{7.55f,38.95f},{7.3f,40.05f},{6.45f,41.0f},{5.6f,41.7f},{5.05f,41.95f},{4.0f,36.8f}};
 auto h2=[=](float x,float z){return h(x,z)+.022f;};carpet(in,h2,g.mulch,3,5151,.8f,1.2f,.40f,.80f);carpet(in,h2,g.litter,4,5156,.8f,1.1f,.50f,.55f);plantR(in,h2,g.dead,4,3.f,.3f,5158,.8f,1.2f);
 auto far=[](float x,float z){return hypotf(x-6.66f,z-38.3f)>.42f&&hypotf(x-6.02f,z-36.78f)>.30f&&hypotf(x-5.76f,z-36.25f)>.34f;};
 {vector<P2> d;auto add=[&](Poly p,int n,float gap,float pk){float x0=9,x1=0,z0=99,z1=0;for(auto&q:p){x0=min(x0,q[0]);x1=max(x1,q[0]);z0=min(z0,q[1]);z1=max(z1,q[1]);}for(int i=0,c=0;i<n*14&&c<n;i++){P2 q{rnd(x0,x1),rnd(z0,z1)};if(!inside(p,q[0],q[1])||!far(q[0],q[1]))continue;bool ok=true;for(auto&e:d)if(hypotf(e[0]-q[0],e[1]-q[1])<gap)ok=false;if(!ok)continue;d.push_back(q);c++;put(UM().coleus[rnd()<pk?3:rng()%3],{q[0],h(q[0],q[1]),q[1]},norm(Y+rndDir()*.12f),rnd(.85f,1.25f),rnd(0,TAU),rng());}};
  add({{4.6f,38.6f},{5.9f,38.5f},{6.35f,39.1f},{6.55f,39.9f},{5.9f,40.9f},{5.2f,41.6f},{4.95f,41.5f}},85,.17f,.16f);add({{4.3f,36.9f},{5.6f,37.1f},{6.1f,37.6f},{5.9f,38.5f},{4.6f,38.6f}},26,.22f,.05f);add({{6.1f,37.2f},{6.45f,37.45f},{6.35f,37.8f},{6.0f,37.7f}},4,.15f,0);}
 {Poly c{{4.05f,34.6f},{4.8f,34.5f},{5.2f,35.2f},{5.45f,35.8f},{5.2f,36.2f},{4.6f,36.7f},{4.1f,36.6f}};carpet(c,h,f.cover,3,5154,.8f,1.1f,.26f);plantR(c,h,g.shrub,2,9.f,.24f,5157,.5f,.8f);}
 {vector<P2> d;auto add=[&](Poly p,int n,float gap){float x0=9,x1=0,z0=99,z1=0;for(auto&q:p){x0=min(x0,q[0]);x1=max(x1,q[0]);z0=min(z0,q[1]);z1=max(z1,q[1]);}for(int i=0,c=0;i<n*20&&c<n;i++){P2 q{rnd(x0,x1),rnd(z0,z1)};if(!inside(p,q[0],q[1])||!far(q[0],q[1]))continue;bool ok=true;for(auto&e:d)if(hypotf(e[0]-q[0],e[1]-q[1])<gap)ok=false;if(!ok)continue;d.push_back(q);c++;put(UM().daisy[rng()%3],{q[0],h(q[0],q[1]),q[1]},norm(Y+rndDir()*.10f),rnd(.92f,1.15f),rnd(0,TAU),rng());}};
  add({{6.45f,38.95f},{7.2f,38.75f},{7.45f,39.0f},{7.2f,40.0f},{6.4f,40.85f},{6.3f,40.0f}},17,.20f);add({{4.5f,36.4f},{5.4f,36.6f},{5.9f,37.1f},{5.8f,37.7f},{4.9f,37.8f}},19,.16f);add({{4.5f,34.5f},{5.0f,34.6f},{5.7f,35.9f},{5.2f,36.0f}},12,.18f);}
 {M bk=mt(0x161718,.6f);for(int k=0;k<3;k++){vector<V> w;for(int i=0;i<9;i++){float t=i/8.f,x=ler(7.0f,4.9f,t)+rnd(-.12f,.12f),z=ler(40.2f,36.2f,t)+(k-1)*.22f+rnd(-.12f,.12f)-1.0f*sinf(t*PI)*(k==1);w.push_back({x,h(x,z)+.012f,z});}wire(w,.0035f,bk,4,4);}}
 {V o{5.76f,h(5.76f,36.25f)-.1f,36.25f};auto ax=curve(vector<V>{o,o+V{-.03f,1.3f,.01f},o+V{-.06f,2.8f,.02f},o+V{-.09f,4.0f,.04f},o+V{-.10f,4.9f,.04f}},8);M bk=mt(0x6c5348,.9f,9,.5f,.25f),wr=mt(0x2a1e1a,.7f);for(size_t i=0;i+1<ax.size();i++){float u=i/float(ax.size()-1),e=i<3?.05f*(3-i)/3.f:0,e1=i<2?.05f*(2-i)/3.f:0;rod(ax[i],ax[i+1]+norm(ax[i+1]-ax[i])*.02f,.185f-.06f*u+e,bk,20,.185f-.06f*(i+1)/float(ax.size()-1)+e1);}
  float a=0;vector<V> w;for(float t=.03f;t<.66f;t+=.0022f){float q=t*(ax.size()-1);int i=q;V p=ler(ax[i],ax[i+1],q-i);a+=.628f*(1+.25f*sinf(t*90));float r=.1935f-.06f*t+(t<.075f?.05f*(1-t/.075f):0);w.push_back(p+V{cosf(a)*r,.02f*sinf(a*1.0f+t*40),sinf(a)*r});}wire(w,.0045f,wr,1,4);
  for(size_t i=5;i<w.size();i+=11)ball(w[i],{.0065f,.0065f,.0065f},mt(0xd8d4c2,.4f),6,4);
  putTree(f.camp[2],o+V{-.09f,1.15f,.04f},40,.80f);}
}
