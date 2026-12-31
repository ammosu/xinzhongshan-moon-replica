#pragma once
#include "model.hpp"
// ── 充氣娃娃：原貼圖只拿來分辨是哪一塊布，顏色重填成乾淨色塊；五官依 a_0216、a_0238 的比例用位置補畫 ──
const Model&dollModel(){static const Model md=loadModel("assets/props/doll.glb",2048,2.45f,.50f,.010f,.030f,[](V p,V n,V c)->Dab{
  const V white=rgb(0xccd9f0),skin=rgb(0xcfadb0),purp=rgb(0x7447aa),blue=rgb(0x2b74d6),leaf=rgb(0x1f56aa),green=rgb(0x3fa253),ink=rgb(0x29222a),coral=rgb(0xee7f84);
  float mx=max({c.x,c.y,c.z}),mn=min({c.x,c.y,c.z}),sat_=(mx-mn)/max(.02f,mx);V col=white;float h=.5f;int k=0;   // 0 白布 1 紫帽 2 藍 3 綠
  if(sat_>.38f){if(c.y>c.x&&c.y>c.z)k=3;else if(c.z>c.y*1.25f&&c.x>c.y*1.15f)k=1;else if(c.z>c.x*1.25f)k=2;}
  if(p.y>.12f&&p.y<.64f&&p.z>.40f&&p.x<.40f&&p.x>-.36f&&k!=3)k=0;   // 臉上原本的五官、髒色都不要
  if(k==0&&p.y>.56f&&p.x<-.30f-max(0.f,.66f-p.y))k=2;   // 葉子上的淺色葉脈
  bool body=p.y<.50f&&p.z<.36f&&p.x<.16f;if(body&&k==0&&c.z>c.x*1.06f&&p.x<-.40f)k=2;   // 身體上的灰白亂紋併回藍布
  float fx=p.x-.046f;float X=fabsf(fx);bool front=n.z>.05f&&p.z>.30f&&k!=1&&k!=2&&k!=3;
  if(k==1){col=purp;float a=atan2f(p.x-.05f,p.z-.02f),g=fabsf(fmodf(a/.7854f+16.f,1.f)-.5f)*.7854f*.35f;if(p.y>.66f&&p.x<.36f){float l=1-smooth(.0015f,.004f,g);h-=.35f*l;col=col*(1-.14f*l);}}
  else if(k==3){col=green;float u=(p.x-.41f)*.35f+(p.y-.58f)*.94f,v=(p.x-.41f)*.94f-(p.y-.58f)*.35f;(void)u;float l=1-smooth(.002f,.005f,fabsf(v));col=col*(1-.35f*l);h-=.4f*l;}
  else if(k==2){if(p.y>.54f){col=leaf;V a{-.315f,.640f,0},b{-.50f,.80f,0};float d=segD3({p.x,p.y,0},a,b),l=1-smooth(.0032f,.0062f,d);col=ler(col,rgb(0x123f7c),.8f*l);h-=.5f*l;}
   else{col=blue;const V o{-.36f,.16f,-.12f};V q=norm(cw(p-o,V{1/.40f,1/.24f,1/.42f}));float best=9;static const vector<V> pt=[]{vector<V> v;for(int i=0;i<150;i++){float y=1-2*(i+.5f)/150,a=i*2.399963f,r=sqrtf(1-y*y);v.push_back({cosf(a)*r,y,sinf(a)*r});}return v;}();for(auto&w:pt)best=min(best,len(cw(w-q,V{.40f,.24f,.42f})));col=ler(col,white,1-smooth(.0165f,.0185f,best));}}
  else if(front){
   float y=p.y,e=powf(X/.362f,2.5f)+powf(fabsf((y-.315f)/(y>.315f?.325f:.40f)),2.5f);if(y>.035f)col=ler(col,skin,1-smooth(.965f,1.02f,e));   // 臉面
   auto put=[&](V k_,float d,float r){col=ler(col,k_,1-smooth(r-.0022f,r+.0022f,d));};auto arc=[&](float cx,float cy,float hw,float sag){float u=clamp((fx-cx)/hw,-1.f,1.f),yy=cy-sag*(1-u*u),dx=max(0.f,fabsf(fx-cx)-hw),sl=2*sag*u/hw;return hypotf(dx,(y-yy)/sqrtf(1+sl*sl));};
   for(float s:{-1.f,1.f}){put(ink,arc(s*.190f,.402f,.066f,.030f),.0112f);
    {float dx=fx-s*.172f,dy=y-.548f,u=dx*.88f+s*-dy*-.47f,v=-s*-dx*-.47f+dy*.88f;put(ink,hypotf(u/1.0f,v/.82f),.0225f);}
    for(int i=0;i<2;i++){float dx=fx-s*(i?.262f:.312f),dy=y-(i?.312f:.303f),a=s*.55f,u=dx*cosf(a)-dy*sinf(a)*-1.f,v=-dx*sinf(a)+dy*cosf(a);(void)u;put(coral,hypotf(i?u/.82f:u/1.12f,i?v/1.12f:v/.86f),i?.0185f:.0265f);}}
   {float d=hypotf(fx/.0350f,(y-.312f)/.0330f)*.034f;put(ink,d,.034f);h+=0;}put(ink,arc(0,.214f,.062f,.030f),.0112f);
  }
  if(k==0&&!front){float l=1-smooth(.0012f,.0035f,fabsf(p.x-.046f));h-=.3f*l*(p.z<0?1.f:0.f);}
  h+=.10f*(fbm(cw(p,V{4,7,4}),2)-.5f);return {col,h};});return md;}
// 藍色身體露在頭後面太多，往中間收；其餘不動
V dollWarp(V p){if(p.y>.50f&&p.x<-.25f-max(0.f,.66f-p.y)){V b{-.31f,.63f,p.z};p={b.x+(p.x-b.x)*.70f,b.y+(p.y-b.y)*.80f,p.z};}   // 葉耳縮成原片大小
 float k=smooth(-.26f,-.40f,p.x)*(1-smooth(.47f,.56f,p.y))*(1-smooth(.30f,.42f,p.z));if(p.y<.19f&&p.z>.46f)p.z=ler(p.z,.46f+(p.z-.46f)*.32f,1-smooth(.15f,.19f,p.y));float x=p.x;if(x<-.30f)x=ler(x,-.30f+(x+.30f)*.50f,k);return V{x-.02f,p.y,p.z}*2.45f;}
void dollBuild(){modelInto(dollModel(),dollWarp);M w=mt(0xccd9f0,.5f,11,.02f),bu=mt(0x2b74d6,.5f,11,.02f),sm=mt(0xb9c2d6,.6f);const float s=2.45f;
 for(float k:{-1.f,1.f}){V o{(k*.345f+.03f)*s,.010f*s,.480f*s};Local l(yaw(k*10,o));cushion(O,{.330f*s,.140f*s,.150f*s},.80f,w,44);}   // 兩隻往外攤平的白手臂，蓋住模型原本的小圓手
 {const V o{.27f*s,.165f*s,-.16f*s},r{.36f*s,.185f*s,.42f*s};ball(o,r,bu,48,24);for(int i=0;i<130;i++){float y=1-2*(i+.5f)/130,a=i*2.399963f,q=sqrtf(1-y*y);V d{cosf(a)*q,y,sinf(a)*q};if(y<-.35f||d.x<-.1f)continue;V ir{1/r.x,1/r.y,1/r.z},p=o+cw(d,r),n=norm(cw(d,ir)),t=norm(cross(fabsf(n.y)<.9f?Y:X,n)),b=cross(n,t);surface(16,2,w,[&](float u,float v){float g=u*TAU,k=.041f*(1-v);V P=p+t*(cosf(g)*k)+b*(sinf(g)*k);V e=cw(P-o,ir);return o+cw(norm(e),r)+n*.002f;});}}   // 右後側露出的藍底白點身體
 for(V q:{V{-.40f,.006f,.50f},V{.47f,.006f,.50f},V{.55f,.006f,-.35f},V{-.52f,.006f,-.40f}})ring(q*s,.035f,.007f,sm,16,6);}   // 固定環
