#pragma once
#include <zlib.h>
using Bytes=vector<unsigned char>;
void be(Bytes& v,u32 n){for(int i=24;i>=0;i-=8)v.push_back(n>>i);}
void chunk(Bytes& v,string type,const Bytes& data){
 be(v,data.size());size_t pos=v.size();v.insert(v.end(),type.begin(),type.end());v.insert(v.end(),data.begin(),data.end());be(v,crc32(0,v.data()+pos,v.size()-pos));
}
void png(const string& file,int w,int h,const u32* pix){
 Bytes out{137,80,78,71,13,10,26,10},hd;be(hd,w);be(hd,h);hd.insert(hd.end(),{8,2,0,0,0});chunk(out,"IHDR",hd);
 Bytes b(size_t(h)*(w*3+1));
 for(int y=0;y<h;y++){auto p=b.data()+size_t(y)*(w*3+1);*p++=1;u32 prev=0;for(int x=0;x<w;x++){u32 c=*pix++;for(int i=0;i<24;i+=8)*p++=(c>>i)-(prev>>i);prev=c;}}
 unsigned long sz=compressBound(b.size());Bytes z(sz);compress2(z.data(),&sz,b.data(),b.size(),1);z.resize(sz);chunk(out,"IDAT",z);chunk(out,"IEND",{});
 ofstream f(file,ios::binary);if(!f.write((char*)out.data(),out.size()))throw runtime_error("PNG write failed");
}
