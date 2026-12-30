// 影片版：逐格同鏡位算圖。--seq 目錄 [--list 0,170] [--spp 64] [--width 540]
#include "geo.hpp"
#include "art.hpp"
#include "png.hpp"
#include "sky.hpp"
#include "scene.hpp"
#include "vk.hpp"
#include "view.hpp"
double now(){return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count();}
int flags=0,mode=0; // 0 成品、1 深度、2 反照率、3 材質編號（量測用）
void render(GPU& gpu,int n,int w,int h,int spp){
 auto&c=cams();int N=c.size();const Cam&q=c[n],&a=c[max(0,n-1)],&b=c[min(N-1,n+1)];float inv=1.f/(min(N-1,n+1)-max(0,n-1)),k=w/1080.f;Expo ex=expoAt(n);V g=ex.gain;((V4*)gpu.ctl.ptr)[22]=blurAt(n);
 Push pc{{q.f.o,FOC*k},{q.f.x,g.x},{q.f.y,g.y},{q.f.z,g.z},{(b.f.o-a.f.o)*inv,q.cx*k},{(cross(a.f.x,b.f.x)+cross(a.f.y,b.f.y)+cross(a.f.z,b.f.z))*(.5f*inv),q.cy*k},w,h,0,n,0,0,0,flags,{ex.sun,ex.white}};
 const int B=96;for(int s=0;s<spp;s+=8){pc.pass=mode>=2?mode:0;pc.spp=min(8,spp-s);pc.sample0=s;for(int y=0;y<h;y+=B){pc.y0=y;gpu.dispatch(0,pc,min(B,h-y));}}
 pc.y0=0;auto P=[&](int p){pc.pass=p;gpu.record(1,pc,h);};gpu.begin();if(mode)P(25+mode);else for(int p=0;p<9;p++)P(p);gpu.submit();
}
int main(int argc,char**argv)try{
 int w=1080,spp=256;vector<int> fr;string out;bool resume=false;
 for(int i=1;i<argc;i++){string a=argv[i];auto next=[&]()->string{if(++i>=argc)throw runtime_error("缺少參數："+a);return argv[i];};
  if(a=="--seq")out=next();else if(a=="--spp")spp=max(1,stoi(next()));else if(a=="--width")w=stoi(next());else if(a=="--depth")mode=1;else if(a=="--albedo")mode=2;else if(a=="--ids")mode=3;else if(a=="--noleafshadow")flags|=4;else if(a=="--noshadow")flags|=8;else if(a=="--resume")resume=true;else if(a=="--cams")CAMFILE=next();else if(a=="--walkscene")WALK=true;
  else if(a=="--list"){string s=next();for(char&c:s)if(c==',')c=' ';stringstream q(s);int n;while(q>>n)fr.push_back(n);}
  else throw runtime_error("不認得的參數 "+a);}
 if(out.empty()){cerr<<"render --seq 輸出目錄 [--list 0,170] [--spp 256] [--width 1080] [--resume]\n";return 1;}
 int N=cams().size();if(fr.empty())for(int i=0;i<N;i++)fr.push_back(i);filesystem::create_directories(out);int h=w*16/9;
 auto name=[&](int n){char b[32];snprintf(b,32,"/%04d.png",n);return out+b;};
 if(resume)erase_if(fr,[&](int n){return filesystem::exists(name(n));});
 double t=now();buildSky();scene();cerr<<"場景 "<<now()-t<<" 秒\n";if(mode==3){ofstream f(out+"/materials.txt");for(size_t i=0;i<mats.size();i++)f<<i+1<<" "<<int(mats[i].tex+.5f)<<" "<<mats[i].col.x<<" "<<mats[i].col.y<<" "<<mats[i].col.z<<"\n";}GPU gpu;gpu.init(w,h);vector<Part>().swap(parts);cerr<<"上傳 "<<now()-t<<" 秒\n";
 auto L=look();memcpy(gpu.ctl.ptr,L.data(),L.size()*16);double t0=now();int done=0;
 // PNG 壓縮另開執行緒，GPU 不等它
 vector<jthread> wr;for(int n:fr){if(n<0||n>=N)continue;render(gpu,n,w,h,spp);vector<u32> px((u32*)gpu.result.ptr,(u32*)gpu.result.ptr+size_t(w)*h);if(wr.size()>=4)wr.erase(wr.begin());
  wr.emplace_back([p=move(px),f=name(n),w,h]{png(f+".part",w,h,p.data());filesystem::rename(f+".part",f);});if(++done%50==0)cerr<<n<<"  "<<(now()-t0)/done<<" 秒/格\n";}
 wr.clear();cerr<<"完成 "<<done<<" 格，"<<(now()-t0)/max(1,done)<<" 秒/格\n";
}catch(const exception& e){cerr<<"render: "<<e.what()<<endl;return 1;}
