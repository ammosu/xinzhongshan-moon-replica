 // 可磨邊整理：把建模登記的折線切成取樣點，逐點檢查上方淨空、離地高、旁邊有沒有可滑的地面，留下夠長的段落
 struct GRun{vector<V> p;vector<char> bad;int kind;};vector<GRun> gRaw;
 struct GLine{vector<V> p;vector<float> s;float L=0,h=0;int kind=0,id=0;V out{};bool on=true;   // out：水泥緣的外側（板子掛出去的那邊）；h：離滑行地面高
  V at(float q,V*t=nullptr)const{size_t i=0,n=p.size();while(i+2<n&&s[i+1]<q)i++;V d=p[i+1]-p[i];float l=max(1e-4f,s[i+1]-s[i]);if(t){V a=norm(d),b=i+2<n?norm(p[i+2]-p[i+1]):a,c=i?norm(p[i]-p[i-1]):a;float u=sat((q-s[i])/l);*t=norm(u<.5f?ler(norm(c+a),a,u*2):ler(a,norm(a+b),u*2-1));}return p[i]+d*((q-s[i])/l);}
  float nearS(float x,float z,float&d)const{d=1e9f;float o=0;for(size_t i=0;i+1<p.size();i++){float ax=p[i].x,az=p[i].z,bx=p[i+1].x-ax,bz=p[i+1].z-az,t=sat(((x-ax)*bx+(z-az)*bz)/max(1e-8f,bx*bx+bz*bz)),e=hypotf(ax+bx*t-x,az+bz*t-z);if(e<d){d=e;o=s[i]+(s[i+1]-s[i])*t;}}return o;}};
 vector<GLine> lines;vector<vector<int>> lgrid;int LW=int(X1-X0)+1,LH=int(Z1-Z0)+1;
 void grindSamples(){for(auto&g:grindRaw){GRun r;r.kind=g.kind;for(size_t i=0;i+1<g.p.size();i++){float l=len(g.p[i+1]-g.p[i]);int n=max(1,int(ceilf(l/.10f)));for(int k=0;k<n;k++)if(l>1e-4f)r.p.push_back(ler(g.p[i],g.p[i+1],k/float(n)));}r.p.push_back(g.p.back());r.bad.assign(r.p.size(),0);if(r.p.size()<12)continue;int id=gRaw.size();
   for(size_t i=0;i<r.p.size();i++){int k=at(r.p[i].x,r.p[i].z);if(k<0){r.bad[i]=1;continue;}for(int y=-1;y<2;y++)for(int x=-1;x<2;x++){int m=k+y*nx+x;if(m<0||m>=nx*nz)continue;lSmp.push_back({lHead[m],id,int(i),r.p[i].y});lHead[m]=int(lSmp.size())-1;}}gRaw.push_back(move(r));}}
 // 某側 .3–.6 公尺內可站的地面離這一點多低；沒有就回傳負值
 float sideDrop(V q,V s)const{for(float d:{.30f,.40f,.50f,.62f,.75f,.88f}){float x=q.x+s.x*d,z=q.z+s.z*d;if(free(x,z))return q.y-g(x,z);}return -1;}
 void addLine(GLine l){l.s.assign(1,0);for(size_t i=1;i<l.p.size();i++)l.s.push_back(l.s.back()+len(l.p[i]-l.p[i-1]));l.L=l.s.back();l.id=lines.size();lines.push_back(l);auto&L=lines.back();set<int> c;for(auto&q:L.p)for(float a:{-.4f,.4f})for(float b:{-.4f,.4f}){int i=int(q.x+a-X0),j=int(q.z+b-Z0);if(i>=0&&j>=0&&i<LW&&j<LH)c.insert(j*LW+i);}for(int k:c)lgrid[k].push_back(L.id);}
 int gCount=0;
 void buildGrind(){lgrid.assign(size_t(LW)*LH,{});for(auto&r:gRaw){int n=r.p.size();vector<float> dl(n),dr(n);for(int i=0;i<n;i++){V t=r.p[min(n-1,i+2)]-r.p[max(0,i-2)];t.y=0;t=norm(t);V s{-t.z,0,t.x};dl[i]=sideDrop(r.p[i],s);dr[i]=sideDrop(r.p[i],-s);float a=dl[i],b=dr[i],m=a>.12f&&b>.12f?min(a,b):max(a,b);if(m<.13f||m>1.06f)r.bad[i]=1;}
   for(int a=0;a<n;){while(a<n&&r.bad[a])a++;int b=a,gap=0,e=a;while(b<n){if(r.bad[b]){if(++gap>1)break;}else{gap=0;e=b;}if(b>a+3&&b+3<n){V u=r.p[b]-r.p[b-3],v=r.p[b+3]-r.p[b];u.y=v.y=0;if(dot(norm(u),norm(v))<.72f){e=b;b++;break;}}b++;}
    if(e-a>=11){GLine l;l.kind=r.kind;float L=0,R=0,h=9;int c=0;for(int i=a;i<=e;i++){l.p.push_back(r.p[i]);L+=dl[i]>.12f;R+=dr[i]>.12f;float x=dl[i],y=dr[i];float m=x>.12f&&y>.12f?min(x,y):max(x,y);h=min(h,m);c++;}l.h=h;{V t=norm(l.p.back()-l.p[0]);V s{-t.z,0,t.x};s=norm(s);if(r.kind!=GR_RAIL)l.out=L>c*.6f&&R>c*.6f?V{}:L>=R?s:-s;}
     // 每 0.2 公尺一點就夠；和已收的線幾乎重疊的不重收
     GLine k=l;k.p.clear();for(size_t i=0;i<l.p.size();i+=2)k.p.push_back(l.p[i]);if(l.p.size()%2==0)k.p.push_back(l.p.back());bool dup=false;V m=k.p[k.p.size()/2];for(auto&o:lines){float d;o.nearS(m.x,m.z,d);float d0,d1;o.nearS(k.p[0].x,k.p[0].z,d0);o.nearS(k.p.back().x,k.p.back().z,d1);if(d<.13f&&d0<.2f&&d1<.2f&&fabsf(o.p[o.p.size()/2].y-m.y)<.4f)dup=true;}if(!dup)addLine(k);}
    a=max(b,a+1);}}
  gRaw.clear();lSmp.clear();lSmp.shrink_to_fit();lHead.clear();lHead.shrink_to_fit();gCount=lines.size();}
 // 滑板的高低面：不高於 y 的最高可踩面（地面或矮物頂）
 float top(float x,float z,float y)const{float h=g(x,z);int k=at(x,z);if(k<0)return h;int t=T[k];if(t&&t<160&&!(block[k]&8)&&h+t*.01f<=y+.08f)return max(h,H[k]+t*.01f);return h;}
 // 空中或矮物上能不能待在這裡：擋住的東西都低於 y 才行
 bool freeAt(float x,float z,float y)const{int k=at(x,z);if(k<0)return false;if((block[k]&6)&&!(block[k]&1))return false;int t=TD[k];return !t||(t!=255&&H[k]+t*.01f<=y+.035f);}
 float soil(float x,float z)const{int k=at(x,z);return k>=0&&(block[k]&8)?H[k]+T[k]*.01f:g(x,z);}   // 花台裡用土面高
 bool grass(float x,float z)const{int k=at(x,z);return k>=0&&lawn[k];}
 bool tall(float x,float z)const{int k=at(x,z);return k>=0&&T[k]==255;}
 bool planter(float x,float z)const{int k=at(x,z);return k>=0&&(block[k]&8);}
