#pragma once
// 走路用格網（5 公分一格）：地面高度用影片版同一條曲面，障礙由場景三角形求出，再套手訂可走範圍
struct Walkable{
 static constexpr float C=.05f,X0=-15,Z0=-57,X1=10,Z1=28;int nx=int((X1-X0)/C),nz=int((Z1-Z0)/C);vector<unsigned char> block;
 // 可走範圍：影片走過的路線向兩側擴到有把握的地方；牆、欄杆、花台由幾何自己擋
 Poly area{{-2.35f,6.5f},{-2.3f,12.6f},{.9f,13.4f},{3.2f,14.2f},{4.6f,20.f},{5.0f,23.5f},{7.2f,23.5f},{6.9f,14.f},{6.3f,8.2f},{5.6f,6.5f},{5.6f,-5.6f},{3.7f,-7.0f},{2.75f,-9.2f},{2.35f,-10.8f},{2.05f,-12.8f},{2.35f,-14.4f},{4.0f,-15.6f},{6.4f,-15.2f},{7.6f,-16.2f},{6.6f,-18.6f},{4.4f,-18.5f},{1.8f,-17.1f},{1.1f,-16.75f},{-.7f,-16.9f},{-3.2f,-18.1f},{-5.6f,-19.9f},{-6.6f,-21.2f},{-6.9f,-23.4f},{-6.2f,-27},{-5.4f,-31},{-5.0f,-35},{-4,-44.8f},{-2.0f,-45.2f},{-1.6f,-41.6f},{3.0f,-41.8f},{5.0f,-42.4f},{4.35f,-44.6f},{3.4f,-48},{1.8f,-53.4f},{-6,-53.4f},{-8.2f,-54.0f},{-10.6f,-54.0f},{-10.9f,-46},{-10.75f,-38},{-10.25f,-32},{-9.95f,-29},{-10.4f,-26},{-11.0f,-22.9f},{-11.6f,-20.6f},{-11.3f,-15.5f},{-10.4f,-11.9f},{-6.2f,-11.6f},{-4.5f,-10.95f},{-3.5f,-9.5f},{-2.75f,-7.4f},{-2.42f,-4.4f},{-2.42f,-3.3f},{-2.8f,-2.5f},{-3.8f,-2.15f},{-4.35f,-1.6f},{-4.3f,-.4f},{-4.15f,1.0f},{-3.7f,1.8f},{-2.9f,3.0f},{-2.1f,4.5f}};
 int at(float x,float z)const{int i=int((x-X0)/C),j=int((z-Z0)/C);return x<X0||z<Z0||i>=nx||j>=nz?-1:j*nx+i;}
 void build(){block.assign(nx*nz,0);auto one=[&](const V*p){
   float x0=min({p[0].x,p[1].x,p[2].x}),x1=max({p[0].x,p[1].x,p[2].x}),z0=min({p[0].z,p[1].z,p[2].z}),z1=max({p[0].z,p[1].z,p[2].z}),y1=max({p[0].y,p[1].y,p[2].y}),y0=min({p[0].y,p[1].y,p[2].y});if(x1<X0||x0>X1||z1<Z0||z0>Z1||y1<-1.3f||y0>4.2f)return;
   float e=max({len(p[1]-p[0]),len(p[2]-p[0]),len(p[2]-p[1])});int s=clamp(int(e/(C*.7f))+1,1,900);
   for(int a=0;a<=s;a++)for(int b=0;b<=s-a;b++){V q=p[0]+(p[1]-p[0])*(a/float(s))+(p[2]-p[0])*(b/float(s));int k=at(q.x,q.z);if(k<0||block[k])continue;float h=q.y-gy(q.x,q.z);if(h>.24f&&h<1.75f)block[k]=1;}};
  auto fine=[&](const vector<array<V,3>>&T,const F*f){for(auto&t:T){V p[3];for(int i=0;i<3;i++)p[i]=f?f->o+f->x*t[i].x+f->y*t[i].y+f->z*t[i].z:t[i];one(p);}};
  fine(parts[0].pos,nullptr);fine(parts[GLASS].pos,nullptr);for(auto&q:insts)if(!parts[q.part].leaf&&!parts[q.part].decal&&fabsf(q.f.o.x)<16&&q.f.o.z>Z0-1&&q.f.o.z<Z1+1&&q.f.o.y<4)fine(parts[q.part].pos,&q.f);
  auto b=block;int r=int(.24f/C+.5f);for(int j=0;j<nz;j++)for(int i=0;i<nx;i++)if(b[j*nx+i]==1)for(int y=-r;y<=r;y++)for(int x=-r;x<=r;x++)if(x*x+y*y<=r*r&&i+x>=0&&i+x<nx&&j+y>=0&&j+y<nz)block[(j+y)*nx+i+x]=1;   // 身體半徑
  for(int j=0;j<nz;j++)for(int i=0;i<nx;i++)if(!inside(area,X0+(i+.5f)*C,Z0+(j+.5f)*C))block[j*nx+i]|=2;}
 float height(float x,float z)const{float s=0;for(int a=-1;a<2;a++)for(int b=-1;b<2;b++)s+=gy(x+a*.08f,z+b*.08f);return s/9;}
 bool free(float x,float z)const{int k=at(x,z);return k>=0&&!block[k];}
 V nearest(V p)const{if(free(p.x,p.z))return p;for(float r=.05f;r<3;r+=.05f)for(int a=0;a<32;a++){V q=p+V{cosf(a*TAU/32)*r,0,sinf(a*TAU/32)*r};if(free(q.x,q.z))return q;}return p;}
 void dump(const string& f)const{vector<u32> c(nx*nz);for(int k=0;k<nx*nz;k++){float x=X0+(k%nx+.5f)*C,z=Z0+(k/nx+.5f)*C;int g=clamp(int((gy(x,z)+1.2f)*85),30,220);c[k]=block[k]&1?(block[k]&2?0x181870u:0x3030e0u):block[k]&2?u32(g/4)*0x10101u:u32(g)*0x10101u;}for(auto&q:cams()){int k=at(q.f.o.x,q.f.o.z);if(k>=0)c[k]=0x30e0e0;}png(f,nx,nz,c.data());}
};
void walkMove(const Walkable& gd,V& p,V d){ // 分段前進，撞牆時沿牆滑動
 float L=len(d);if(L<1e-7f)return;int n=max(1,int(ceilf(L/.03f)));d=d/float(n);
 for(int i=0;i<n;i++){float a0=atan2f(d.z,d.x),l=len(d);bool ok=false;for(float da:{0.f,.35f,-.35f,.7f,-.7f,1.05f,-1.05f,1.35f,-1.35f}){V t=p+V{cosf(a0+da),0,sinf(a0+da)}*(l*cosf(da));if(gd.free(t.x,t.z)){p.x=t.x;p.z=t.z;ok=true;break;}}if(!ok)break;}
}
