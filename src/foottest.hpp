#pragma once
// 著地腳測試：沿路線亂按（蹬地、煞車、轉彎、跳轉 180、倒退），逐格看踩在地上的是不是後腳、在不在身體正面那側、有沒有拖著滑。walk --tricks foot
#include "rider.hpp"
#include <random>
bool testFoot(const Walkable&g,const RiderModel&M,const vector<P2>&way){
 enum{PUSH,BRAKE,IDLE,NK};const char*KN[]={"蹬地","煞車","停著"};struct Res{int n[NK]{},sw[NK]{},lead[NK]{},wrong[NK]{},under[NK]{},slip[NK]{};float minS[NK]{9,9,9},maxSl[NK]{},far=0;char ex[4][120]{};};const int NR=160;vector<Res> rs(NR);atomic<int> q{0};
 {vector<jthread> th;for(int w=0;w<10;w++)th.emplace_back([&]{for(int j;(j=q++)<NR;){auto&r=rs[j];mt19937 rg(1000+j);auto U=[&](float a,float b){return a+(b-a)*float(rg()%10000)/1e4f;};size_t i=8+size_t(j*977)%(way.size()-16);float h0=atan2f(way[i+3][0]-way[i-3][0],-(way[i+3][1]-way[i-3][1]))/deg;Ride R;R.goofy=j&1;R.place(g,{way[i][0],0,way[i][1]},h0);Rider rd;rd.m=&M;const float dt=1/60.f;
  V pl[2]{};int ps[2]{-1,-1};In in;float next=0;int act=0;float at=0;
  for(float t=0;t<24;t+=dt){at+=dt;if(t>=next){act=int(rg()%9);next=t+U(.35f,1.6f);at=0;in=In{};if(act==5)next=t+1.5f;in.steer=float(int(rg()%3)-1);}
   if(act<=2)in.push=true;else if(act==3||act==4)in.brake=true;else if(act==5){in.jump=at<.45f;in.steer=at>.47f&&at<.92f?(j&2?1.f:-1.f):0;}else if(act==6)in.steer=0;
   R.evs.clear();R.tick(g,dt,in);rd.update(R,g,dt);if(R.mode!=ROLL){ps[0]=ps[1]=-1;continue;}F S=R.board(g);V td=R.fwd();float gf=R.goofy?-1:1;V face=norm(V{S.x.x*gf,0,S.x.z*gf});int fi=R.goofy?1:0;
   for(int f=0;f<2;f++){int s=rd.foSt[f];int k=s==1&&rd.planted?PUSH:s==3?BRAKE:s==4?IDLE:-1;const int FT[2]={B_LFT,B_RFT};V so=M.sole;so.x*=f?1:-1;V sp=rd.org+rd.J[FT[f]].o+rd.J[FT[f]].vec(so-M.b[FT[f]]);
    if(k>=0&&rd.foT[f]>.16f){r.n[k]++;bool sw=dot(-S.z,td)<0;r.sw[k]+=sw;float home=f==fi?-.185f:.262f;bool lead=dot(S.z,td)*home>0;float sd=dot(sp-S.o,face);r.lead[k]+=lead;r.wrong[k]+=sd<0;r.under[k]+=sd<.12f;r.minS[k]=min(r.minS[k],sd);if(k==PUSH)r.far=max(r.far,fabsf(dot(sp-S.o,td)));if(ps[f]==k&&k!=BRAKE){float d=hypotf(sp.x-pl[f].x,sp.z-pl[f].z);r.slip[k]+=d>.004f;r.maxSl[k]=max(r.maxSl[k],d);}
     if(sd<.12f&&!r.ex[k][0])snprintf(r.ex[k],120,"第 %d 組 %.2f 秒 %s 側向 %.0f cm v %.2f 轉 %.0f 度/秒",j,t,KN[k],sd*100,R.v,R.yawRate/deg);}
    ps[f]=k;pl[f]=sp;}}}});}
 bool ok=true;fprintf(stderr,"著地腳：%d 組、每組 24 秒\n",NR);for(int k=0;k<NK;k++){int n=0,sw=0,ld=0,wr=0,un=0,sl=0;float ms=9,mx=0,fr=0;for(auto&r:rs){n+=r.n[k];sw+=r.sw[k];ld+=r.lead[k];wr+=r.wrong[k];un+=r.under[k];sl+=r.slip[k];ms=min(ms,r.minS[k]);mx=max(mx,r.maxSl[k]);fr=max(fr,r.far);}
  fprintf(stderr,"  %s %d 格（反腳滑行 %d）：用到前腳 %d、跑到另一側 %d、踩進板下 %d（最近 %.0f cm）、打滑 %d（最大 %.1f cm／格）",KN[k],n,sw,ld,wr,un,ms*100,sl,mx*100);if(k==PUSH)fprintf(stderr,"、離板前後最遠 %.0f cm",fr*100);fprintf(stderr,"\n");ok&=n>100&&(k==IDLE||sw>50)&&!ld&&!wr&&!un&&!sl;int c=0;for(auto&r:rs)if(r.ex[k][0]&&c++<4)fprintf(stderr,"    %s\n",r.ex[k]);}
 fprintf(stderr,"著地腳測試：%s\n",ok?"通過":"✗ 有不合理的腳");return ok;}
