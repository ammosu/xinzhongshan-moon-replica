#pragma once
#include <ft2build.h>
#include FT_FREETYPE_H
#include FT_OUTLINE_H
#include <map>
#include <zlib.h>
// 0–8 為既有字型；9 起供招牌使用。缺字型時退回黑體或 Liberation Sans，不中斷
enum Face{HEI_LIGHT=9,HEI_MED,HEI_BLACK,MING,MING_BOLD,MING_BLACK,KAI,SONG,ZHENHEI,LATO_LIGHT,LATO,LATO_BLACK,NARROW,GEO,GEO_BOLD,BOOKMAN,CENTURY,PALATINO,CHANCERY,NFACE};
FT_Face font(int id){
 static FT_Library lib=nullptr;static FT_Face faces[NFACE]{};
 if(!lib)FT_Init_FreeType(&lib);
 const char* paths[NFACE]={"/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf","/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf","/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf","/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc","/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc","/usr/share/fonts/truetype/liberation/LiberationSerif-BoldItalic.ttf","/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf","/usr/share/fonts/truetype/liberation/LiberationSerif-Regular.ttf","/usr/share/fonts/truetype/liberation/LiberationSerif-Bold.ttf",
  "/usr/share/fonts/opentype/noto/NotoSansCJK-Light.ttc","/usr/share/fonts/opentype/noto/NotoSansCJK-Medium.ttc","/usr/share/fonts/opentype/noto/NotoSansCJK-Black.ttc",
  "/usr/share/fonts/opentype/noto/NotoSerifCJK-Regular.ttc","/usr/share/fonts/opentype/noto/NotoSerifCJK-Bold.ttc","/usr/share/fonts/opentype/noto/NotoSerifCJK-Black.ttc",
  "/usr/share/fonts/truetype/arphic/ukai.ttc","/usr/share/fonts/truetype/arphic/uming.ttc","/usr/share/fonts/truetype/wqy/wqy-zenhei.ttc",
  "/usr/share/fonts/truetype/lato/Lato-Light.ttf","/usr/share/fonts/truetype/lato/Lato-Regular.ttf","/usr/share/fonts/truetype/lato/Lato-Black.ttf","/usr/share/fonts/truetype/liberation/LiberationSansNarrow-Bold.ttf",
  "/usr/share/fonts/opentype/urw-base35/URWGothic-Book.otf","/usr/share/fonts/opentype/urw-base35/URWGothic-Demi.otf","/usr/share/fonts/opentype/urw-base35/URWBookman-Demi.otf","/usr/share/fonts/opentype/urw-base35/C059-Bold.otf","/usr/share/fonts/opentype/urw-base35/P052-Bold.otf","/usr/share/fonts/opentype/urw-base35/Z003-MediumItalic.otf"};
 int face=id==3||id==4||(id>=HEI_LIGHT&&id<=MING_BLACK)?3:id==KAI||id==SONG?2:0;
 if(!faces[id]&&FT_New_Face(lib,paths[id],face,&faces[id])){
  if(id<HEI_LIGHT)throw runtime_error(string("Missing system font ")+paths[id]);
  cerr<<"font fallback: "<<paths[id]<<"\n";faces[id]=font(id<=ZHENHEI?4:1);}
 return faces[id];
}
int color(V v){
 return int(255*sat(v.x)+.5f)*65536+int(255*sat(v.y)+.5f)*256+int(255*sat(v.z)+.5f);
}
int mixc(int a,int b,float t){return color(ler(rgb(a),rgb(b),t));}
int mul(int a,float t){return color(rgb(a)*t);}
// 招牌貼圖：assets/signs/*.png（8 位元 RGB、不交錯），由 tools/cut_signs.py 產生
struct Art{int w=0,h=0;vector<u32> p;};
const Art& loadArt(const string&name){
 static map<string,Art> all;auto it=all.find(name);if(it!=all.end())return it->second;Art&a=all[name];
 ifstream f("assets/signs/"+name+".png",ios::binary);if(!f){cerr<<"缺招牌貼圖 "<<name<<"，改用字型繪製\n";return a;}
 vector<unsigned char> d((istreambuf_iterator<char>(f)),{}),z;auto be=[&](size_t o){return u32(d[o])<<24|u32(d[o+1])<<16|u32(d[o+2])<<8|d[o+3];};
 int w=0,h=0;for(size_t o=8;o+12<=d.size();){size_t n=be(o);if(o+12+n>d.size())break;string t(d.begin()+o+4,d.begin()+o+8);if(t=="IHDR"){w=be(o+8);h=be(o+12);if(d[o+16]!=8||d[o+17]!=2||d[o+20])return a;}else if(t=="IDAT")z.insert(z.end(),d.begin()+o+8,d.begin()+o+8+n);o+=12+n;}
 size_t st=w*3;vector<unsigned char> r((st+1)*h);uLongf m=r.size();if(!w||uncompress(r.data(),&m,z.data(),z.size())!=Z_OK||m!=r.size())return a;
 vector<unsigned char> up(st),cu(st);a.p.resize(size_t(w)*h);for(int y=0;y<h;y++){auto*s=&r[y*(st+1)];int t=*s++;for(size_t i=0;i<st;i++){int A=i<3?0:cu[i-3],B=up[i],C=i<3?0:up[i-3],q=0;if(t==1)q=A;else if(t==2)q=B;else if(t==3)q=(A+B)/2;else if(t==4){int e=A+B-C,x=abs(e-A),u=abs(e-B),v=abs(e-C);q=x<=u&&x<=v?A:u<=v?B:C;}cu[i]=s[i]+q;}for(int x=0;x<w;x++)a.p[y*w+x]=cu[x*3]<<16|cu[x*3+1]<<8|cu[x*3+2];up=cu;}
 a.w=w;a.h=h;return a;
}
struct Canvas{
 int w,h;vector<u32> pix;
 // 換成貼圖。k＝亮度；mode 0 整張取代，1 保留原本的透明輪廓，2 黑底白線轉成玻璃貼紙。沒有檔案就維持原本畫的內容
 bool art(const string&name,float k=1,int mode=0){
  const Art&a=loadArt(name);if(!a.w)return false;auto dim=[&](u32 c){u32 o=0;for(int s=0;s<24;s+=8)o|=u32(min(255.f,float(c>>s&255)*k))<<s;return o;};
  if(mode==1){for(int y=0;y<h;y++)for(int x=0;x<w;x++)if(!(pix[y*w+x]>>24))pix[y*w+x]=dim(a.p[min(a.h-1,y*a.h/h)*a.w+min(a.w-1,x*a.w/w)]);return true;}
  w=a.w;h=a.h;pix=a.p;for(auto&c:pix){if(mode==2){float l=max({c>>16&255,c>>8&255,c&255})/255.f;l=sat((l-.12f)/.55f);u32 v=dim(0xe6e6dc);c=u32(255*(1-l))<<24|v;}else c=dim(c);}return true;
 }
 // 不變形地放進 W:H 的版面，周圍用貼圖邊緣的底色補滿；ax＝水平位置 0–1
 bool fit(const string&name,float aspect,float k=1,float ax=.5f){
  if(!art(name,k))return false;int W=w,H=h;if(aspect>float(w)/h)W=int(h*aspect);else H=int(w/aspect);if(W==w&&H==h)return true;
  vector<u32> o(size_t(W)*H);int X=int((W-w)*ax),Yy=(H-h)/2;for(int y=0;y<H;y++)for(int x=0;x<W;x++)o[size_t(y)*W+x]=pix[size_t(min(h-1,max(0,y-Yy)))*w+min(w-1,max(0,x-X))];pix=move(o);w=W;h=H;return true;
 }
 struct Fx{float slant=0,bold=0,jitter=0,wear=0;}fx;   // 招牌字：傾斜、加粗(字高比例)、逐字錯位、掉漆；用完設回 fx={}
 Canvas(int W,int H,u32 c=0):w(W),h(H),pix(w*h,c){}
 void put(int x,int y,int c,float alpha=1){
  if(x<0||y<0||x>=w||y>=h)return;
  auto &p=pix[y*w+x];p=alpha>=1?c:mixc(p,c,sat(alpha));
 }
 void fill(int x,int y,int W,int H,int c,float alpha=1){
  for(int j=max(y,0);j<min(h,y+H);j++)for(int i=max(0,x);i<min(w,x+W);i++)put(i,j,c,alpha);
 }
 void ellipse(float x,float y,float rx,float ry,int c,float alpha=1){
  for(int j=int(y-ry);j<=y+ry;j++)for(int i=int(x-rx);i<=x+rx;i++)if(sq((i-x)/rx)+sq((j-y)/ry)<1)put(i,j,c,alpha);
 }
 void dot2(float x,float y,float r,int c,float a=1){ellipse(x,y,r,r,c,a);}
 void line(float x,float y,float u,float v,float r,int c,float alpha=1){
  int n=ceilf(max(abs(x-u),abs(y-v)))+1;
  for(int i=0;i<=n;i++){float t=float(i)/n;dot2(ler(x,u,t),ler(y,v,t),r,c,alpha);}
 }
 void poly(const vector<pair<float,float>>& vertices,int c,float alpha=1){
  vector<pair<float,float>> a(vertices);vector<float> xs;
  for(int y=0;y<h;y++){
   xs.clear();auto [x0,y0]=a.back();
   for(auto [x1,y1]:a){if((y0>y)!=(y1>y))xs.push_back(ler(x0,x1,(y-y0)/(y1-y0)));x0=x1;y0=y1;}
   sort(xs.begin(),xs.end());for(int j=1;j<int(xs.size());j+=2)for(int x=ceilf(xs[j-1]);x<=xs[j];x++)put(x,y,c,alpha);
  }
 }
 int text(float x,float y,float sz,const string& str,int c,int style=0,float aspect=1,float alpha=1){
  auto f=font(style);FT_Set_Pixel_Sizes(f,max(1,int(sz*aspect+.5f)),max(1,int(sz+.5f)));
  for(size_t i=0;i<str.size();){
   unsigned code=(unsigned char)str[i++];if(code>=192){
    int n=code<224?1:code<240?2:3;code&=127>>(n+1);
    for(int j=0;j<n&&i<str.size();j++)code=(code<<6)|(str[i++]&63);
   }
   if(fx.slant||fx.bold||fx.jitter||fx.wear){
    if(FT_Load_Char(f,code,FT_LOAD_NO_BITMAP|FT_LOAD_NO_HINTING))continue;
    if(f->glyph->format==FT_GLYPH_FORMAT_OUTLINE){if(fx.bold)FT_Outline_Embolden(&f->glyph->outline,FT_Pos(fx.bold*sz*64));FT_Matrix m{0x10000,FT_Fixed(fx.slant*65536),0,0x10000};FT_Outline_Transform(&f->glyph->outline,&m);}
    if(FT_Render_Glyph(f->glyph,FT_RENDER_MODE_NORMAL))continue;
   }else if(FT_Load_Char(f,code,FT_LOAD_RENDER))continue;
   auto s=f->glyph;auto &b=s->bitmap;auto rn=[&](unsigned k){k=k*2654435761u^code*40503u^unsigned(i)*977u;k^=k>>15;k*=2246822519u;return float((k^k>>13)&65535)/65535.f;};
   float jx=fx.jitter*sz*(rn(1)-.5f),jy=fx.jitter*sz*(rn(2)-.5f),fade=1-fx.wear*rn(3);
   for(unsigned j=0;j<b.rows;j++)for(unsigned k=0;k<b.width;k++)put(int(x+jx)+s->bitmap_left+k,int(y+jy)-s->bitmap_top+j,c,fade*alpha*b.buffer[j*b.pitch+k]/255.f);
   x+=s->advance.x/64.f;
  }return int(x);
 }
 M material(float rough=.55,float metal=0,float emit=0,float glass=0,int type=6,int tint=0xffffff){
  u32 offset=atlas.size();atlas.insert(atlas.end(),pix.begin(),pix.end());
  return M(tint,rough,metal,emit,glass,type,float(offset&65535),float(offset>>16),w,h);
 }
};
M lettering(string s,int bg,int fg,int fontId=1,int size=48,float stretch=1,float rough=.6){
 static map<string,u32> cache;
 string key=s+"|"+to_string(bg)+"|"+to_string(fg)+"|"+to_string(fontId)+"|"+to_string(size)+"|"+to_string(stretch);
 if(cache.count(key)){M m(0);mats.pop_back();m.id=cache[key];return m;}
 Canvas c(1,1);int w=c.text(0,0,size,s,fg,fontId,stretch);
 Canvas b(w+size/6,int(size*1.2),bg);b.text(size/12,size*.92f,size,s,fg,fontId,stretch);M m=b.material(rough);cache[key]=m.id;return m;
}
void label(V o,V w,V h,string s,int bg,int fg,int f=1){rect(o,w,h,lettering(s,bg,fg,f));}
