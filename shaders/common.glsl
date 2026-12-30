#extension GL_EXT_ray_query : require
layout(local_size_x=8,local_size_y=8) in;
struct Attr{uint n[3];float uv[6];uint mat;};
struct Material{vec4 base,props,uv;};   // base.w 粗糙度；props: metal, emit, glass, type；uv 為各型別參數
struct Pixel{vec4 col,nd,alb,sky;};     // col 幾何亮度總和與樣本數；nd 法線、距離；alb 反照率總和；sky 直接看到的天空與樣本數
struct InstRow{uint tri,seed,pad0,pad1;};
layout(binding=0) uniform accelerationStructureEXT scene;
layout(binding=1,std430) readonly buffer Pos{float vp[];};
layout(binding=2,std430) readonly buffer At{Attr at[];};
layout(binding=3,std430) readonly buffer Materials{Material mat[];};
layout(binding=4,std430) readonly buffer Texture{uint texels[];};
layout(binding=5,std430) readonly buffer Sky{uint sky[];};
layout(binding=6,std430) readonly buffer Insts{InstRow irow[];};
layout(binding=7,std430) buffer Pixels{Pixel px[];};
layout(binding=8,std430) buffer A{vec4 tmp[];};
layout(binding=9,std430) buffer B{vec4 tmp2[];};
layout(binding=10,std430) buffer C{vec4 tmp3[];};
layout(binding=11,std430) buffer Output{uint rgba[];};
layout(binding=14,std430) readonly buffer Ctl{vec4 ctl[64];};
layout(binding=15,std430) readonly buffer GMap{uint gm[];};
#ifdef ROUTE
struct SkinV{float x,y,z;uint n,j,w,c,f;};
layout(binding=16,std430) readonly buffer SV{SkinV sv[];};
layout(binding=18,std430) readonly buffer PrevP{float pp[];};
layout(binding=19,std430) buffer Mo{vec4 mo[];};            // 上一格位置減這一格位置；w＝1 表示會動的東西
layout(binding=20,std430) readonly buffer Dyn{vec4 dy[];};   // [0].x 盒數、[1..28] 每盒兩列（中心、半長）；32 起每件三列上一格變換
#endif
// eye.w 焦距(px)；rt/up/back.w 逐格增益；dx,dy 平移與旋轉速度（每格），dx.w,dy.w 主點偏移(px)
layout(push_constant) uniform Push{vec4 eye,rt,up,back,dx,dy;int w,h,y0,frame,sample0,spp,pass,flags;vec4 sun;}pc;   // sun：太陽強度倍率、光源加寬、天空光倍率
#define SUN ctl[0].xyz
#define SUNR ctl[0].w
#define SUNC ctl[1].rgb
#define SKYK ctl[2].rgb
const float pi=3.141592654;
uint hash(uint s){s^=s>>16;s*=0x7feb352du;s^=s>>15;s*=0x846ca68bu;s^=s>>16;return s;}
uint state;
float rand(){state=state*1664525u+1013904223u;return float(hash(state)>>8)*(1./16777216.);}
float sat(float v){return clamp(v,0.,1.);}
vec3 sat3(vec3 v){return clamp(v,vec3(0),vec3(1));}
float sq(float x){return x*x;}
float lum(vec3 c){return dot(c,vec3(.2126,.7152,.0722));}
ivec2 coord(){return ivec2(gl_GlobalInvocationID.xy)+ivec2(0,pc.y0);}
int idx(ivec2 p){p=clamp(p,ivec2(0),ivec2(pc.w-1,pc.h-1));return p.x+p.y*pc.w;}
uint hi3(ivec3 p){return hash(uint(p.x)*73856093u^uint(p.y)*19349663u^uint(p.z)*83492791u);}
float h3(ivec3 p){return float(hi3(p)>>8)*(1./16777216.);}
float noise(vec3 p){ivec3 i=ivec3(floor(p));vec3 f=fract(p);f=f*f*(3.-2.*f);
 return mix(mix(mix(h3(i),h3(i+ivec3(1,0,0)),f.x),mix(h3(i+ivec3(0,1,0)),h3(i+ivec3(1,1,0)),f.x),f.y),
            mix(mix(h3(i+ivec3(0,0,1)),h3(i+ivec3(1,0,1)),f.x),mix(h3(i+ivec3(0,1,1)),h3(i+ivec3(1,1,1)),f.x),f.y),f.z);}
float fbm(vec3 p,int o){float s=0.,a=.5;for(int i=0;i<o;i++){s+=a*noise(p);p=vec3(p.y*1.62-p.x*1.18+3.1,p.x*1.62+p.y*1.18+7.7,p.z*2.02+1.3);a*=.5;}return s/(1.-a*2.);}
const int SW=8192,SH=3072;   // 天空圖：方位 -180..180（0＝-z 北，東為正），仰角 -15..90；存顯示端線性色
vec3 unpackSky(uint c){return vec3(c&1023u,(c>>10)&1023u,(c>>20)&1023u)*(1./1023.);}
vec3 skyAt(vec3 d){
 float u=(atan(d.x,-d.z)/(2.*pi)+.5)*float(SW)-.5,v=(90.-degrees(asin(clamp(d.y,-1.,1.))))/105.*float(SH)-.5;
 v=clamp(v,0.,float(SH)-1.001);ivec2 i=ivec2(floor(u),floor(v));vec2 f=vec2(u,v)-vec2(i);
 #define T(a,b) unpackSky(sky[((i.x+a+SW)%SW)+(i.y+b)*SW])
 vec3 c=mix(mix(T(0,0),T(1,0),f.x),mix(T(0,1),T(1,1),f.x),f.y);return c*c;
}
vec3 octD(uint u){vec2 e=vec2(int(u<<16)>>16,int(u)>>16)/32767.;vec3 n=vec3(e,1.-abs(e.x)-abs(e.y));if(n.z<0.)n.xy=(1.-abs(n.yx))*vec2(n.x<0.?-1.:1.,n.y<0.?-1.:1.);return normalize(n);}
