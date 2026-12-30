#pragma once
// 不鏽鋼板畫布：上下漸層、水平刷痕、低頻髒汙、指定位置的柔邊明暗斑與弧形刮痕。blot：u v ru rv 增益
Canvas sheet(int W,int H,u32 seed,V top,V bot,float brush,const vector<array<float,5>>&blot,int scr,float mott){Canvas c(W,H);Seed sd(seed);float o=rnd(0,50);for(int y=0;y<H;y++)for(int x=0;x<W;x++){float u=(x+.5f)/W,v=(y+.5f)/H,as=float(W)/H;V k=ler(top,bot,v);float f=1+mott*(fbm({u*as*3.2f+o,v*3.2f,1.5f},5)-.5f)*2+mott*.7f*(fbm({u*as*9+o,v*1.6f,4.5f},4)-.5f)+brush*(vnoise({u*as*5+o,v*H*.8f,2.f})-.5f)+brush*.6f*(vnoise({u*W*.9f,v*as*3,7.f})-.5f);for(auto&b:blot)f*=1+b[4]*expf(-sq((u-b[0])/b[2])-sq((v-b[1])/b[3]));f=powf(max(.05f,f),1/2.2f);c.pix[y*W+x]=color(k*f);}
 for(int i=0;i<scr;i++){float x=rnd(0,W),y=rnd(0,H),a=rnd(-.9f,.2f),l=rnd(8,60),cv=rnd(-.03f,.03f),al=rnd(.05f,.22f);for(int k=0;k<l;k++){c.dot2(x,y,.7f,0xf0ece4,al*(1-k/l));x+=cosf(a);y+=sinf(a);a+=cv;}}return c;}
// R9 電梯門面：座標由 1040、1050、1060、1075、1085、1095 六格交會（同一牆面、門片後縮 0.30 m，點位誤差約 1 cm）
void wheelchair(Canvas&c,float x,float y,float k,int col){c.dot2(x-.10f*k,y-.40f*k,.085f*k,col);c.line(x-.10f*k,y-.27f*k,x-.06f*k,y+.06f*k,.10f*k,col);c.line(x-.08f*k,y-.10f*k,x+.16f*k,y-.10f*k,.075f*k,col);c.line(x-.06f*k,y+.06f*k,x+.20f*k,y+.06f*k,.09f*k,col);c.line(x+.20f*k,y+.06f*k,x+.32f*k,y+.36f*k,.09f*k,col);
 for(int i=0;i<26;i++){float a=.35f+i*(4.2f/25),b=a+.17f;c.line(x-.02f*k+cosf(a)*.29f*k,y+.16f*k+sinf(a)*.27f*k,x-.02f*k+cosf(b)*.29f*k,y+.16f*k+sinf(b)*.27f*k,.075f*k,col);}}
void person(Canvas&c,float x,float y,float k,int col,int kind){c.dot2(x,y-.40f*k,.10f*k,col);if(kind==0){c.line(x,y-.22f*k,x,y+.08f*k,.20f*k,col);c.line(x-.04f*k,y+.05f*k,x-.05f*k,y+.46f*k,.08f*k,col);c.line(x+.04f*k,y+.05f*k,x+.05f*k,y+.46f*k,.08f*k,col);}
 else if(kind==1){c.line(x,y-.22f*k,x-.02f*k,y+.08f*k,.15f*k,col);c.ellipse(x+.06f*k,y-.02f*k,.12f*k,.14f*k,col);c.line(x-.02f*k,y+.05f*k,x-.03f*k,y+.46f*k,.09f*k,col);}
 else if(kind==2){c.line(x-.02f*k,y-.24f*k,x-.12f*k,y+.06f*k,.14f*k,col);c.line(x-.12f*k,y+.06f*k,x-.10f*k,y+.46f*k,.09f*k,col);c.line(x,y-.14f*k,x+.14f*k,y+.02f*k,.05f*k,col);c.line(x+.15f*k,y,x+.15f*k,y+.46f*k,.03f*k,col);}
 else{c.line(x,y-.22f*k,x-.03f*k,y+.10f*k,.15f*k,col);c.line(x-.03f*k,y+.08f*k,x+.02f*k,y+.46f*k,.09f*k,col);c.line(x-.02f*k,y-.14f*k,x-.20f*k,y+.04f*k,.05f*k,col);c.line(x-.20f*k,y,x-.12f*k,y+.40f*k,.04f*k,col);c.ellipse(x-.24f*k,y+.24f*k,.12f*k,.12f*k,col);}}
const V LO{-6.63f,0,-49.22f},LE{.98979f,0,-.14251f},LN{.14251f,0,.98979f};   // 門面牆：原點、往東方向、朝外法線
void liftFace(M wall,M lower,M joint,M steel,M dark){
 F fb{LO,LE,Y,LN};Local l(fb);const float R0=.30f,R1=3.21f,JY=2.065f;
 holed(R0,.4f,R1,4.82f,.35f,{{1.197f,.4f,2.352f,3.125f}},wall);face({R0,4.82f,0},{R1,4.82f,0},{1.6f,4.85f,0},{R0,5.0f,0},wall);
 bounds({R0-.002f,JY-.006f,-.01f},{1.197f,JY+.006f,.002f},joint);bounds({2.45f,JY-.006f,-.01f},{R1,JY+.006f,.002f},joint);bounds({R0-.004f,.4f,-.2f},{1.196f,JY-.006f,.003f},lower);bounds({2.45f,.4f,-.2f},{R1+.003f,JY-.006f,.003f},lower);
 M fs=mt(0xa29688,.36f,10,.35f,1,0,0,1),js=mt(0xd0bcab,.30f,10,.35f,1,0,0,1),dr=mt(0xafa8a2,.30f,10,.35f,1,0,0,1),rv=mt(0xa9a29a,.30f,10,.30f,1,0,0,1),rb=mt(0xc4bcae,.34f,10,.25f,0,0,0,1),bg=mt(0x0a0a0a,.16f,0),bk=mt(0x141414,.7f);
 // 鋼框：左、右、上緣；四面內縮側板
 bounds({1.197f,.76f,-.30f},{1.328f,3.125f,.010f},fs);bounds({1.197f,3.088f,-.30f},{2.352f,3.125f,.010f},fs);bounds({2.238f,2.24f,-.02f},{2.352f,3.125f,.010f},fs);bounds({2.214f,.78f,-.02f},{2.352f,2.24f,.008f},js);bounds({2.214f,2.24f,-.02f},{2.24f,2.80f,.008f},js);
 bounds({2.212f,.78f,-.31f},{2.30f,3.1f,-.004f},rv);bounds({2.2105f,1.815f,-.30f},{2.215f,1.988f,-.004f},rb);bounds({2.2105f,2.32f,-.30f},{2.215f,2.46f,-.004f},mt(0x8d9ca4,.26f,10,.2f,0,0,0,1));bounds({2.2095f,2.03f,-.17f},{2.215f,2.065f,-.085f},bk);bounds({2.205f,2.035f,-.115f},{2.215f,2.078f,-.10f},bk);
 bounds({1.328f,2.775f,-.32f},{2.24f,3.09f,-.02f},bk);
 // 藍色電梯燈箱
 {Canvas e(910,303,0x0a6cbc);const int w=0xf2f6fa;auto arrow=[&](float x,float y0,float y1){float s=y1<y0?-1:1;e.line(x,y0,x,y1-s*6,11,w);e.line(x-22,y1-s*24,x,y1-s*3,11,w);e.line(x+22,y1-s*24,x,y1-s*3,11,w);};arrow(137,97,33);arrow(205,35,99);
  e.fill(102,119,143,147,w);e.fill(112,129,123,127,0x0a6cbc);person(e,140,192,108,w,0);wheelchair(e,194,214,82,w);e.fill(365,114,176,61,0x1a1214);
  e.fx.bold=.02f;e.text(655,115,98,"電梯",w,4);e.fx.bold=.01f;e.text(657,168,50,"Elevator",w,4,.98f);e.text(656,214,37,"エレベーター",w,3,.87f);e.text(657,266,41,"엘리베이터",w,3,.96f);
  e.art("elev_box");bounds({1.330f,2.782f,-.05f},{2.238f,3.085f,.012f},mt(0x0a6cbc,.4f));quadUV({1.328f,2.782f,.0135f},{2.238f,2.782f,.0135f},{2.238f,3.085f,.0135f},{1.328f,3.085f,.0135f},e.material(.35f,0,.22f));
  block({1.694f,2.795f,.012f},{1.904f,2.845f,.052f},mt(0xc6c4bc,.35f,10,.3f,0,0,0,.6f),.004f);}
 // 門片、玻璃、中縫
 bounds({1.30f,.78f,-.34f},{2.216f,2.80f,-.300f},dr);auto gl=[&](float a,float b,float c,float d){bounds({a-.008f,c-.008f,-.31f},{b+.008f,d+.008f,-.2990f},bk);quadUV({a,c,-.2985f},{b,c,-.2985f},{b,d,-.2985f},{a,d,-.2985f},bg);};gl(1.48f,1.757f,.985f,2.375f);gl(1.866f,2.147f,.978f,2.379f);bounds({1.808f,.78f,-.31f},{1.812f,2.78f,-.2985f},bk);bounds({2.203f,.78f,-.31f},{2.216f,2.79f,-.2980f},bk);
 {Canvas p(690,242,0x2478b4);p.fill(4,52,682,134,0xdde9f0);p.fx.bold=.02f;p.text(250,38,30,"Please give way to",0xd8ecf8,4);for(int i=0;i<6;i++){float x=30+i*131;person(p,x,118,120,0x1d4a70,i%4);for(int j=0;j<2;j++)p.fill(x-38,196+j*18,int(76-22*j),8,0xc6dfee);}p.fill(680,0,10,242,0xb9d4e4);p.fill(0,236,690,6,0xa9cce0);
  p.art("giveway",.9f);quadUV({1.47f,2.414f,-.2975f},{2.158f,2.414f,-.2975f},{2.158f,2.656f,-.2975f},{1.47f,2.656f,-.2975f},p.material(.35f));}
 {Canvas p(214,242,0x55585a);p.fx.bold=.03f;p.text(14,28,22,"請勿倚靠車門",0xd0d2d2,4,1.2f);p.text(30,52,18,"DO NOT LEAN",0xb8baba,4);p.fill(0,62,214,180,0xdfe0de);Seed sd(34);for(int i=0;i<26;i++){float x=rnd(14,96),y=rnd(84,196);p.line(x,y,x+rnd(-18,18),y+rnd(-20,20),rnd(2,4),0x8a8d8e);}p.line(110,80,110,200,4,0x6b6e70);p.line(20,200,196,200,4,0x55585a);person(p,162,140,96,0x202326,2);p.fill(116,176,50,28,0x202326);p.fill(24,212,160,9,0x3a3d40);p.fill(24,226,110,7,0x6b6e70);
  p.art("nolean",.9f);quadUV({1.866f,1.785f,-.2965f},{2.080f,1.785f,-.2965f},{2.080f,2.027f,-.2965f},{1.866f,2.027f,-.2965f},p.material(.4f));}
 {Canvas p(48,150,0xe8e2cc);p.fill(8,30,32,112,0xd99a3c);p.dot2(24,16,10,0x9aa0a0);p.fill(14,52,20,34,0x9c4a22);p.fill(14,96,20,30,0xb8662c);quadUV({2.128f,1.880f,-.2963f},{2.174f,1.880f,-.2963f},{2.174f,2.028f,-.2963f},{2.128f,2.028f,-.2963f},p.material(.4f));}
 // 右側門框上的按鈕、感應窗與輪椅標誌
 bounds({2.283f,1.985f,0},{2.317f,2.078f,.0105f},bk);{M rg=mt(0xb9b4aa,.4f,10,.2f,0,0,0,.5f);for(float y:{1.832f,1.596f,1.540f}){rod({2.305f,y,.006f},{2.305f,y,.013f},.017f,rg,14);rod({2.305f,y,.006f},{2.305f,y,.0145f},.011f,mt(0x8a8580,.5f),12);}M rd(0xe05858,.5f,0,.35f,0,19);bounds({2.288f,1.480f,0},{2.324f,1.500f,.0125f},rd);bounds({2.292f,1.700f,0},{2.312f,1.730f,.0115f},mt(0x38404c,.5f));}
 {Canvas w(133,139,0x2c3234);wheelchair(w,64,68,112,0xd9dccb);quadUV({2.203f,2.455f,.0125f},{2.336f,2.455f,.0125f},{2.336f,2.594f,.0125f},{2.203f,2.594f,.0125f},w.material(.5f));}
 // 白磁磚條、垂直牆面的防洪閘板槽（兩片鋼板夾一道溝）
 bounds({2.352f,.78f,-.02f},{2.452f,2.26f,.004f},mt(0xd4d2ce,.35f,5,.10f,.041f,.75f,.09f));
 {M a=mt(0x93948e,.34f,10,.4f,1,0,0,1),b=mt(0x8d8986,.32f,10,.45f,1,0,0,1);auto pl=[&](P2 p,P2 q,M m){V t=norm(V{q[0]-p[0],0,q[1]-p[1]}),n{-t.z,0,t.x};if(n.x>0)n=-n;V A{p[0],.78f,p[1]},B{q[0],.78f,q[1]},T=Y*(2.244f-.78f);face(A,B,B+T,A+T,m);V o=n*(-.03f);face(B,B+o,B+o+T,B+T,m);face(B+o,A+o,A+o+T,B+o+T,m);face(A+T,B+T,B+o+T,A+o+T,m);};
  pl({2.452f,.0f},{2.408f,.108f},a);pl({2.420f,.10f},{2.416f,.135f},bk);pl({2.402f,.124f},{2.354f,.332f},b);for(float y:{1.962f,1.587f,1.283f,.970f})ball({2.374f,y,.250f},{.006f,.012f,.010f},bk,8,6);bounds({2.350f,.78f,.326f},{2.366f,2.246f,.336f},mt(0x8a8276,.4f,10,.2f,1,0,0,.7f));}
 // 注意事項與通知
 {Canvas n(386,402,0xe3e4e0);n.fill(0,0,386,56,0x22272b);n.fx.bold=.03f;n.text(56,34,30,"進入地下街注意事項",0xf0f1f1,4);n.fx.bold=0;n.text(66,49,12,"Regulations of Underground Mall",0xc8cccc,4);Seed sd(33);const int rd=0xb8434a;
  for(int r=0;r<4;r++)for(int k=0;k<2;k++){float x=44+k*202,y=112+r*82;bool red=r<2||(r==2&&k==1);if(red){n.ellipse(x,y,37,37,rd);n.ellipse(x,y,29,29,0xe3e4e0);person(n,x+rnd(-4,4),y,50,0x2a2d30,int(rng()%4));n.line(x-24,y-24,x+24,y+24,8,rd);}else if(r==2)person(n,x,y,76,0x2a2d30,1);else{n.ellipse(x,y,32,30,0x2c3338);person(n,x,y,50,0xe3e4e0,k?3:2);}
   for(int j=0;j<4;j++)n.fill(int(x+48),int(y-26+j*15),int(rnd(50,98)),j%2?5:8,j%2?0x9a9d9e:0x5c6064);}
  n.art("rules",.95f);bounds({2.340f,2.243f,0},{2.724f,2.645f,.010f},mt(0xd0d2d0,.5f));quadUV({2.340f,2.243f,.0115f},{2.724f,2.243f,.0115f},{2.724f,2.645f,.0115f},{2.340f,2.645f,.0115f},n.material(.4f));}
 {Canvas n(271,401,0xd3dbe4);n.poly({{0,0},{271,0},{271,34},{190,38},{120,62},{0,66}},0x1c74a6);n.fx.bold=.04f;n.text(18,38,26,"公告 Notice",0xd8e8f0,4);Seed sd(35);n.fx.bold=0;for(int i=0;i<21;i++)if(i%6!=5)n.fill(24,92+i*13,int(rnd(120,222)),4,0x99a2ab);n.fill(150,372,96,12,0x8c98a4);
  n.art("notice",.92f);bounds({2.747f,2.240f,0},{3.018f,2.641f,.008f},mt(0xc4ccd4,.5f));quadUV({2.747f,2.240f,.0095f},{3.018f,2.240f,.0095f},{3.018f,2.641f,.0095f},{2.747f,2.641f,.0095f},n.material(.4f));}
 // 不鏽鋼箱體：上下兩片門板、淺色摺邊、接縫水泥屑
 {M a=mt(0xafaa9f,.36f,10,.75f,0,0,0,1),b=mt(0xc1bbb2,.34f,10,.65f,0,0,0,1),e=mt(0xc8c4b8,.34f,10,.3f,0,0,0,1);const float D=.30f;auto P=[&](float t,float y,float z){return V{ler(-.238f,1.112f,t)+(y<1.7f?ler(.028f,.026f,t):0),y,z};};
  V tl=P(0,2.277f,D),tr=P(1,2.262f,D),ml=P(0,1.800f,D),mr=P(1,1.790f,D),bl=P(0,.905f,D),br=P(1,.795f,D);V k{0,0,-.06f};
  V dl{.014f,0,0};quadUV(ml,mr,tr,tl,sheet(420,150,361,V{.300f,.298f,.275f},V{.285f,.283f,.265f},.10f,{{.10f,.4f,.10f,.6f,.25f},{.45f,.5f,.30f,.5f,-.22f},{.95f,.3f,.06f,.6f,.35f}},26,.22f).material(.4f));quadUV(bl,br,mr+dl,ml+dl,sheet(420,300,362,V{.325f,.325f,.325f},V{.43f,.415f,.405f},.08f,{{.42f,.28f,.34f,.26f,-.25f},{.05f,.1f,.05f,.2f,.35f},{.75f,.5f,.3f,.4f,-.08f},{.12f,.85f,.16f,.25f,.12f}},60,.16f).material(.4f));face(tl,tr,tr+k,tl+k,e);face(br,br+k,tr+k,tr,a);face(bl+k,bl,tl,tl+k,a);
  auto strip=[&](V p,V q,float r,M m){beam(p,q,r,r*.7f,m,.002f,Y);};V o{0,0,.004f};strip(tl+o,tr+o,.009f,e);strip(tr+o,mr+o,.011f,e);strip(mr+o,br+o,.010f,e);strip(tl+o,ml+o,.013f,e);strip(ml+o,bl+o,.013f,mt(0x86827a,.34f,10,.5f,1,0,0,1));strip(ml+o*1.5f,mr+o*1.5f,.012f,mt(0xaaa69c,.4f,10,.4f,0,0,0,.8f));strip(bl+o,br+o,.007f,e);
  Seed sd(36);M cr=mt(0x9a968e,.9f,3,.5f);for(int i=0;i<34;i++){float t=i<16?rnd(.02f,.30f):i<26?rnd(.44f,.60f):rnd(.6f,1);V p=ler(ml,mr,t);ball(p+V{0,.011f,.004f},{rnd(.006f,.022f),rnd(.002f,.005f),.005f},cr,8,5);}bounds({.86f,2.262f,-.01f},{1.305f,2.288f,.10f},mt(0xc2bcb0,.85f,3,.8f));}
 // 門檻、斜坡鋼板、導盲磚（地面座標由 1085 格投到鋪面高度）
 auto G=[&](P2 p,float h){V q=fb({p[0],0,p[1]});return V{p[0],gA(q.x,q.z)+h,p[1]};};auto gq=[&](P2 a,P2 b,P2 c,P2 d,M m,float h){quadUV(G(a,h),G(b,h),G(c,h),G(d,h),m);};
 {V a=G({1.27f,.187f},.022f),b=G({2.37f,.014f},.022f),c{2.37f,.800f,-.32f},d{1.27f,.800f,-.32f};face(a,b,c,d,mt(0xb8a796,.6f,3,.8f));face(a-Y*.05f,b-Y*.05f,b,a,mt(0x3e3a36,.7f));}
 {M sl=mt(0x76797e,.55f,11,.45f),sc=mt(0x8d8e90,.6f,11,.9f);vector<P2> n={{1.27f,.187f},{1.62f,.13f},{2.0f,.072f},{2.345f,.02f}},f={{1.19f,.712f},{1.56f,.675f},{1.92f,.637f},{2.275f,.60f}};for(int i=0;i<3;i++)gq(f[i],f[i+1],n[i+1],n[i],i?sl:sc,.007f);}
 M t1=mt(0xc9a05c,.7f,18),t2=mt(0xe0932c,.7f,18);gq({2.062f,.618f},{2.270f,.600f},{2.318f,.320f},{2.119f,.324f},t1,.012f);gq({2.377f,.639f},{2.607f,.625f},{2.634f,.349f},{2.386f,.353f},t2,.012f);(void)steel;(void)dark;}
