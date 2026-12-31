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
const vec4 RC[4]=vec4[](vec4(.312,.320,.332,0),vec4(.226,.231,.242,1),vec4(.180,.186,.197,2),vec4(.405,.42,.445,0));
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
#ifdef ROUTE
// 模型貼圖（type 25）：邊長 2 的次方的方圖，各級 mip 首尾相接；rgb 為 sRGB、最高位元組是凹凸高度
vec4 mipL(uint o,int n,int l,vec2 uv){
 for(int k=0;k<l;k++){o+=uint(n*n);n>>=1;}vec2 p=uv*float(n)-.5;ivec2 i=ivec2(floor(p));vec2 f=p-vec2(i);
 #define TM(a,b) unpackUnorm4x8(texels[o+uint(clamp(i.x+a,0,n-1)+clamp(i.y+b,0,n-1)*n)]).zyxw
 vec4 c=mix(mix(TM(0,0),TM(1,0),f.x),mix(TM(0,1),TM(1,1),f.x),f.y);return vec4(lin(c.rgb),c.a);}
vec4 mipT(Material m,vec2 uv,float lod){uint o=uint(m.uv.x)+uint(m.uv.y)*65536u;int n=int(m.uv.z),L=int(m.uv.w)-1;lod=clamp(lod,0.,float(L));int a=int(lod);vec4 A=mipL(o,n,a,uv);float f=lod-float(a);return f<.02||a>=L?A:mix(A,mipL(o,n,a+1,uv),f);}
vec3 vpos(uint i){i*=3u;return vec3(vp[i],vp[i+1u],vp[i+2u]);}
#endif
#ifdef ROUTE
// 走路版的石粒：二維、每顆有自己的顏色（白、灰、藍黑、米黃）與圓鼓面，縫裡是灰褐水泥；平均明度已除成 1（out/scratch 的模擬值）
vec3 pebble(vec2 xz,int st,float s,float fw,vec3 tx,vec3 tz,inout vec3 n,out float gl){
 gl=0.;float det=1.-smoothstep(.75,2.3,fw*s),n2=noise(vec3(xz*s*.13,float(st)*7.+1.))-.5,n3=noise(vec3(xz*s*.034,9.))-.5,cl=.62*n2+.40*n3;vec3 far=vec3(1.+(st==0?.53:.45)*cl);if(det<=0.)return far;
 vec2 q=xz*s;q+=(vec2(noise(vec3(q*.7,1.)),noise(vec3(q*.7,5.)))-.5)*.5;ivec2 ip=ivec2(floor(q));float d1=9.,d2=9.;uint id=0u;vec2 e1=vec2(0);
 for(int x=-1;x<=1;x++)for(int y=-1;y<=1;y++){ivec2 c=ip+ivec2(x,y);uint h=hi3(ivec3(c,st+40));vec2 e=vec2(c)+.5+.92*(vec2(h&1023u,(h>>10)&1023u)/1023.-.5)-q;float d=dot(e,e);if(d<d1){d2=d1;d1=d;id=h;e1=e;}else if(d<d2)d2=d;}
 d1=sqrt(d1);d2=sqrt(d2);uint g=hash(id^0x5bd1e995u);float r=float(g&65535u)/65535.,z=float(g>>16)/65535.,aa=clamp(fw*s*.7,.05,.5),rad=mix(.42,.70,z),k=smoothstep(.03,.12+aa,d2-d1)*smoothstep(rad+aa,rad-aa,d1);
 vec3 lt=vec3(1.,.985,.945)*(1.95+.55*z),gr=vec3(.97,1.,1.04)*(.66+.36*z),dk=vec3(.92,1.,1.10)*(.36+.26*z)*(st==2?1.35:1.),tn=vec3(1.10,.98,.84)*(.86+.3*z);
 float a=clamp((st==0?.33:st==1?.16:.12)+(st==0?.55:.38)*cl,.02,.9),b=a+(st==0?.31:st==1?.38:.40);vec3 c=r<a?lt:r<b?gr:r<b+(st==0?.29:st==1?.36:.44)?dk:tn;
 float f=min(1.,d1/rad);c*=1.-.30*f*f;gl=k*det*(r<a?1.:.6);n=normalize(n-(tx*e1.x+tz*e1.y)*(.42*k*f*det));
 c=mix(vec3(1.04,.98,.90)*(st==0?.46:st==1?.50:.56),c,k)/(st==0?.841:st==1?.719:.730);return mix(far,c*vec3(.955,1.,1.07),det);}
#endif
Surf surf(Hit h,vec3 d,float path,bool coarse){
 Material m=mat[h.m];Surf s;s.alb=lin(m.base.rgb);s.rough=m.base.w;s.metal=m.props.x;s.spec=.04;s.trans=0.;s.n=h.n;s.tcol=vec3(1);s.emit=s.alb*m.props.y;
 int ty=int(m.props.w+.5);vec3 p=h.p;float fw=path/pc.eye.w;vec2 w=abs(h.g.y)>.7?p.xz:vec2(abs(h.g.x)>abs(h.g.z)?p.z:p.x,p.y);
 float P=m.uv.x,Q=m.uv.y,U=m.uv.z,W=m.uv.w;
 if(ty==1){ // 鋪面
  ivec2 cl;vec3 g=groundAt(p.xz,cl);float aa=max(.0012,fw*.5);float k=cl.x==cl.y?0.:1.-smoothstep(-aa,aa,g.x+.0014*(noise(p*90.)-.5));int c0=k<h3(ivec3(floor(p*4096.)))?cl.x:cl.y;
  vec4 A=ctl[24+cl.x],B=ctl[24+cl.y];float gl;vec4 M0=c0==cl.x?A:B;vec3 c=mix(A.rgb*ptint(cl.x,p.z),B.rgb*ptint(cl.y,p.z),k)
#ifdef ROUTE
   *(int(M0.w+.5)<=2&&(int(M0.w+.5)!=0||p.z>-33.)?(coarse?(gl=0.,vec3(1)):pebble(w,int(M0.w+.5),190.,fw,abs(h.g.y)>.7?vec3(1,0,0):abs(h.g.x)>abs(h.g.z)?vec3(0,0,1):vec3(1,0,0),abs(h.g.y)>.7?vec3(0,0,1):vec3(0,1,0),s.n,gl)):aggregate(p,int(M0.w+.5),fw,coarse,s.n,gl));
#else
   *aggregate(p,int(M0.w+.5),fw,coarse,s.n,gl);
#endif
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
  ivec2 cl;vec3 g=routeAt(uint(P)+uint(Q)*65536u,p.xz,cl);float aa=max(.0012,fw*.5),k=cl.x==cl.y?0.:1.-smoothstep(-aa,aa,g.x+.0014*(noise(p*90.)-.5)),gl;vec4 A=RC[cl.x&3],B=RC[cl.y&3];int c0=k<h3(ivec3(floor(p*4096.)))?0:1;int st_=int((c0==0?A:B).w+.5);vec3 c=mix(A.rgb,B.rgb,k);
  if(!coarse){
   c*=pebble(w,st_,190.,fw,abs(h.g.y)>.7?vec3(1,0,0):abs(h.g.x)>abs(h.g.z)?vec3(0,0,1):vec3(1,0,0),abs(h.g.y)>.7?vec3(0,0,1):vec3(0,1,0),s.n,gl);
   float big=fbm(vec3(p.xz*.55,3.),4),md=fbm(vec3(p.xz*2.9,9.),4),fine=noise(vec3(p.xz*31.,2.));c*=.84+.22*big+.12*md;c*=1.+.05*(fine-.5);c*=mix(vec3(1),vec3(.80,.785,.76),smoothstep(.56,.76,fbm(vec3(p.xz*1.05,31.),5)));
   // 舊補丁：零星的長方塊，磨得較淺、邊緣一圈髒
   {vec2 o=floor(p.xz/5.5);float r=h3(ivec3(o,51));if(r<.26){float t=h3(ivec3(o,52))*3.14;vec2 z=(vec2(h3(ivec3(o,53)),h3(ivec3(o,54)))*.5+.25)*5.5,q=p.xz-o*5.5-z;q=vec2(q.x*cos(t)+q.y*sin(t),q.y*cos(t)-q.x*sin(t));vec2 hs=vec2(.30+.5*h3(ivec3(o,55)),.16+.22*h3(ivec3(o,56))),e=abs(q)-hs;float d=max(e.x,e.y)+.02*(noise(vec3(p.xz*14.,7.))-.5);c=mix(c,mix(c,vec3(lum(c))*vec3(1.10,1.09,1.06),.55)*(r<.13?1.13:.90),smoothstep(.008,-.008,d));c*=1.-.28*(1.-smoothstep(.004,.012+aa,abs(d)));}}
   // 踩扁的口香糖與小油漬
   {vec2 o=floor(p.xz/.62);float r=h3(ivec3(o,61));if(r<.30){vec2 z=(vec2(h3(ivec3(o,62)),h3(ivec3(o,63)))*.8+.1)*.62;float R=.007+.013*r/.30,d=length(p.xz-o*.62-z)+.004*(noise(vec3(p.xz*110.,3.))-.5);c=mix(c,vec3(.10,.10,.098),.62*smoothstep(R+aa,R-aa,d));}}
   // 接縫：1 公分上下的灰褐填縫，邊緣崩角、旁邊一圈積髒，局部鏽褐
   float wd=.0056+.0026*noise(vec3(p.xz*9.,1.))+.0030*(noise(vec3(p.xz*75.,4.))-.5),ln=1.-smoothstep(wd-aa*.7,wd+aa*.9,g.y);c*=1.-(.10+.22*smoothstep(.45,.8,noise(vec3(p.xz*3.1,13.))))*exp(-g.y*38.);
   c=mix(c,mix(vec3(.042,.039,.037),vec3(.135,.092,.066),smoothstep(.50,.76,noise(vec3(p.xz*1.7,17.))))*(.7+.6*fine),ln*min(1.,wd/aa*1.3)*.90);
   if(cl.x!=cl.y){float w2=.0030+.0016*(noise(vec3(p.xz*60.,8.))-.5),bl=1.-smoothstep(w2,w2+aa*1.5,abs(g.x));c=mix(c,vec3(.060,.052,.046)*(.7+.6*fine),bl*min(1.,.0045/aa)*.66*smoothstep(.012,.045,g.y));}
  }else{gl=0.;c*=.97;}
  s.alb=c;s.rough=.62-.14*gl;s.spec=.03+.02*gl;
#endif
 }else if(ty==2){ // 洗石子牆：P 石粒反差倍率、Q 水痕強度、U 污漬、W 暖色偏移
  #ifdef ROUTE
  float gl=0.;vec3 c=s.alb,an=abs(h.g);if(!coarse){bool ax=an.x>an.z;vec3 pb=pebble(w,W<0.?2:P>.9?0:1,W<0.?185.:205.,fw,an.y>.7?vec3(1,0,0):ax?vec3(0,0,1):vec3(1,0,0),an.y>.7?vec3(0,0,1):vec3(0,1,0),s.n,gl);c*=max(vec3(.08),1.+(pb-1.)*min(1.,P));}W=abs(W);
#else
  float gl;vec3 c=s.alb*max(vec3(.08),1.+(aggregate(p,W<0.?1:3,fw,coarse,s.n,gl)-1.)*P);W=abs(W);
#endif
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
 }else if(ty==25){ // 模型：base.r 每格公尺、base.g 凹凸高度（公尺）、base.b 反射率、props.x 金屬（沿用）
  float mp=m.base.r,lod=log2(max(1.,fw/(mp*max(.25,abs(dot(d,h.g))))))+(coarse?2.:0.);vec4 t=mipT(m,h.uv,lod);s.alb=t.rgb;s.spec=m.base.b;s.emit=vec3(0);
  if(!coarse&&m.base.g>0.){Attr a=at[h.ti];vec3 q0=h.W*vpos(h.ti*3u),e1=h.W*vpos(h.ti*3u+1u)-q0,e2=h.W*vpos(h.ti*3u+2u)-q0;vec2 u1=vec2(a.uv[2]-a.uv[0],a.uv[3]-a.uv[1]),u2=vec2(a.uv[4]-a.uv[0],a.uv[5]-a.uv[1]);float D=u1.x*u2.y-u2.x*u1.y;
   if(abs(D)>1e-12){vec3 Pu=(e1*u2.y-e2*u1.y)/D,Pv=(e2*u1.x-e1*u2.x)/D;float e=exp2(floor(lod))/m.uv.z;float hu=(mipT(m,h.uv+vec2(e,0),lod).a-mipT(m,h.uv-vec2(e,0),lod).a)/(2.*e),hv=(mipT(m,h.uv+vec2(0,e),lod).a-mipT(m,h.uv-vec2(0,e),lod).a)/(2.*e);vec3 n=s.n;float dt=dot(n,cross(Pu,Pv));if(abs(dt)>1e-9){vec3 g=(hu*cross(Pv,n)+hv*cross(n,Pu))/dt*m.base.g;float L=length(g);if(L>1.2)g*=1.2/L;s.n=normalize(n-g);if(dot(s.n,h.g)<.05)s.n=normalize(s.n+h.g*(.06-dot(s.n,h.g)));}}}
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
#ifdef ROUTE
  // 近看：直向龜裂的板塊、橫向短裂、乳白與灰的剝落斑（b_0318、b_0325 的樹幹）
  // U>.5：緬梔這類光滑樹皮，只有淡環紋、皮孔與地衣斑
  if(U>.5){vec3 q=h.o;float a=fbm(q*vec3(7.,3.,7.)+m.base.r*5.,3);s.alb*=.62+.80*a;if(!coarse){float dt=1./(1.+fw*90.),r=abs(fract(q.y*13.+1.3*noise(q*vec3(7.,3.,7.)))-.5),li=smoothstep(.54,.66,fbm(q*9.+4.,3)),sp=smoothstep(.62,.74,noise(q*vec3(95.,150.,95.)));
    s.alb*=mix(1.,mix(.70,1.04,smoothstep(.0,.16,r)),P*dt);s.alb=mix(s.alb,vec3(.50,.50,.43)*(.75+.4*a),Q*li);s.alb*=1.-.28*sp*dt;s.n=bump(s.n,q,60.,.35*dt);}}
  else{vec3 q=h.o;float a=fbm(q*vec3(9.,3.,9.)+m.base.r*5.,3);if(!coarse){float dt=1./(1.+fw*90.),wy=1.7*noise(q*vec3(4.,2.,4.)+3.);vec3 u=q*vec3(25.,6.5,25.)+vec3(wy,wy*.4,-wy);
   vec4 st=stones(u*vec3(1.,.72,1.)+.9*vec3(noise(u*1.7),noise(u*1.3+5.),noise(u*1.9+9.)),.98);float c1=smoothstep(.01,.20,st.x+.16*(noise(u*vec3(4.1,1.6,4.1))-.5)),c2=.35+.65*smoothstep(.30,.62,noise(u*vec3(2.6,1.1,2.6)+9.)),c3=smoothstep(0.,.045,abs(noise(vec3(q.x*8.,q.y*21.+wy*2.,q.z*8.)+17.)-.5)),pl=smoothstep(.49,.63,fbm(q*vec3(6.5,3.,6.5)+m.base.g*9.,4)+.10*(noise(u*3.)-.5));
   c1=mix(.80,c1,dt);c2=mix(.80,c2,dt);a*=.72+.56*st.y;s.alb*=(.36+1.15*a)*mix(.26,1.16,c1)*mix(.62,1.08,c2)*mix(1.,mix(.55,1.03,c3),min(1.,P*1.3));
   s.alb=mix(s.alb,vec3(.44,.395,.325)*(.7+.6*a)*mix(.35,1.,c1)*mix(.7,1.,c2),min(.85,Q*1.9)*pl);s.n=bump(bump(s.n,q*vec3(1.,.28,1.),25.,.85*dt),q,95.,.35*dt);}}
#else
  vec3 q=h.o;float a=fbm(q*vec3(9.,3.,9.)+m.base.r*5.,4);if(!coarse){float r=fract(q.y*11.+2.2*fbm(q*vec3(3.,1.6,3.),3)),k=smoothstep(0.,.12,r)*smoothstep(1.,.86,r);float ck=fbm(q*vec3(24.,5.,24.),4);
   s.alb*=mix(1.,mix(.55,1.05,k),P)*(.30+1.2*a)*(.62+.75*ck);s.alb=mix(s.alb,vec3(.30,.30,.27)*(.6+.7*ck),Q*smoothstep(.52,.68,fbm(q*2.7+7.,4)));s.n=bump(bump(s.n,q*vec3(1.,.5,1.),26.,.6),q,70.,.35);}
#endif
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
#ifdef ROUTE
  if(!coarse){float gl,big=fbm(vec3(p.xz*.35,1.),4);s.alb*=(.84+.30*big)*mix(vec3(1),pebble(p.xz,1,165.,fw,vec3(1,0,0),vec3(0,0,1),s.n,gl),.46)*mix(vec3(1),vec3(1.05,.99,.965),smoothstep(.40,.66,fbm(vec3(p.xz*.55,61.),4)));
   {vec2 o=floor(p.xz/7.);float r=h3(ivec3(o,71));if(r<.34){float t=h3(ivec3(o,72))<.5?.12:1.69;vec2 z=(vec2(h3(ivec3(o,73)),h3(ivec3(o,74)))*.4+.3)*7.,q=p.xz-o*7.-z;q=vec2(q.x*cos(t)+q.y*sin(t),q.y*cos(t)-q.x*sin(t));vec2 e=abs(q)-vec2(.7+1.2*h3(ivec3(o,75)),.26+.30*h3(ivec3(o,76)));float d=max(e.x,e.y)+.02*(noise(vec3(p.xz*9.,7.))-.5);s.alb*=mix(1.,r<.2?.80:1.13,smoothstep(.01+fw,-.01-fw,d))*(1.-.42*(1.-smoothstep(.006,.016+fw,abs(d))));}}   // 挖過管線的補丁與焦油邊
   float old=smoothstep(.54,.66,fbm(vec3(p.xz*.16,40.),3)),ck=abs(noise(vec3(p.xz*.55+1.3*noise(vec3(p.xz*1.9,7.)),20.))-.5);s.alb*=1.-.42*old*(1.-smoothstep(0.,.003+fw,ck))*min(1.,.004/(.004+fw));}
#else
  if(!coarse){float big=fbm(vec3(p.xz*.35,1.),4),f=noise(p*150.),f2=noise(p*vec3(310.,1.,310.)),st=smoothstep(.74,.90,noise(vec3(p.xz*120.,5.))),fd=1./(1.+fw*160.);s.alb*=(.84+.30*big)*(1.+fd*(.22*f+.16*f2-.19));s.alb*=1.+.45*st*fd;
   float old=smoothstep(.60,.70,fbm(vec3(p.xz*.16,40.),3)),ck=abs(noise(vec3(p.xz*.55+1.3*noise(vec3(p.xz*1.9,7.)),20.))-.5);s.alb*=1.-.30*old*(1.-smoothstep(0.,.003+fw,ck))*min(1.,.004/(.004+fw));s.n=bump(s.n,p,85.,.4*fd);}
#endif
  s.rough=.9;s.spec=.03;
 }else if(ty==14){ // 土、腐葉
#ifdef ROUTE
  if(P>.5){float b=fbm(vec3(p.xz*.85,3.),4),g=noise(vec3(p.xz*5.,7.)),so=smoothstep(.58,.70,fbm(vec3(p.xz*.8,27.),4)+.10*(g-.5));vec3 c=mix(mix(vec3(.150,.190,.066),vec3(.265,.240,.128),smoothstep(.42,.70,b+.22*(g-.5))),vec3(.150,.120,.088),so*.8);if(!coarse){float f=noise(vec3(p.xz*vec2(210.,95.),1.)),k=noise(vec3(p.xz*vec2(80.,230.),4.));c*=.42+.72*f+.44*k;s.n=bump(s.n,p,110.,.6);}s.alb=c;}else   // 剪短的草皮：黃綠斑駁、露土
#endif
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
