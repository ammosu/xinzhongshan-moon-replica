#pragma once
// 全程路線（走路版才加入）：地面鋪設與各路段。共用構件在 route_lib.hpp，南北段造型在 route_s.hpp、route_n.hpp
#include "route_lib.hpp"
#include "react.hpp"
#include "doll.hpp"
#include "fix2.hpp"
#include "route_s.hpp"
#include "gifts.hpp"
#include "route_n.hpp"
// 台階等處把底下的地形壓低，免得從踏面穿出
float underLift(float x,float z,float y){const float b=y;for(int i:liftsAt(z)){auto&l=lifts[i];if(x>l.a&&x<l.c&&z>l.b&&z<l.d){float h=l.at(x,z);if(!(l.soft&&h<b+.02f)&&inside(l.p,x,z))y=min(y,h-l.dip);}}return y;}
// 全程鋪面圖：讀 data/route_pave.txt，接在既有鋪面圖後面，回傳起點
u32 buildRoutePave(){
 struct Ar{int c;Poly p;float a,b,x,y;};vector<Ar> ar;vector<Poly> jo;{ifstream f("data/route_pave.txt");if(!f)throw runtime_error("缺 data/route_pave.txt");string l;while(getline(f,l)){if(l.empty()||l[0]=='#')continue;stringstream q(l);string k;q>>k;Ar A{0,{},1e9f,1e9f,-1e9f,-1e9f};float r=0;if(k=="area")q>>A.c>>r;P2 v;Poly p;while(q>>v[0]>>v[1])p.push_back(v);if(k=="joint"){jo.push_back(p);continue;}
   int n=p.size();for(int i=0;i<n;i++){P2 o=p[i],a=p[(i+n-1)%n],b=p[(i+1)%n];auto d=[&](P2 t){float L=hypotf(t[0]-o[0],t[1]-o[1]),s=min(r*2.f,L*.45f)/max(L,1e-5f);return P2{o[0]+(t[0]-o[0])*s,o[1]+(t[1]-o[1])*s};};if(r<.03f){A.p.push_back(o);continue;}P2 u=d(a),w=d(b);for(int k=0;k<=5;k++){float t=k/5.f;A.p.push_back({sq(1-t)*u[0]+2*t*(1-t)*o[0]+t*t*w[0],sq(1-t)*u[1]+2*t*(1-t)*o[1]+t*t*w[1]});}}
   {float S=0;const int k=A.p.size();for(int i=0;i<k;i++){P2 a=A.p[i],b=A.p[(i+1)%k];S+=a[0]*b[1]-b[0]*a[1];}const float sg=S>0?1.f:-1.f;Poly q=A.p;   // 每塊往外擴 2.5 公分：描點時相鄰色塊之間的細縫蓋掉，邊緣才不會鋸齒
    for(int i=0;i<k;i++){P2 a=A.p[(i+k-1)%k],o=A.p[i],b=A.p[(i+1)%k];auto nr=[&](P2 u,P2 v){float x=v[0]-u[0],y=v[1]-u[1],L=hypotf(x,y)+1e-6f;return P2{y/L*sg,-x/L*sg};};P2 n=nr(a,o),m=nr(o,b);float c=max(.35f,1+n[0]*m[0]+n[1]*m[1]);q[i]={o[0]+(n[0]+m[0])/c*.025f,o[1]+(n[1]+m[1])/c*.025f};}A.p=q;}
   for(auto&q:A.p){A.a=min(A.a,q[0]);A.b=min(A.b,q[1]);A.x=max(A.x,q[0]);A.y=max(A.y,q[1]);}ar.push_back(A);}}
 const float C=.05f,z0=-332;const int nx=760,nz=10960;u32 base=groundMap.size();groundMap.resize(base+4+nz+size_t(nx)*nz,0);u32*g=&groundMap[base];g[0]=nx;g[1]=nz;memcpy(&g[2],&z0,4);auto&P=routePath();vector<float> cx(nz);
 {vector<float> k;for(int z=-332;z<=216;z+=4){float s=0,w=0;for(auto&q:P){float d=(q[1]-z)/6,e=expf(-d*d)+1e-7f/(1+d*d);s+=q[0]*e;w+=e;}k.push_back(s/w);}for(int j=0;j<nz;j++){float t=clamp(j*C/4,0.f,k.size()-1.001f);int i=t;cx[j]=ler(k[i],k[i+1],t-i);g[4+j]=u32(int(floorf(cx[j]/C))-nx/2);}}
 struct Sg{P2 a,b;};vector<Sg> sg;for(auto&p:jo)for(size_t i=1;i<p.size();i++)sg.push_back({p[i-1],p[i]});if(sg.size()>65000)throw runtime_error("切縫太多");
 {vector<jthread> t;const int T=10;for(int th=0;th<T;th++)t.emplace_back([&,th]{for(int j=th;j<nz;j+=T){float z=z0+(j+.5f)*C;int ox=int(g[4+j]);float X0=ox*C;vector<const Ar*> R;for(auto&A:ar)if(z>A.b-.25f&&z<A.y+.25f)R.push_back(&A);vector<int> S;for(size_t i=0;i<sg.size();i++)if(z>min(sg[i].a[1],sg[i].b[1])-.1f&&z<max(sg[i].a[1],sg[i].b[1])+.1f)S.push_back(i);if(R.empty()&&S.empty()){for(int i=0;i<nx;i++)g[4+nz+size_t(j)*nx+i]=1023;continue;}
   auto own=[&](float x,float z){int k=0;for(auto*A:R)if(x>A->a&&x<A->x&&z>A->b&&z<A->y&&inside(A->p,x,z))k=A->c;return k;};
   for(int i=0;i<nx;i++){float x=X0+(i+.5f)*C,d=.2f,e=.1f;int me=own(x,z),ot=me,ji=0;for(auto*A:R)if(x>A->a-.2f&&x<A->x+.2f){auto&p=A->p;for(size_t a=0,b=p.size()-1;a<p.size();b=a++){float D=segD(x,z,p[a],p[b]);if(D>=d)continue;float dx=p[b][0]-p[a][0],dz=p[b][1]-p[a][1],u=sat(((x-p[a][0])*dx+(z-p[a][1])*dz)/(dx*dx+dz*dz+1e-9f)),fx=p[a][0]+dx*u,fz=p[a][1]+dz*u,L=max(1e-6f,hypotf(dx,dz));int o1=own(fx-dz/L*.012f,fz+dx/L*.012f),o2=own(fx+dz/L*.012f,fz-dx/L*.012f);if(o1==o2||(o1!=me&&o2!=me))continue;d=D;ot=o1==me?o2:o1;}}
    for(int k:S){float D=segD(x,z,sg[k].a,sg[k].b);if(D<e){e=D;ji=k+1;}}int lo=min(me,ot),hi=max(me,ot);float s=me==lo?d:-d;g[4+nz+size_t(j)*nx+i]=u32(sat(s/.4f+.5f)*1023+.5f)|u32(lo)<<10|u32(hi)<<13|u32(ji)<<16;}}});}
 for(auto&s:sg)for(float v:{s.a[0],s.a[1],s.b[0],s.b[1]}){u32 u;memcpy(&u,&v,4);groundMap.push_back(u);}return base;}
function<void()>& lateGround(){static function<void()> f;return f;}
// 主要地面：0.5 公尺一格，台階與平台邊緣的格子細分到 4 公分，地面才不會蓋住第一階
void groundMesh(float x0,float x1,float z0,float z1,float c,M m,const function<float(float,float)>&f){auto up=[](float x,float z){for(int i:liftsAt(z)){auto&l=lifts[i];if(x>l.a&&x<l.c&&z>l.b&&z<l.d&&inside(l.p,x,z))return true;}for(auto&k:sinks)if(x>k.a&&x<k.c&&z>k.b&&z<k.d&&inside(k.p,x,z))return true;return false;};int nx=roundf((x1-x0)/c),nz=roundf((z1-z0)/c);vector<float> H((nx+1)*(nz+1));for(int j=0;j<=nz;j++)for(int i=0;i<=nx;i++)H[j*(nx+1)+i]=f(x0+i*c,z0+j*c);
 auto Vx=[&](float x,float z,float y,float e){return Vertex{{x,y,z},x,norm({f(x-e,z)-f(x+e,z),2*e,f(x,z-e)-f(x,z+e)}),z};};
 for(int j=0;j<nz;j++)for(int i=0;i<nx;i++){float X=x0+i*c,Z=z0+j*c;bool nr=false;for(int k=0;k<2&&!nr;k++)for(int q:liftsAt(Z+k*c)){auto&l=lifts[q];if(X+c>l.a&&X<l.c&&Z+c>l.b&&Z<l.d){nr=true;break;}}if(!nr)for(auto&k:sinks)if(X+c>k.a&&X<k.c&&Z+c>k.b&&Z<k.d){nr=true;break;}
  if(nr){int a=0;for(int u=0;u<=5;u++)for(int v=0;v<=5;v++)a+=up(X+u*c/5,Z+v*c/5);if(a==36)continue;nr=a>0;}   // 整格都在台階底下：不用畫
  if(!nr){int k=j*(nx+1)+i;quad(Vx(X,Z,H[k],.25f),Vx(X,Z+c,H[k+nx+1],.25f),Vx(X+c,Z+c,H[k+nx+2],.25f),Vx(X+c,Z,H[k+1],.25f),m);continue;}
  const int S=12;const float d=c/S;float h[S+1][S+1];bool w[S+1][S+1];for(int v=0;v<=S;v++)for(int u=0;u<=S;u++){h[v][u]=f(X+u*d,Z+v*d);w[v][u]=up(X+u*d,Z+v*d);}
  V n=Vx(X,Z,0,.5f).n;(void)n;for(int v=0;v<S;v++)for(int u=0;u<S;u++){if(w[v][u]&&w[v+1][u]&&w[v][u+1]&&w[v+1][u+1])continue;auto P=[&](int u,int v){float y=h[v][u],px=X+u*d,pz=Z+v*d;if(w[v][u])for(int a=-1;a<2;a++)for(int b=-1;b<2;b++){int q=v+a,r=u+b;if(q>=0&&r>=0&&q<=S&&r<=S&&!w[q][r]){y=h[q][r];float lo=0,hi=1;for(int t=0;t<5;t++){float m=(lo+hi)*.5f;(up(X+(u+b*m)*d,Z+(v+a*m)*d)?lo:hi)=m;}lo=max(0.f,lo-.2f);px+=b*lo*d;pz+=a*lo*d;a=b=2;}}return Vertex{{px,y,pz},px,Y,pz};};   // 跨界的頂點貼到邊線內側一公分，邊緣才不會成鋸齒
  quad(P(u,v),P(u,v+1),P(u+1,v+1),P(u+1,v),m);}}}
void routeGround(M pave,M road,M asp,const function<float(float,float)>&rw,const function<float(float,float)>&re){
 static function<float(float,float)> RW,RE;RW=rw;RE=re;
 // 接縫處沿用既有場景那一側的高度（街道與鋪面各自的函式），5 公尺內過渡到實測地形
 auto fs=[](float x,float z){float a=x<roadL(ZS)?RW(max(x,-23.f),ZS):x>roadR(ZS)?RE(min(x,30.f),ZS):gy0(x,ZS);return underLift(x,z,ler(a,gS(x,z),smooth(ZS,ZS+5,z)));};
 auto fn=[](float x,float z){float a=x<roadL(ZN)?RW(max(x,-23.f),ZN):gy0(min(x,roadR(ZN)),ZN);return underLift(x,z,ler(a,gN(x,z,.6f),smooth(ZN,ZN-5,z)));};
 routeStairsS();routeStairsN();
 const u32 pb=buildRoutePave();M mid(0x9a9a98,.62f,0,0,0,22,float(pb&65535),float(pb>>16),0,0);paveM()=mid;
 auto c=[](float v){return [v](float){return v;};};
 (void)pave;(void)road;lateGround()=[=]{groundMesh(-34,52,ZS,216,.5f,mid,fs);groundMesh(-74,30,-332,ZN,.5f,mid,fn);};   // 等花台都登記完再鋪
 sheet(ZS,216,40,3,asp,fs,c(-160),c(-34));sheet(ZS,216,40,3,asp,fs,c(52),c(160));sheet(-332,ZN,60,3,asp,fn,c(-190),c(-74));sheet(-332,ZN,60,3,asp,fn,c(30),c(160));
 auto ne=[](float x,float z){return rgN()(x,z);};sheet(ZN,-41.6f,26,40,asp,ne,[](float z){return roadR(z)+.05f;},c(160));   // 出口東側到街道
 sheet(216,330,8,12,asp,[](float x,float){return gS(x,215.9f);},c(-160),c(160));sheet(-470,-332,8,12,asp,[](float x,float){return rgN()(x,-331.9f);},c(-190),c(160));
}
// 最外圈遠景：沿路線外 90–190 公尺繞一圈樓房剪影，擋住街道盡頭的地平線
void skylineR(){Seed sd(9100);const vector<P2> L={{150,120},{168,205},{160,262},{90,292},{0,300},{-90,284},{-150,236},{-138,170},{-120,110}},N={{128,-110},{112,-180},{104,-250},{118,-330},{96,-398},{20,-432},{-70,-440},{-150,-420},{-186,-340},{-172,-268},{-150,-190},{-136,-120}};const int cs[]={0xa9a294,0x9b8b78,0xb7b1a4,0x8f8a80,0xa3a8aa,0x9c8478,0xc2bcae};
 auto blk=[&](V a,V b,float H,float D,int col){V r=norm(b-a),n=cross(r,Y);float L=len(b-a);World l(F{a,r,Y,n});M w=mt(col,.85f,20,.4f),d=mt(mul(col,.5f),.4f,20),g=mt(0x55646e,.25f,7,.3f,.1f,.1f,0);(void)d;bounds({0,-12,-D},{L,H,0},w);int nf=H/3.3f,nb=max(2,int(L/3.6f));for(int f=0;f<nf;f++)for(int i=0;i<nb;i++){if(rnd()<.10f)continue;float x=(i+.5f)*L/nb,y=.9f+f*3.3f;bounds({x-1.0f,y,0},{x+1.0f,y+1.5f,.04f},g);}for(int f=1;f<nf;f+=1)bounds({0,f*3.3f-.25f,0},{L,f*3.3f-.05f,.12f},mt(mul(col,.8f),.8f,20));bounds({L*.3f,H,-D*.7f},{L*.55f,H+3,-D*.3f},w);};
 for(auto*P:{&L,&N}){float base=P==&L?2.f:-5.f;for(size_t i=0;i+1<P->size();i++){V a{(*P)[i][0],base,(*P)[i][1]},b{(*P)[i+1][0],base,(*P)[i+1][1]},c{P==&L?10.f:-25.f,0,P==&L?170.f:-250.f};float len_=len(b-a);V t=norm(b-a);for(float s=0;s<len_;){float W=rnd(15,27);V p=a+t*s,q=a+t*min(len_,s+W);V in=norm(V{c.x-p.x,0,c.z-p.z});V off=in*rnd(-6,6);p=p+off;q=q+off;if(dot(cross(norm(q-p),Y),in)<0)swap(p,q);blk(p,q,rnd()<.25f?rnd(34,52):rnd(14,32),14,cs[rng()%7]);s+=W+rnd(0,2.5f);}}}}
void route(){routeSouth();routeNorth();lateGround()();dressBeds();skylineR();for(auto&i:insts)for(int c=0;c<4;c++)if(i.part==K_->sc4[c]){i.part=scooterPart(c);break;}}
