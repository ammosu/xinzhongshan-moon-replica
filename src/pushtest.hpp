#pragma once
// 蹬地動作測試：量一次蹬地的重心、軀幹、手腳軌跡（行進方向座標；側向以蹬地腳那側為正，公分／度）。walk --tricks push；PUSH_TRACE=1 印整段
#include "rider.hpp"
bool testPush(const Walkable&g,const RiderModel&M){V o{};float yw=0;if(!testSpot(g,14,o,yw))return false;bool all=true,tr=getenv("PUSH_TRACE");
 fprintf(stderr,"蹬地動作\n  情況              前傾 骨盆偏 胸偏  後抬腳 重心下沉 手前擺 支撐膝 髖後於腳 支撐踝 蹬地踝（彎向腳背為正）\n");
 for(int c=0;c<4;c++){Ride R;R.goofy=c&1;R.place(g,o,yw);R.v=2.6f;if(c&2)R.byaw=180;Rider r;r.m=&M;const float dt=1/60.f;int n=0;float t0=-1;const int pf=(R.goofy?0:1)^(c>>1),sf=1-pf;
  float lean=0,py=0,cy=0,lift=0,hi=-9,lo=9,h0=-9,h1=9,knee=180,back=0,a0=99,a1=-99,b0=99,b1=-99;int k=0;
  for(float t=0;t<3.2f;t+=dt){In in;in.push=true;R.evs.clear();R.tick(g,dt,in);r.update(R,g,dt);for(auto&e:R.evs)if(e.t==EV_PUSH&&++n==2)t0=t;if(t0<0)continue;float u=t-t0;if(n>2)break;
   V td=R.fwd();F S=R.board(g);float gf=R.goofy?-1:1;V sd=norm(V{S.x.x*gf,0,S.x.z*gf});auto P=[&](int b){return r.org+r.J[b].o;};const int FT[2]={B_LFT,B_RFT},SN[2]={B_LSN,B_RSN},TH[2]={B_LTH,B_RTH},UA[2]={B_LUA,B_RUA},HA[2]={B_LHA,B_RHA};
   auto sole=[&](int i){V so=M.sole;so.x*=i?1:-1;return P(FT[i])+r.J[FT[i]].vec(so-M.b[FT[i]]);};auto dir=[&](int b){V f=-r.J[b].z;return atan2f(dot(f,sd),dot(f,td))/deg;};
   V a=sole(pf)-sole(sf),p=P(B_HIPS)-sole(sf),h=P(HA[pf])-P(UA[pf]),q=P(HA[sf])-P(UA[sf]),tk=norm(P(B_NECK)-P(B_HIPS));float ln=atan2f(dot(tk,td),tk.y)/deg;V k0=norm(P(TH[sf])-P(SN[sf])),k1=norm(P(FT[sf])-P(SN[sf]));float kn=acosf(clamp(dot(k0,k1),-1.f,1.f))/deg;float gy=g.height(sole(pf).x,sole(pf).z),fh=sole(pf).y-gy,hh=P(B_HIPS).y-R.p.y;
   auto fx=[&](int i){V s=norm(P(SN[i])-P(FT[i]));const F&f=r.J[FT[i]];return atan2f(-dot(s,f.z),dot(s,f.y))/deg;};{float e=fx(sf),w=fx(pf);a0=min(a0,e);a1=max(a1,e);if(r.foSt[pf]){b0=min(b0,w);b1=max(b1,w);}}
   if(tr&&k++%2==0)fprintf(stderr,"%4.2f st%d 腳高%4.0f | 腳對支撐 前%4.0f 側%4.0f | 骨盆 前%4.0f 側%4.0f 高%4.0f | 朝向 盆%4.0f 胸%4.0f 傾%4.0f | 蹬側手 前%4.0f 側%4.0f 高%4.0f | 另手 前%4.0f 側%4.0f 高%4.0f | 膝%4.0f 蹬踝%4.0f\n",u,r.foSt[pf],fh*100,dot(a,td)*100,dot(a,sd)*100,dot(p,td)*100,dot(p,sd)*100,hh*100,dir(B_HIPS),dir(B_CHEST),ln,dot(h,td)*100,dot(h,sd)*100,h.y*100,dot(q,td)*100,dot(q,sd)*100,q.y*100,kn,fx(pf));
   if(r.foSt[pf]==1&&r.planted){lean=max(lean,ln);py=max(py,fabsf(dir(B_HIPS)));cy=max(cy,fabsf(dir(B_CHEST)));knee=min(knee,kn);back=dot(p,td)*100;}if(r.foSt[pf]==2&&dot(a,td)<0)lift=max(lift,fh*100);hi=max(hi,hh);lo=min(lo,hh);h0=max(h0,dot(h,td));h1=min(h1,dot(h,td));}
  fprintf(stderr,"  %s%s %5.0f %5.0f %5.0f %6.0f %6.0f %7.0f %7.0f %7.0f   %3.0f～%-3.0f %4.0f～%-3.0f\n",c&2?"反腳":"一般",c&1?"（右腳前）":"          ",lean,py,cy,lift,(hi-lo)*100,(h0-h1)*100,knee,back,a0,a1,b0,b1);
  bool ok=lean>=18&&lean<=38&&py<=35&&cy<=25&&lift>=11&&lift<=30&&h0-h1>=.22f&&knee>=95;all&=ok;}   // 範圍取自真人蹬地的動作捕捉，照身高換算後留餘裕
 fprintf(stderr,"蹬地測試：%s\n",all?"通過":"✗ 超出真人範圍");return all;}
