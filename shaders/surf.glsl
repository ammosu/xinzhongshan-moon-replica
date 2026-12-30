// 材質：全部程序式，座標用世界座標（實例用物體座標），貼圖只來自程式畫的 Canvas
struct Surf{vec3 alb;float rough,spec,metal,trans;vec3 emit,n,tcol;};
vec3 lin(vec3 c){return pow(c,vec3(2.2));}
vec4 texel(Material m,vec2 uv){ // rgb 線性、a 為最高位元組
 int w=int(m.uv.z),h=int(m.uv.w);uint o=uint(m.uv.x)+uint(m.uv.y)*65536u;vec2 p=uv*vec2(w,h)-.5;ivec2 i=ivec2(floor(p));vec2 f=p-vec2(i);
 #define TX(a,b) unpackUnorm4x8(texels[o+uint(clamp(i.x+a,0,w-1)+clamp(i.y+b,0,h-1)*w)]).zyxw
 vec4 A=TX(0,0),B=TX(1,0),C=TX(0,1),D=TX(1,1);A.rgb=lin(A.rgb);B.rgb=lin(B.rgb);C.rgb=lin(C.rgb);D.rgb=lin(D.rgb);return mix(mix(A,B,f.x),mix(C,D,f.x),f.y);
}
// 鋪面沿坡道的低頻色偏（z、r、g、b）：每 3 公尺量一次原片與重製的中位數比例，三類鋪面各一條曲線
const vec4 PT0[12]=vec4[](vec4(-8,1,1,1),vec4(-14,1.02,.98,.95),vec4(-17.5,1.19,1.10,1.06),vec4(-21,1.25,1.13,1.09),vec4(-24.5,1.19,1.10,1.08),vec4(-27.5,1.09,1.06,1.05),vec4(-30,.98,.98,1.01),vec4(-33,.94,.97,1.01),vec4(-36,1.03,1.02,1.),vec4(-39.5,1.09,1.05,1.),vec4(-42.5,1.02,1.,1.),vec4(-47,.92,.93,.95));
const vec4 PT3[12]=vec4[](vec4(-8,1.04,1.02,1.02),vec4(-11,.95,.95,.97),vec4(-15,1.08,1.09,1.10),vec4(-18,1.30,1.20,1.15),vec4(-21,1.36,1.24,1.17),vec4(-24.5,.97,.99,.97),vec4(-27,.89,.90,.89),vec4(-30,.93,.95,.94),vec4(-33,.82,.84,.86),vec4(-39,1.08,1.07,1.07),vec4(-42.5,1.17,1.16,1.16),vec4(-46.5,.90,.93,.98));
const vec4 PT6[5]=vec4[](vec4(-30,.82,.85,.86),vec4(-33,.78,.82,.86),vec4(-36,1.33,1.26,1.20),vec4(-39,1.50,1.42,1.35),vec4(-42,1.32,1.27,1.23));
vec3 ptint(int c,float z){
 #define PTL(A,N) {if(z>=A[0].x)return A[0].yzw;for(int i=1;i<N;i++)if(z>=A[i].x)return mix(A[i].yzw,A[i-1].yzw,(z-A[i].x)/(A[i-1].x-A[i].x));return A[N-1].yzw;}
 if(c==0)PTL(PT0,12) if(c==3)PTL(PT3,12) if(c==6)PTL(PT6,5) return vec3(1);}
vec3 bump(vec3 n,vec3 p,float f,float a){
 float e=.35/f,c=noise(p*f);vec3 g=vec3(noise((p+vec3(e,0,0))*f)-c,noise((p+vec3(0,e,0))*f)-c,noise((p+vec3(0,0,e))*f)-c);return normalize(n-a*(g-n*dot(g,n)));
}
// 石粒：三維 Voronoi 切片，任何曲面都不需展開。回傳 x 到邊界距離、y 石粒亂數、z 第二亂數、w 粒心高度
vec4 stones(vec3 k,float jit){
 vec3 ip=floor(k);float d1=9.,d2=9.;uint id=0u;
 for(int x=-1;x<=1;x++)for(int y=-1;y<=1;y++)for(int z=-1;z<=1;z++){ivec3 c=ivec3(ip)+ivec3(x,y,z);uint h=hi3(c);vec3 j=vec3(h&1023u,(h>>10)&1023u,(h>>20)&1023u)/1023.;vec3 e=vec3(c)+.5+jit*(j-.5)-k;float q=dot(e,e);if(q<d1){d2=d1;d1=q;id=h;}else if(q<d2)d2=q;}
 d1=sqrt(d1);d2=sqrt(d2);uint g=hash(id^0x5bd1e995u);return vec4(d2-d1,float(g&65535u)/65535.,float(g>>16)/65535.,d1);
}
// 鋪面資訊圖：每格 2 公分。回傳 x 石料 A 側的有號距離、y 到切縫距離、z 色調；cls 為兩側石料編號
const float GC=.02;float JT=0.; // JT：最近切縫的色調
vec3 groundAt(vec2 xz,out ivec2 cls){
 vec2 o=vec2(intBitsToFloat(int(gm[0])),intBitsToFloat(int(gm[1])));int nx=int(gm[2]),nz=int(gm[3]);vec2 p=(xz-o)/GC-.5;ivec2 i=clamp(ivec2(floor(p)),ivec2(0),ivec2(nx-2,nz-2));vec2 f=clamp(p-vec2(i),0.,1.);
 uint T[4]=uint[4](gm[4+i.x+i.y*nx],gm[5+i.x+i.y*nx],gm[4+i.x+(i.y+1)*nx],gm[5+i.x+(i.y+1)*nx]);float w[4]=float[4]((1.-f.x)*(1.-f.y),f.x*(1.-f.y),(1.-f.x)*f.y,f.x*f.y);
 int b=0;float bd=9.;for(int k=0;k<4;k++){float a=abs(float(T[k]&1023u)/1023.-.5);if(a<bd){bd=a;b=k;}}   // 以離分界最近的格子決定兩側石料
 int lo=int((T[b]>>10)&7u),hi=int((T[b]>>13)&7u);cls=ivec2(lo,hi);vec3 r=vec3(0);
 for(int k=0;k<4;k++){float d=float(T[k]&1023u)/1023.-.5;int l=int((T[k]>>10)&7u),h=int((T[k]>>13)&7u);if(l!=lo||h!=hi){int me=d>=0.?l:h;d=me==lo?abs(d):me==hi?-abs(d):0.;}r+=w[k]*vec3(d*.2,0.,.5+1.4*float(T[k]>>26)/63.);}
 r.y=.1;for(int k=0;k<4;k++){int j=int((T[k]>>16)&1023u);if(j==0)continue;int q=4+nx*nz+(j-1)*5;vec2 a=vec2(uintBitsToFloat(gm[q]),uintBitsToFloat(gm[q+1])),b=vec2(uintBitsToFloat(gm[q+2]),uintBitsToFloat(gm[q+3]))-a,v=xz-a;float dj=length(v-b*clamp(dot(v,b)/dot(b,b),0.,1.));if(dj<r.y){r.y=dj;JT=uintBitsToFloat(gm[q+4]);}}return r;
}
// 洗石子：st 0 淺色（密排米粒狀石粒、深色縫）、1 中灰（疏密不一的細白粒）、2 深色（低反差、少量深孔）、3 牆面、4 深底疏白點。
// 回傳平均約為 1 的倍率，並改法線。每種的粒距（每公尺粒數）與反差放在 ctl[8..10]
vec3 aggregate(vec3 p,int st,float fw,bool coarse,inout vec3 n,out float gloss){
 gloss=0.;if(coarse)return vec3(1);float s=st==3?ctl[8].z:st==1?ctl[8].y:st==2?ctl[8].x:st==4?ctl[9].w:ctl[8].w;
 float zone=noise(vec3(p.xz*.37,5.));float fore=st==0?smoothstep(-33.,-37.,p.z):0.;if(st==0)s*=mix(zone>.5?1.:1.45,1.02,step(.5,fore));                                              // 淺色石料有粗細兩種批次
 float n1=noise(p*s*.33+3.)-.5,n2=noise(p*s*.14)-.5,n3=noise(p*s*.05+7.)-.5;
 float cl=(ctl[11].x*n1+ctl[11].y*n2+ctl[11].z*n3)*(st==3?.55:1.);                                                                // 多尺度疏密
 float det=1.-smoothstep(.55,2.2,fw*s*.6),con=(st==3?ctl[10].z:st==1?ctl[10].y:st==2?ctl[10].x:st==4?ctl[10].w:ctl[11].w);
 float far=1.+con*(st==2?.35:.8)*(ctl[11].y*n2+ctl[11].z*n3);if(det<=0.)return vec3(far);
 vec3 q=p*s;q+=(vec3(noise(q*.8),noise(q*.8+17.),noise(q*.8+37.))-.5)*.75;vec4 v=stones(q,.95);float z=fract(v.z*7.31),aa=clamp(fw*s*.7,.06,.5),c;
 // 共同的底：石粒之間的深色縫，寬度隨疏密改變；c 為石粒明度
 // 石粒為大小不一的圓粒：同時受鄰粒邊界與自身半徑限制
 float gap=.10-.24*cl,rad=st==2?9.:(st==0||st==3?mix(.42,.70,sqrt(z)):mix(.28,.64,z*z*.5+.5*v.z))*(1.+.5*cl)+.30*(noise(q*2.9+9.)-.5),k=smoothstep(gap-aa*.4,gap+aa*.4+.12,v.x)*smoothstep(.07+aa*.5,-.07-aa*.5,v.w-rad);
 if(fore>.5){                                                                                 // 出口前庭：淺色碎石為底、散布深灰石粒（亮度分布偏暗尾）
  float pd=.40+.16*smoothstep(-39.,-44.,p.z)-.85*cl,kd=step(v.y,pd)*smoothstep(.07+aa*.5,-.07-aa*.5,v.w-(.50+.24*z)-.24*(noise(q*2.9+9.)-.5)),lt=1.26+.40*(v.z-.5)-.14*(1.-smoothstep(.0,.16+aa*.4,v.x));c=mix(lt,.26+.26*z,kd);c/=.92;con*=.98+.28*smoothstep(-39.,-45.,p.z);
 }else if(st==0||st==3){float dk=.14-.30*cl;c=mix(.27,v.y<dk?.40+.3*v.z:.95+.80*v.z,k);c/=.90;                        // 密排：米粒狀淺色石粒
 }else if(st==1){float pr=.68+1.0*cl;c=mix(.42+.30*(noise(q*1.9+31.)-.5),v.y<pr?1.15+1.0*v.z:.40+.62*v.z,k);c/=.97;                      // 中灰：淺色粒約四成
 }else if(st==2){float pr=.29-.30*cl;c=mix(.42,v.y<pr?.18+.30*v.z:v.y>.93?1.6+.4*z:1.00+.42*v.z,k);c/=.89;        // 深色：小黑孔，偶有亮粒
 }else{float pr=.40+.85*cl;c=mix(.50,v.y<pr?1.9+1.4*v.z:.40+.66*v.z,k);c/=1.02;}                                  // 深底疏白點
 vec3 o=vec3(max(.06,mix(far,1.+(c*(1.+cl*.25)-1.)*con,det)));o*=vec3(1)+(vec3(v.z,fract(v.z*7.3),fract(v.z*13.7))-.5)*.08*det;
 vec3 rr=normalize(vec3(v.y,v.z,fract(v.y*17.3))-.5);n=normalize(n+.22*det*(rr-n*dot(rr,n)));gloss=det*smoothstep(0.,.3,v.x);return o;
}
vec4 glassAt(Hit h){ // rgb 透過率、a 不透明度（貼紙、窗貼）
 Material m=mat[h.m];if(m.uv.z>1.5){vec4 t=texel(m,h.uv);return vec4(lin(m.base.rgb),1.-t.a);}
 return vec4(lin(m.base.rgb),m.uv.x);
}
// 垂直水痕：q.x 沿牆、q.y 高度
float streak(vec2 q,float f,float seed){float wob=.10*(noise(vec3(q.x*2.3,q.y*.9,seed))-.5);return fbm(vec3((q.x+wob)*f,q.y*f*.055,seed),4);}
#ifdef ROUTE
// 全程鋪面圖：沿路線的帶狀地圖，每格 5 公分；每列有自己的 x 起點。格子內容同 groundAt，但切縫編號 16 位元、沒有色調
const vec4 RC[4]=vec4[](vec4(.312,.320,.332,0),vec4(.292,.296,.304,1),vec4(.197,.204,.216,2),vec4(.405,.42,.445,0));
vec3 routeAt(uint b,vec2 xz,out ivec2 cls){
 const float C=.05;int nx=int(gm[b]),nz=int(gm[b+1u]);float z0=uintBitsToFloat(gm[b+2u]);float v=(xz.y-z0)/C-.5,u=xz.x/C-.5;int j=int(floor(v)),iu=int(floor(u));vec2 f=vec2(u-floor(u),v-floor(v));cls=ivec2(0);uint D=b+4u+uint(nz);if(j<0||j>=nz-1)return vec3(.2,.1,1);
 int i0=iu-int(gm[b+4u+uint(j)]),i1=iu-int(gm[b+5u+uint(j)]);if(min(i0,i1)<0||max(i0,i1)>=nx-1)return vec3(.2,.1,1);uint r0=D+uint(j*nx+i0),r1=D+uint((j+1)*nx+i1);
 uint T[4]=uint[4](gm[r0],gm[r0+1u],gm[r1],gm[r1+1u]);float w[4]=float[4]((1.-f.x)*(1.-f.y),f.x*(1.-f.y),(1.-f.x)*f.y,f.x*f.y);int q=0;float bd=9.;for(int k=0;k<4;k++){float a=abs(float(T[k]&1023u)/1023.-.5);if(a<bd){bd=a;q=k;}}
 int lo=int((T[q]>>10)&7u),hi=int((T[q]>>13)&7u);cls=ivec2(lo,hi);vec3 r=vec3(0,.1,1);
 for(int k=0;k<4;k++){float d=float(T[k]&1023u)/1023.-.5;int l=int((T[k]>>10)&7u),h=int((T[k]>>13)&7u);if(l!=lo||h!=hi){int me=d>=0.?l:h;d=me==lo?abs(d):me==hi?-abs(d):0.;}r.x+=w[k]*d*.4;}
 uint J=D+uint(nx*nz);for(int k=0;k<4;k++){uint n=T[k]>>16;if(n==0u)continue;uint s=J+(n-1u)*4u;vec2 a=vec2(uintBitsToFloat(gm[s]),uintBitsToFloat(gm[s+1u])),e=vec2(uintBitsToFloat(gm[s+2u]),uintBitsToFloat(gm[s+3u]))-a,g=xz-a;r.y=min(r.y,length(g-e*clamp(dot(g,e)/dot(e,e),0.,1.)));}
 return r;
}
#endif
Surf surf(Hit h,vec3 d,float path,bool coarse){
 Material m=mat[h.m];Surf s;s.alb=lin(m.base.rgb);s.rough=m.base.w;s.metal=m.props.x;s.spec=.04;s.trans=0.;s.n=h.n;s.tcol=vec3(1);s.emit=s.alb*m.props.y;
 int ty=int(m.props.w+.5);vec3 p=h.p;float fw=path/pc.eye.w;vec2 w=abs(h.g.y)>.7?p.xz:vec2(abs(h.g.x)>abs(h.g.z)?p.z:p.x,p.y);
 float P=m.uv.x,Q=m.uv.y,U=m.uv.z,W=m.uv.w;
 if(ty==1){ // 鋪面
  ivec2 cl;vec3 g=groundAt(p.xz,cl);float aa=max(.0012,fw*.5);float k=cl.x==cl.y?0.:1.-smoothstep(-aa,aa,g.x+.0014*(noise(p*90.)-.5));int c0=k<h3(ivec3(floor(p*4096.)))?cl.x:cl.y;
  vec4 A=ctl[24+cl.x],B=ctl[24+cl.y];float gl;vec4 M0=c0==cl.x?A:B;vec3 c=mix(A.rgb*ptint(cl.x,p.z),B.rgb*ptint(cl.y,p.z),k)*aggregate(p,int(M0.w+.5),fw,coarse,s.n,gl);
  if(!coarse){
   float big=fbm(vec3(p.xz*.55,3.),4),md=fbm(vec3(p.xz*2.9,9.),4),fine=noise(vec3(p.xz*31.,2.));
   c*=.82+.24*big+.12*md;c*=1.+.07*(fine-.5);c*=g.z;
   float stain=smoothstep(.58,.76,fbm(vec3(p.xz*1.05,31.),5));c*=mix(vec3(1),vec3(.84,.83,.81),stain);
   // 切縫：灰褐色填縫，局部開口積黑
   float j=g.y,wd=.0046+.0018*noise(vec3(p.xz*9.,1.))+.0012*(noise(vec3(p.xz*70.,4.))-.5);float ln=1.-smoothstep(wd-aa*.7,wd+aa*.9,j);if(JT<-1.5)wd*=1.7;else if(JT>1.5)wd=.0012;else if(JT>.5)wd=wd*.62;float fill=JT>.5?.50+.40*smoothstep(.25,.6,noise(vec3(p.xz*4.3,17.))):JT<-.5?.12*smoothstep(.6,.8,noise(vec3(p.xz*4.3,17.))):smoothstep(.45,.55,noise(vec3(p.xz*.5,17.)))*(p.z>9.?.3:.8);vec3 jc=mix(c*(JT<-1.5?.22:.36),ctl[29].rgb*1.12*(.8+.4*fine)*(.6+.4*min(1.,lum(c)/.30)),fill);c=mix(c,jc,ln*min(1.,wd/aa*1.3)*.80);
   if(cl.x!=cl.y){float bl=1.-smoothstep(.0022,.0022+aa*1.5,abs(g.x)),m=smoothstep(.50,.68,noise(vec3(p.xz*.8,23.)))*(p.z>9.?.25:1.);c=mix(c,mix(c*.45,ctl[29].rgb,m),bl*min(1.,.0035/aa)*.8);}
  }else c*=.97;
  if(W>1.)c*=texel(m,(p.xz-vec2(-16.,-56.))/vec2(26.,68.)).rgb*2.;
  s.alb=c;s.rough=.62;s.spec=.03+.02*gl;
#ifdef ROUTE
 }else if(ty==22){ // 全程鋪面
  ivec2 cl;vec3 g=routeAt(uint(P)+uint(Q)*65536u,p.xz,cl);float aa=max(.0012,fw*.5),k=cl.x==cl.y?0.:1.-smoothstep(-aa,aa,g.x+.0014*(noise(p*90.)-.5)),gl;vec4 A=RC[cl.x&3],B=RC[cl.y&3];int c0=k<h3(ivec3(floor(p*4096.)))?0:1;int st_=int((c0==0?A:B).w+.5);vec3 c=mix(A.rgb,B.rgb,k)*max(vec3(.08),1.+(aggregate(p,st_,fw,coarse,s.n,gl)-1.)*(st_==0?.82:st_==1?1.0:1.4));
  if(!coarse){
   float big=fbm(vec3(p.xz*.55,3.),4),md=fbm(vec3(p.xz*2.9,9.),4),fine=noise(vec3(p.xz*31.,2.));c*=.84+.22*big+.12*md;c*=1.+.07*(fine-.5);c*=mix(vec3(1),vec3(.84,.83,.81),smoothstep(.58,.76,fbm(vec3(p.xz*1.05,31.),5)));
   float wd=.0052+.0018*noise(vec3(p.xz*9.,1.)),ln=1.-smoothstep(wd-aa*.7,wd+aa*.9,g.y);c=mix(c,c*.34,ln*min(1.,wd/aa*1.3)*.85);
   if(cl.x!=cl.y){float bl=1.-smoothstep(.003,.003+aa*1.5,abs(g.x));c=mix(c,c*.42,bl*min(1.,.0045/aa)*.8);}
  }else c*=.97;
  s.alb=c;s.rough=.62;s.spec=.03+.02*gl;
#endif
 }else if(ty==2){ // 洗石子牆：P 石粒反差倍率、Q 水痕強度、U 污漬、W 暖色偏移
  float gl;vec3 c=s.alb*max(vec3(.08),1.+(aggregate(p,W<0.?1:3,fw,coarse,s.n,gl)-1.)*P);W=abs(W);
  if(!coarse){
   float a=streak(w,5.5,3.),b=streak(w,17.,7.),big=fbm(p*.8+4.,4),md=fbm(p*3.1,4),top=fbm(vec3(w.x*2.2,w.y*.5,11.),4);
   float k=.60*smoothstep(.42,.70,a)+.55*smoothstep(.46,.72,b)*smoothstep(.35,.6,top);c*=1.-Q*k*.75;c*=.80+.26*big+.12*md;c*=mix(vec3(1),vec3(1.05,1.,.94),W*(big+.3*k));
   c*=1.-U*.36*smoothstep(.52,.72,fbm(vec3(w*vec2(1.3,.8),21.),5));
   c*=1.+.14*Q*smoothstep(.62,.8,streak(w,29.,15.));
  }
  s.alb=c;s.rough=.7;s.spec=.03+.015*gl;
 }else if(ty==3){ // 清水混凝土：P 水痕、Q 模板縫(寬 U 高 W)
  float big=fbm(p*vec3(.6,.8,.6)+m.base.r*9.,4);if(coarse){s.alb*=.7+.6*big;}else{
  float a=streak(w,4.,3.+m.base.g*5.),b=streak(w,15.,8.),md=fbm(p*2.3+4.,5),f=noise(p*70.),bl=fbm(vec3((w.x+w.y*.4)*1.3,(w.y-w.x*.3)*3.,6.),4);
  vec3 c=s.alb*(.55+.42*big+.26*md+.18*bl+.10*(f-.5));c*=1.-P*(.42*smoothstep(.44,.70,a)+.40*smoothstep(.5,.75,b)*smoothstep(.4,.6,md));
  c*=mix(vec3(1.03,1.,.95),vec3(.98,1.,1.03),md);float hole=smoothstep(.945,.985,noise(vec3(w*38.,3.)))*step(.45,noise(vec3(w*2.,8.)));c*=1.-.45*hole*sat(1.-fw*200.);
  if(Q>0.){vec2 e=abs(fract(w/vec2(U,W)+vec2(.31,.17))-.5)*vec2(U,W);float j=min(U*.5-e.x,W*.5-e.y);c*=1.-Q*(1.-smoothstep(.002,.004+fw,j));vec2 q=abs(fract(w/vec2(U*.5,W*.5)+vec2(.12,.34))-.5)*vec2(U,W)*.5;c*=1.-.35*(1.-smoothstep(.009,.011,length(q-vec2(0))))*step(.0,Q);}
  s.alb=c;s.n=bump(s.n,p,11.,.05);s.n=bump(s.n,p,55.,.08);}
  s.rough=.85;s.spec=.03;
 }else if(ty==4){ // 粉刷漆牆：P 髒污、Q 水平施工線間距
  float big=fbm(p*.5+m.base.r*7.,4);if(!coarse){float a=streak(w,3.2,5.),b=streak(w,14.,9.),md=fbm(p*2.6,5);s.alb*=1.-P*(.55-.55*big)-P*.35*smoothstep(.5,.74,a)-P*.28*smoothstep(.52,.76,b)*smoothstep(.4,.62,md);s.alb*=.97+.06*noise(p*45.);
   s.alb=mix(s.alb,s.alb*vec3(.86,.84,.78),P*smoothstep(.55,.72,md));if(Q>0.){float e=abs(fract(w.y/Q+.03*noise(vec3(w.x*.4,1.,1.)))-.5)*Q;s.alb*=1.-.12*(1.-smoothstep(.004,.006+fw,Q*.5-e));}
   s.n=bump(s.n,p,30.,.05);}s.rough=.9;s.spec=.025;
 }else if(ty==5){ // 磁磚牆（公制 uv）：P 磚寬、Q 磚高、U 縫深、W 每塊色差；磚小於畫素時自動平均
  vec2 q=h.uv/vec2(P,Q);q.x+=.5*mod(floor(q.y),2.)*step(100.,m.props.z);vec2 c=floor(q),e=min(fract(q),1.-fract(q))*vec2(P,Q);float v1=h3(ivec3(c,4)),v2=h3(ivec3(c,9));
  float far=smoothstep(.25,.9,fw/Q);if(!coarse){float j=smoothstep(.001,.0045+fw*.6,min(e.x,e.y));s.alb*=mix(1.+W*(v1-.5)*2.,1.,far*.7);s.alb*=vec3(1.+.10*W*(v2-.5),1.,1.-.10*W*(v2-.5));s.alb*=mix(1.-U,1.,mix(j,1.-.09/min(P,Q)*.1,far));
   float a=streak(w,1.6,m.base.b*9.),big=fbm(vec3(w*.18,m.base.g*8.),4);s.alb*=(.86+.28*big)*(1.-.22*smoothstep(.5,.75,a));}
  s.rough=mix(.45,.85,far);s.spec=.04;
#ifdef ROUTE
 }else if(ty==24){ // 滑板手：近看用貼圖；畫素比貼圖格大時改用頂點平均色，貼圖色塊的接縫才不會閃
  vec4 t=texel(m,h.uv);uint c=h.sk-1u;vec4 v=unpackUnorm4x8(sv[c].c)*(1.-h.bc.x-h.bc.y)+unpackUnorm4x8(sv[c+1u].c)*h.bc.x+unpackUnorm4x8(sv[c+2u].c)*h.bc.y;float far=coarse?1.:smoothstep(m.base.r*1.2,m.base.r*3.6,fw);
  s.alb=mix(t.rgb,lin(v.rgb),far);s.rough=clamp(mix(t.a,v.a,far),.28,1.);s.spec=.035;
#endif
 }else if(ty==6){ // 貼圖
  vec4 t=texel(m,h.uv);s.alb*=t.rgb;s.emit=t.rgb*m.props.y;if(!coarse){float g=fbm(p*3.+5.,4);s.alb*=1.-.12*g;}s.spec=.03;
 }else if(ty==7){ // 窗玻璃（不透明）：uv 為 0..1；室內隱約、窗簾、反射。P 亂數、Q 窗簾機率、U 反射率
  float r=h3(ivec3(int(P*4096.),int(h.seed),7)),r2=h3(ivec3(int(P*4096.),int(h.seed),13));vec3 in_=vec3(.012,.014,.016)*(1.+2.5*r2);
  if(r<Q){float cu=.5+.5*sin(h.uv.x*(40.+30.*r2)+3.*noise(vec3(h.uv*5.,r)));float cover=r2<.4?step(h.uv.x,.35+.4*r2):r2<.7?1.:step(1.-h.uv.x,.5);in_=mix(in_,vec3(.30,.28,.25)*(.55+.35*cu)*(.6+.6*r2),cover*.75);}
  s.alb=in_*(.7+.6*noise(vec3(h.uv*3.,r*9.)));s.n=normalize(h.n+(vec3(noise(p*.7),noise(p*.7+9.),noise(p*.7+19.))-.5)*.03+(vec3(r,r2,fract(r*7.))-.5)*.02);s.rough=.03;s.spec=U>0.?U:.09;
 }else if(ty==8){ // 葉：uv.x 橫向(-1..1)、uv.y 0 葉基 1 葉尖。P 明暗變化、Q 透光、U 光澤粗糙度、W 枯黃比例
  uint hs=hash(h.seed*7919u+uint(h.m)*31u);vec3 c0=floor(h.o*vec3(23.,19.,29.));float r=h3(ivec3(c0)+ivec3(hs&255u)),r2=h3(ivec3(floor(h.o*7.)+vec3(5))+ivec3(hs&255u)),b=noise(p*1.7);
  s.alb*=1.+P*(r-.5)+P*.9*(b-.5);s.alb*=vec3(.88+.26*r2,1.,.74+.45*r);if(r2>1.-W)s.alb=mix(s.alb,vec3(.42,.27,.06)*(.6+.8*r),.85);
  float mid=1.-smoothstep(.02,.10,abs(h.uv.x));s.alb*=1.+.35*mid;s.alb*=.86+.20*smoothstep(0.,1.,abs(h.uv.x));s.trans=Q;s.tcol=vec3(1.15,1.25,.55);s.rough=U>0.?U:.42;s.spec=.045;
 }else if(ty==9){ // 樹皮：P 橫向環紋、Q 灰白斑
  vec3 q=h.o;float a=fbm(q*vec3(9.,3.,9.)+m.base.r*5.,4);if(!coarse){float r=fract(q.y*11.+2.2*fbm(q*vec3(3.,1.6,3.),3)),k=smoothstep(0.,.12,r)*smoothstep(1.,.86,r);float ck=fbm(q*vec3(24.,5.,24.),4);
   s.alb*=mix(1.,mix(.55,1.05,k),P)*(.30+1.2*a)*(.62+.75*ck);s.alb=mix(s.alb,vec3(.30,.30,.27)*(.6+.7*ck),Q*smoothstep(.52,.68,fbm(q*2.7+7.,4)));s.n=bump(bump(s.n,q*vec3(1.,.5,1.),26.,.6),q,70.,.35);}
  s.rough=.95;s.spec=.02;
 }else if(ty==10){ // 髮絲紋不鏽鋼：P 髒污、Q 刷紋方向(0 水平)、U 粗糙調變
  if(!coarse){vec2 q=w;float g=noise(vec3(q.x*mix(6.,900.,Q),q.y*mix(900.,6.,Q),3.)),st=streak(w,9.,3.),b=fbm(p*2.7,5);s.alb*=.90+.12*g;s.alb*=1.-P*(.45*smoothstep(.45,.75,st)+.40*b);s.rough=clamp(s.rough*(.75+.6*b)+.05*g,.05,1.);}
  s.spec=.5;
 }else if(ty==11){ // 烤漆／鑄鐵金屬：P 髒污、Q 鏽
  if(!coarse){float st=streak(w,17.,3.),b=fbm(p*3.3,4),f=noise(p*140.);s.alb*=1.+P*(.55*st+.7*b+.15*f-.75);float r=smoothstep(.60,.72,fbm(p*vec3(23.,11.,23.)+5.,4));s.alb=mix(s.alb,vec3(.17,.075,.03),r*Q);}
  s.spec=.03;
 }else if(ty==12){ // 月球
  {vec3 q=normalize(h.o);vec4 t=texel(m,vec2(atan(q.x,q.z)/(2.*pi)+.5,acos(clamp(q.y,-1.,1.))/pi));s.alb=t.rgb;}{float w=dot(s.n,SUN);vec3 a=s.alb*vec3(.95,.98,1.17)*exp(ctl[31].w*s.n.y);s.alb=a*ctl[31].x;s.emit=a*mix(ctl[31].y,ctl[31].z,smoothstep(-.35,.6,w))*vec3(1.02,.99,.97);}s.rough=.55;s.spec=.03;if(!coarse){s.n=bump(s.n,p,2.1,.05);s.n=bump(s.n,p,9.,.03);}
 }else if(ty==13){ // 柏油路：P 補丁
  if(!coarse){float big=fbm(vec3(p.xz*.35,1.),4),f=noise(p*150.),f2=noise(p*vec3(310.,1.,310.)),st=smoothstep(.74,.90,noise(vec3(p.xz*120.,5.))),fd=1./(1.+fw*160.);s.alb*=(.84+.30*big)*(1.+fd*(.22*f+.16*f2-.19));s.alb*=1.+.45*st*fd;
   float old=smoothstep(.60,.70,fbm(vec3(p.xz*.16,40.),3)),ck=abs(noise(vec3(p.xz*.55+1.3*noise(vec3(p.xz*1.9,7.)),20.))-.5);s.alb*=1.-.30*old*(1.-smoothstep(0.,.003+fw,ck))*min(1.,.004/(.004+fw));s.n=bump(s.n,p,85.,.4*fd);}
  s.rough=.9;s.spec=.03;
 }else if(ty==14){ // 土、腐葉
  if(!coarse){float b=fbm(p*2.3+3.,4),f=noise(p*95.),g=noise(p*33.);s.alb*=.45+.7*b+.3*(f-.5)+.25*(g-.5);s.n=bump(bump(s.n,p,24.,.8),p,95.,.6);}s.rough=.95;s.spec=.02;
 }else if(ty==15){ // 玻璃上的貼紙：不透明處的顏色
  if(U>1.5){vec4 t=texel(m,h.uv);s.alb=t.rgb;s.emit=vec3(0);}s.rough=.10;s.spec=.05;if(U>1.5&&m.props.y>0.){s.trans=m.props.y;s.rough=.5;}
 }else if(ty==16){ // 標線漆
  float wr=fbm(vec3(p.xz*4.,11.),5)+.12*noise(vec3(p.xz*150.,1.));s.alb=mix(vec3(.10),s.alb*(.8+.25*noise(p*30.)),smoothstep(P+.10,P-.06,wr));s.rough=.8;
 }else if(ty==17){ // 溝蓋：黑色鑄鐵，uv 為公制長度與 0..1 橫向；P 孔距
  float t=abs(fract(h.uv.x/P)-.5)*P,aa=fw*.7+.0003,sl=(1.-smoothstep(P*.27-aa,P*.27+aa,t))*smoothstep(.12-aa*4.,.12+aa*4.,min(h.uv.y,1.-h.uv.y))*min(1.,P*.5/aa);
  if(!coarse){float b=fbm(p*6.,4),f=noise(p*200.);s.alb*=.6+.6*b+.3*f;s.alb=mix(s.alb,vec3(.16,.14,.11),.35*smoothstep(.5,.7,b));}float gz=smoothstep(.55,.20,abs(dot(d,h.g)));s.alb=mix(s.alb,vec3(.115,.118,.12),.75*gz);s.alb*=1.-mix(.93,.35,gz)*sl;s.spec=.04*(1.-sl);
 }else if(ty==18){ // 導盲磚
  vec2 q=fract(h.uv*5.)-.5;float k=smoothstep(.36,.30,length(q));s.alb*=(.80+.25*k)*(.72+.5*fbm(p*4.,4));s.rough=.7;
 }else if(ty==19){ // 發光面（不受髒污影響）
  s.alb*=.6;
 }else if(ty==21){ // 霧面天窗：漫透光。P 透光比例
  s.trans=P;s.tcol=vec3(1);s.rough=.25;s.spec=.04;if(!coarse)s.alb*=.9+.2*fbm(vec3(p.xz*1.7,2.),4);
 }else if(ty==22){ // 玻璃上的遠景：依視線方位（116–146°）與仰角（6–24°）查圖，隨鏡頭移動有正確的無窮遠視差
  vec2 q=vec2((atan(d.x,-d.z)*57.29578-116.)/30.,(24.-asin(clamp(d.y,-1.,1.))*57.29578)/18.);s.emit=texel(m,q).rgb*m.props.y;s.alb=vec3(.02);s.rough=.05;s.spec=.02;
 }else if(ty==20){ // 遠景樓：柔和色差
  float b=fbm(vec3(w*.12,m.base.r*9.),4),st=streak(w,.9,m.base.g*7.);s.alb*=(.8+.4*b)*(1.-.25*P*smoothstep(.5,.75,st));s.spec=.02;
 }
 s.alb=clamp(s.alb,vec3(0),vec3(.93));return s;
}
