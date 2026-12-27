// 固定午后太阳的正交投影和天顶高度图，深度精度 2 毫米
#include <cstdio>
#include <cstdint>
#include <cmath>
#include <algorithm>
#include <vector>
#include <string>
#include <cstring>
using namespace std;
struct V{float x,y,z;unsigned n,c;};
vector<unsigned char> leaves(2048*2048*4);
string file;
struct Mesh{int count;float bb[6];vector<V> v;vector<unsigned char> ao;};
vector<Mesh> all;
void bake(int n,float sx,float sy,string name,int pass=0){
 vector<unsigned short> d(n*n);
 for(auto&part:all){auto mesh=part.v;int count=part.count;
  for(auto&v:mesh){v.x=(v.x-64+sx*v.z+384)*n/768-.5;v.y=(v.y+sy*v.z+384)*n/768-.5;}
  for(int i=0;i<count;i+=3){
   V a=mesh[i],b=mesh[i+1],c=mesh[i+2];
   float x=b.x-a.x,y=b.y-a.y,s=c.x-a.x,t=c.y-a.y,det=x*t-y*s;
   if(fabs(det)<1e-5)continue;
   int x1=max(0,(int)ceil(min({a.x,b.x,c.x}))),x2=min(n-1,(int)max({a.x,b.x,c.x}));
   int y1=max(0,(int)ceil(min({a.y,b.y,c.y}))),y2=min(n-1,(int)max({a.y,b.y,c.y}));
   for(int v=y1;v<=y2;v++)for(int u=x1;u<=x2;u++){
    float i1=((u-a.x)*t-(v-a.y)*s)/det,i2=((v-a.y)*x-(u-a.x)*y)/det;
    if(i1>=-.000002&&i2>=-.000002&&i1+i2<=1.000002){
     int tag=(a.c>>24)-22;
     if(tag>=0&&tag<4){
      auto uv=[&](int shift){float u=int8_t(a.n>>shift),v=int8_t(b.n>>shift),w=int8_t(c.n>>shift);return clamp(int(512+4*(u+(v-u)*i1+(w-u)*i2)),0,1023);};
      if(leaves[4*((uv(8)+1024*(tag/2))*2048+uv(0)+1024*(tag%2))+3]<100)continue;
     }
     auto&z=d[v*n+u];z=max(z,(unsigned short)clamp(8192+512*(a.z+i1*(b.z-a.z)+i2*(c.z-a.z)),0.f,65535.f));
    }
   }
  }
 }
 if(pass){
  for(auto&part:all)for(int i=0;i<part.count;i++){
   auto&v=part.v[i];int x=int((v.x+320+sx*v.z)*n/768),y=int((v.y+384+sy*v.z)*n/768);
   if(x<0||x>=n||y<0||y>=n)continue;
   float h=(int(d[y*n+x])-8192)/512.f-v.z;
   if(h>.195)part.ao[i]+=h>8?2:h>3?3:4;
  }
 }else{
  FILE*f=fopen(name.c_str(),"wb");if(!f||fwrite(d.data(),2,d.size(),f)!=d.size()||fclose(f))throw "cannot write depth map";
 }
}
int main(int argc,char**argv){
 bool depthOnly=argc>1&&string(argv[argc-1])=="--depth-only";
 if(depthOnly)--argc;
 if(argc>2)return 1;
 string p="data/";if(argc>1){string a=argv[1];if(a=="--fly")p+="fly-";else if(a=="rush"||a=="turn"||a=="jet"||a=="pulse"||a=="mach"||a=="chain"||a=="orbit"||a=="plaza"||a=="dorm"||a=="hall"||a=="relay"||a=="comet"||a=="switch"||a=="lake"||a=="twin"||a=="glow"||a=="bolt"||a=="reef"||a=="tower"||a=="cargo"||a=="abyss"||a=="lantern")p+=a+"-";else return 1;}file=p+"campus.bin";
 FILE*f=fopen("data/twigs.bin","rb");if(!f)return 1;if(fread(leaves.data(),1,leaves.size(),f)!=leaves.size())return 3;fclose(f);
 f=fopen(file.c_str(),"rb");if(!f)return 2;int n;
 size_t total=0;
 while(fread(&n,4,1,f)){
  if(n<=0||n%3||n>12000000||(total+=size_t(n))>22500000)return 4;
  all.emplace_back();auto&m=all.back();m.count=n;
  if(fread(m.bb,4,6,f)!=6)return 4;
  m.v.resize(n);if(!depthOnly)m.ao.resize(n);
  if(fread(m.v.data(),20,n,f)!=size_t(n))return 4;
 }
 if(ferror(f)||!total)return 4;
 fclose(f);
 bake(8192,-1.29f,.94f,p+"sun.bin");bake(4096,0,0,p+"height.bin");
 if(depthOnly)return 0;
 for(int i=0;i<18;i++){
  float t=i*2.39996f,r=.25+2.5*i/18;
  bake(4096,r*cos(t),r*sin(t),"",1);
 }
 f=fopen(file.c_str(),"wb");if(!f)return 5;
 for(auto&m:all){
  for(int i=0;i<m.count;i++)m.v[i].n=(m.v[i].n&0x00ffffff)|(unsigned(m.ao[i])<<24);
  fwrite(&m.count,4,1,f);fwrite(m.bb,4,6,f);fwrite(m.v.data(),20,m.count,f);
 }if(ferror(f)||fclose(f))return 5;puts(file.c_str());
}
