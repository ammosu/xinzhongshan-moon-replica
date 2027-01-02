#pragma once
// 走路用格網（5 公分一格）：地面高度用影片版同一條曲面，障礙由場景三角形求出，再套手訂可走範圍
struct Walkable{
 static constexpr float C=.05f,X0=-64,Z0=-326,X1=44,Z1=212;int nx=int((X1-X0)/C),nz=int((Z1-Z0)/C);vector<unsigned char> block,T,TD,lawn;vector<float> H;   // H：每格地面高度，載入時算一次
 // 可走範圍：影片走過的路線向兩側擴到有把握的地方；牆、欄杆、花台由幾何自己擋
 Poly area{{-2.35f,6.5f},{-2.3f,12.6f},{.9f,13.4f},{3.2f,14.2f},{4.6f,20.f},{5.0f,23.5f},{7.2f,23.5f},{6.9f,14.f},{6.3f,8.2f},{5.6f,6.5f},{5.6f,-5.6f},{3.7f,-7.0f},{2.75f,-9.2f},{2.35f,-10.8f},{2.05f,-12.8f},{2.35f,-14.4f},{4.0f,-15.6f},{6.4f,-15.2f},{7.6f,-16.2f},{6.6f,-18.6f},{4.4f,-18.5f},{1.8f,-17.1f},{1.1f,-16.75f},{-.7f,-16.9f},{-3.2f,-18.1f},{-5.6f,-19.9f},{-6.6f,-21.2f},{-6.9f,-23.4f},{-6.2f,-27},{-5.4f,-31},{-5.0f,-35},{-4,-44.8f},{-2.0f,-45.2f},{-1.6f,-41.6f},{3.0f,-41.8f},{5.0f,-42.4f},{4.35f,-44.6f},{3.4f,-48},{1.8f,-53.4f},{-6,-53.4f},{-8.2f,-54.0f},{-10.6f,-54.0f},{-10.9f,-46},{-10.75f,-38},{-10.25f,-32},{-9.95f,-29},{-10.4f,-26},{-11.0f,-22.9f},{-11.6f,-20.6f},{-11.3f,-15.5f},{-10.4f,-11.9f},{-6.2f,-11.6f},{-4.5f,-10.95f},{-3.5f,-9.5f},{-2.75f,-7.4f},{-2.42f,-4.4f},{-2.42f,-3.3f},{-2.8f,-2.5f},{-3.8f,-2.15f},{-4.35f,-1.6f},{-4.3f,-.4f},{-4.15f,1.0f},{-3.7f,1.8f},{-2.9f,3.0f},{-2.1f,4.5f}};
 int at(float x,float z)const{int i=int((x-X0)/C),j=int((z-Z0)/C);return x<X0||z<Z0||i>=nx||j>=nz?-1:j*nx+i;}
 float g(float x,float z)const{float u=clamp((x-X0)/C-.5f,0.f,nx-1.01f),v=clamp((z-Z0)/C-.5f,0.f,nz-1.01f);int i=u,j=v;u-=i;v-=j;const float*p=&H[size_t(j)*nx+i];return ler(ler(p[0],p[1],u),ler(p[nx],p[nx+1],u),v);}
 // 滑板用：T＝障礙頂離地高（公分，255＝高牆）、TD＝T 往外擴 10 公分；block 位元 8＝花台土面
 vector<int> lHead;struct LS{int next,line,i;float y;};vector<LS> lSmp;
 void build(){T.assign(size_t(nx)*nz,0);lHead.assign(size_t(nx)*nz,-1);grindSamples();block.assign(nx*nz,0);lawn.assign(size_t(nx)*nz,0);H.resize(size_t(nx)*nz);gy(0,100);gy(0,-100);gy(0,0);{vector<jthread> t;for(int k=0;k<8;k++)t.emplace_back([&,k]{for(int j=k;j<nz;j+=8)for(int i=0;i<nx;i++)H[size_t(j)*nx+i]=gy(X0+(i+.5f)*C,Z0+(j+.5f)*C);});}auto one=[&](const V*p){
   float x0=min({p[0].x,p[1].x,p[2].x}),x1=max({p[0].x,p[1].x,p[2].x}),z0=min({p[0].z,p[1].z,p[2].z}),z1=max({p[0].z,p[1].z,p[2].z}),y1=max({p[0].y,p[1].y,p[2].y}),y0=min({p[0].y,p[1].y,p[2].y});if(x1<X0||x0>X1||z1<Z0||z0>Z1)return;{float gm=g((x0+x1)*.5f,(z0+z1)*.5f);if(x1-x0<3&&z1-z0<3&&(y1<gm-1.5f||y0>gm+3))return;}
   float e=max({len(p[1]-p[0]),len(p[2]-p[0]),len(p[2]-p[1])});int s=clamp(int(e/(C*.7f))+1,1,900);
   for(int a=0;a<=s;a++)for(int b=0;b<=s-a;b++){V q=p[0]+(p[1]-p[0])*(a/float(s))+(p[2]-p[0])*(b/float(s));int k=at(q.x,q.z);if(k<0)continue;for(int l=lHead[k];l>=0;l=lSmp[l].next){auto&S=lSmp[l];if(q.y>S.y+.14f&&q.y<S.y+1.8f)gRaw[S.line].bad[S.i]=1;}float h=q.y-H[k];if(h>.05f&&h<1.75f){int c=h>1.55f?255:int(h*100+.5f);if(c>T[k])T[k]=c;if(h>.24f)block[k]=1;}}};
  auto fine=[&](const vector<array<V,3>>&T,const F*f){for(auto&t:T){V p[3];for(int i=0;i<3;i++)p[i]=f?f->o+f->x*t[i].x+f->y*t[i].y+f->z*t[i].z:t[i];one(p);}};
  fine(parts[0].pos,nullptr);fine(parts[GLASS].pos,nullptr);for(auto&q:insts)if(!parts[q.part].leaf&&!parts[q.part].decal&&q.f.o.x>X0-1&&q.f.o.x<X1+1&&q.f.o.z>Z0-1&&q.f.o.z<Z1+1&&q.f.o.y<g(q.f.o.x,q.f.o.z)+4)fine(parts[q.part].pos,&q.f);
  for(auto&s:sinks)if(s.rise<=.10f)for(int j=max(0,int((s.b-Z0)/C));j<min(nz,int((s.d-Z0)/C)+1);j++)for(int i=max(0,int((s.a-X0)/C));i<min(nx,int((s.c-X0)/C)+1);i++)if(inside(s.p,X0+(i+.5f)*C,Z0+(j+.5f)*C))lawn[size_t(j)*nx+i]=1;   // 與路面齊平的草皮、土面：走得過，滑板會被拖慢
  for(auto&s:sinks)if(s.rise>.10f)for(int j=max(0,int((s.b-Z0)/C));j<min(nz,int((s.d-Z0)/C)+1);j++)for(int i=max(0,int((s.a-X0)/C));i<min(nx,int((s.c-X0)/C)+1);i++)if(inside(s.p,X0+(i+.5f)*C,Z0+(j+.5f)*C)){size_t k=size_t(j)*nx+i;block[k]=9;T[k]=max<int>(T[k],int(s.rise*100));}   // 高起的花台整座擋住
  // 台階自己的立面、踏面前緣不算障礙：頂端跟旁邊的地面一樣高
  {auto T0=T;for(int j=2;j<nz-2;j++)for(int i=2;i<nx-2;i++){size_t k=size_t(j)*nx+i;int v=T0[k];if(!v||v>24)continue;float m=-1e9f;for(int y=-2;y<3;y++)for(int x=-2;x<3;x++)m=max(m,H[k+ptrdiff_t(y)*nx+x]);if(m-H[k]>.065f&&H[k]+v*.01f<m+.03f)T[k]=0;}}
  auto b=block;TD=T;for(int j=2;j<nz-2;j++)for(int i=2;i<nx-2;i++){int v=T[size_t(j)*nx+i];if(v)for(int y=-2;y<3;y++)for(int x=-2;x<3;x++)if(x*x+y*y<=5){auto&t=TD[size_t(j+y)*nx+i+x];if(v>t)t=v;}}int r=int(.24f/C+.5f);for(int j=0;j<nz;j++)for(int i=0;i<nx;i++)if(b[j*nx+i]&1)for(int y=-r;y<=r;y++)for(int x=-r;x<=r;x++)if(x*x+y*y<=r*r&&i+x>=0&&i+x<nx&&j+y>=0&&j+y<nz)block[(j+y)*nx+i+x]|=1;   // 身體半徑
  {auto ok=block;fill(ok.begin(),ok.end(),0);for(int j=0;j<nz;j++){float z=Z0+(j+.5f)*C;if(z>-55&&z<25)for(int i=0;i<nx;i++)if(inside(area,X0+(i+.5f)*C,z))ok[j*nx+i]=1;}
  // 其餘路段：影片路線兩側各 3.2 公尺，加上依 z 給的左右界線（花台、台階另一側也能走）；碰撞仍由幾何決定
  for(auto&p:routePath()){if(p[1]>-50&&p[1]<21)continue;float R=3.2f;int a=int((p[0]-X0)/C),b=int((p[1]-Z0)/C),r=int(R/C);for(int y=-r;y<=r;y++)for(int x=-r;x<=r;x++)if(x*x+y*y<=r*r&&a+x>=0&&a+x<nx&&b+y>=0&&b+y<nz)ok[size_t(b+y)*nx+a+x]=1;}
  static const float W[][3]={{207,3,41},{197,3,31},{190,5,27.5f},{180,13,27.5f},{172,8,27.5f},{166,4,26.5f},{155,2.5f,26.5f},{140,.8f,27},{124,.5f,27},{118,6,27},{108,12,27},{88,12,27},{85,4,26.5f},{78,1.8f,25},{60,1.6f,22},{50,1.4f,18},{46,3.5f,14},{38,4.4f,13.4f},{25,3.4f,11},{25,1,0},{-54,1,0},{-54,-10.9f,1.6f},{-60,-10.4f,1.5f},{-66,-17,1.6f},{-75,-19,3},{-79,-17,5},{-92,-16.6f,5},{-97,-16.4f,-4.4f},{-104,-16.6f,-5.7f},{-116,-17.8f,-6.2f},{-126,-18.7f,-7.7f},{-137,-20.0f,-9},{-149,-21.8f,-10.8f},{-155,-23.2f,-12.4f},{-160,-26,-13.4f},{-164,-36,-14.8f},{-170,-37,-15.4f},{-176,-34,-15.4f},{-183,-29,-15.4f},{-190,-28.6f,-16},{-193,-28.6f,-19.4f},{-210,-29.6f,-19.2f},{-220,-31,-18.8f},{-223,-40,-18.8f},{-231,-44,-19.4f},{-252,-44,-22.4f},{-253,-40.4f,-23},{-262,-41,-27},{-264,-46,-28},{-275,-46.4f,-32.6f},{-285,-44.6f,-34.8f},{-297,-44.6f,-34.6f},{-300,-52,-34.8f},{-306,-57.4f,-35.6f},{-312,-56,-37}};
  int nw=sizeof W/sizeof*W;for(int j=0;j<nz;j++){float z=Z0+(j+.5f)*C;for(int k=0;k+1<nw;k++)if(z<=W[k][0]&&z>W[k+1][0]){float t=(z-W[k][0])/(W[k+1][0]-W[k][0]),a=ler(W[k][1],W[k+1][1],t),b=ler(W[k][2],W[k+1][2],t);for(int i=max(0,int((a-X0)/C));i<nx&&X0+(i+.5f)*C<b;i++)ok[size_t(j)*nx+i]=1;}}
  for(size_t k=0;k<ok.size();k++)if(!ok[k])block[k]|=2;
  // 走不到的角落（樓房內部等）也封掉
  auto s=flood();for(size_t k=0;k<s.size();k++)if(!s[k]&&!block[k])block[k]|=4;}buildGrind();}
#include "grindline.hpp"
#include "reach.hpp"
 float height(float x,float z)const{float s=0;for(int a=-1;a<2;a++)for(int b=-1;b<2;b++)s+=g(x+a*.08f,z+b*.08f);return s/9;}
 bool free(float x,float z)const{int k=at(x,z);return k>=0&&!block[k];}
 V nearest(V p)const{if(free(p.x,p.z))return p;for(float r=.05f;r<3;r+=.05f)for(int a=0;a<32;a++){V q=p+V{cosf(a*TAU/32)*r,0,sinf(a*TAU/32)*r};if(free(q.x,q.z))return q;}return p;}
 void dump(const string& f)const{vector<u32> c(nx*nz);for(int k=0;k<nx*nz;k++){float x=X0+(k%nx+.5f)*C,z=Z0+(k/nx+.5f)*C;int g=clamp(int((H[k]+6)*21),30,220);{int g2=clamp(int((H[k]+6)*21)+(int(floorf(x))+int(floorf(z))&1?5:0),20,230);c[k]=block[k]&1?(block[k]&2?0x282890u:0x3030e0u):block[k]&4?0x602020u:block[k]&2?u32(g2*2/3)*0x10101u:(u32(g2)*0x00101u|u32(min(255,g2+50))<<8);}(void)g;}for(auto&q:cams()){int k=at(q.f.o.x,q.f.o.z);if(k>=0)c[k]=0x30e0e0;}png(f,nx,nz,c.data());}
};
void walkMove(const Walkable& gd,V& p,V d){ // 分段前進，撞牆時沿牆滑動
 float L=len(d);if(L<1e-7f)return;int n=max(1,int(ceilf(L/.03f)));d=d/float(n);
 for(int i=0;i<n;i++){float a0=atan2f(d.z,d.x),l=len(d);bool ok=false;for(float da:{0.f,.35f,-.35f,.7f,-.7f,1.05f,-1.05f,1.35f,-1.35f}){V t=p+V{cosf(a0+da),0,sinf(a0+da)}*(l*cosf(da));if(gd.free(t.x,t.z)){p.x=t.x;p.z=t.z;ok=true;break;}}if(!ok)break;}
}
