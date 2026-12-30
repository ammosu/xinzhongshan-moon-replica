// build/render：依參數轉交給影片版（render_film，不含新路段）或走路版場景（render_walk，--walkscene）
#include <cstdio>
#include <cstring>
#include <string>
#include <unistd.h>
int main(int c,char**v){bool w=false;for(int i=1;i<c;i++)w|=!strcmp(v[i],"--walkscene");char b[4096];ssize_t n=readlink("/proc/self/exe",b,sizeof b-1);if(n<0)return 1;b[n]=0;std::string p=b;p=p.substr(0,p.rfind('/'))+(w?"/render_walk":"/render_film");execv(p.c_str(),v);perror(p.c_str());return 1;}
