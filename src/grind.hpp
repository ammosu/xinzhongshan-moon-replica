#pragma once
// 可磨邊：扶手、牆頂、花台緣、台階緣在建模時用同一組座標登記，場景一改就跟著變。只有滑板版使用
struct GrindRaw{vector<V> p;int kind;};   // kind：0 金屬扶手、1 水泥緣（窄牆頂中線或寬牆外緣）、2 台階緣、3 道具
vector<GrindRaw> grindRaw;
enum{GR_RAIL,GR_LEDGE,GR_STEP,GR_PROP};
// world＝座標已經是世界座標（花台、南段欄杆）；否則套目前的局部框
void grindAdd(vector<V> p,int kind,bool world=false){if(!WALK||cur!=0||p.size()<2)return;if(!world)for(auto&q:p)q=frame(q);grindRaw.push_back({move(p),kind});}
