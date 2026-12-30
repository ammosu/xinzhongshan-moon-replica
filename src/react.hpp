#pragma once
// 被撞到或擦過會動的街道小物（走路版的場景在建模時登記）。原本就在影片裡的東西，做成單獨一件實例；影片版沒有這個檔
struct React{int inst;int kind;float r,h;};   // kind：0 圓球燈、1 立牌、2 充氣娃娃；r 碰得到的半徑、h 高
vector<React> reacts;
template<class Fn>void reactPart(F base,int kind,float r,float h,Fn f){int p=newPart();size_t s0=signRecs.size();{Into i(p);World l(F{});f();}for(size_t k=s0;k<signRecs.size();k++)for(auto&q:signRecs[k].p)q=base(q);insts.push_back({base,p,0});reacts.push_back({int(insts.size())-1,kind,r,h});}
// 圓球燈：三種桿子歪法共用，逐顆縮放高度
void swayBall(V o,float h,u32 seed){static int pt[3]{-1,-1,-1};int k=seed%3;if(pt[k]<0){pt[k]=newPart();Into i(pt[k]);World l(F{});whiteBall({0,0,0},.56f,9100+k*7);}Seed sd(seed);float a=rnd(0,TAU),s=h/.56f,c=cosf(a),n=sinf(a);insts.push_back({F{o,V{c,0,n},Y*s,V{-n,0,c}},pt[k],0});reacts.push_back({int(insts.size())-1,0,.05f,h});}
// 落葉零件與路上的落葉位置（滑過時帶起）
