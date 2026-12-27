// 逐车烘焙顶点遮蔽与 16 个相对太阳方位的自阴影，光源高度与校园阴影图一致。
#include <cmath>
#include <cstdint>
#include <algorithm>
#include <fstream>
#include <iostream>
#include <vector>
using namespace std;
constexpr int W=576;
struct P{float x,y,z;unsigned char rest[8];};
struct Sky{int16_t ao=0;uint16_t dir=0;};
struct V{float x,y,z;};
int main(){
 ifstream f("data/garage.bin",ios::binary);ofstream out("data/clearcoat20.bin",ios::binary);
 for(int m=0;m<20;m++){
  f.seekg(28,ios::cur);
  for(int part=0;part<2;part++){
   int n=0;f.read((char*)&n,4);if(n<=0||n%4)return 5;
   vector<P>b(n);f.read((char*)b.data(),20*n);if(!f)return 6;
   vector<Sky>shade(n);
   if(!part){
    vector<V>v(n);vector<float>z(W*W),occ(n,0);
    for(int l=0;l<48;l++){
     float a=(l%16+(l/16)*.41f)*6.28318531f/16,cs=cosf(a),sn=sinf(a),elev=l<16?.56f:l<32?.21f:1.096f,s=sinf(elev),c=cosf(elev);
     for(int j=0;j<n;j++){
      auto &q=b[j];float along=q.x*cs+q.y*sn,h=q.z-.79f;
      v[j]={(q.y*cs-q.x*sn)*86+W/2,(h*c-along*s)*86+W/2,h*s+along*c};
     }
     fill(z.begin(),z.end(),-20);
     auto tri=[&](V A,V B,V C){
      float a=B.x-A.x,b=B.y-A.y,c=C.x-A.x,d=C.y-A.y,det=a*d-b*c;
      if(fabsf(det)<.01f)return;
      int x0=max(0,int(ceilf(min({A.x,B.x,C.x})))),x1=min(W-1,int(max({A.x,B.x,C.x})));
      int y0=max(0,int(ceilf(min({A.y,B.y,C.y})))),y1=min(W-1,int(max({A.y,B.y,C.y})));
      for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
       float u=(d*(x-A.x)-c*(y-A.y))/det,t=(a*(y-A.y)-b*(x-A.x))/det;
       if(u<0||t<0||u+t>1)continue;
       float h=A.z+u*(B.z-A.z)+t*(C.z-A.z);auto &q=z[y*W+x];q=max(q,h);
      }
     };
     for(int j=0;j<n;j+=4){tri(v[j],v[j+1],v[j+2]);tri(v[j],v[j+2],v[j+3]);}
     for(int j=0;j<n;j++){
      V p=v[j];int x=clamp(int(.5f+p.x),0,W-1),y=clamp(int(.5f+p.y),0,W-1);
      float gap=z[y*W+x]-p.z;
      occ[j]+=clamp((gap-.013f)*18.f,0.f,1.f);
      if(l<16&&gap>.037f)shade[j].dir|=uint16_t(1u<<l);
     }
    }
    long long sum=0;for(int i=0;i<n;i++)sum+=shade[i].ao=round(24000*occ[i]/48);
    cout<<m<<" vertices "<<n<<" mean occlusion "<<sum/(24000.*n)<<endl;
   }
   out.write((char*)shade.data(),n*4);
  }
 }
 return !out;
}
