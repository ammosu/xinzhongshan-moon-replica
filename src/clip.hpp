#pragma once
// 輸入腳本：給逐格圖與示範錄影用。事件寫成「秒+鍵」「秒-鍵」，鍵：w s a d q e g、_ 為空白鍵
struct Script{struct E{float t;char k;bool dn;};vector<E> e;void parse(const string&s){stringstream q(s);string w;while(q>>w){size_t p=w.find_first_of("+-",1);if(p==string::npos||p+1>=w.size())continue;e.push_back({stof(w.substr(0,p)),w[p+1],w[p]=='+'});}}
 In at(float t)const{bool k[128]{};for(auto&q:e)if(q.t<=t)k[int(q.k)&127]=q.dn;In i;i.push=k['w'];i.brake=k['s'];i.steer=float(k['d'])-float(k['a']);i.jump=k['_'];i.q=k['q'];i.e=k['e'];i.grab=k['g'];i.up=float(k['u'])-float(k['n']);return i;}};
// 一條可磨邊的標準進場：從 st 出發，離起跳點 lead 公尺時放開空白鍵
struct GPlan{V st{},q{},f{};float yaw=0,ch=.4f,lead=1.7f;int id=-1;float spin=0;char mod=0;bool popd=false,on=false;   // spin：騰空時先轉幾度（90＝板身橫著磨）；mod：s 5-0、w Nosegrind
 In drive(const Ride&R){In i;float d=dot(V{R.p.x-q.x,0,R.p.z-q.z},f);for(auto&e:R.evs)popd|=e.t==EV_POP;if(R.mode==GRIND)on=true;i.jump=d>-lead-R.v*ch&&d<-lead&&!on&&!popd;if(R.mode==AIR&&popd&&spin!=0&&fabsf(R.byaw)<fabsf(spin)-16)i.steer=spin>0?1:-1;if(R.mode==AIR&&mod=='s')i.brake=true;if(R.mode==AIR&&mod=='w')i.push=true,i.up=1;if(R.mode==GRIND||R.man)i.steer=clamp(-(R.bal*2.6f+R.balV*.9f),-1.f,1.f);return i;}};
