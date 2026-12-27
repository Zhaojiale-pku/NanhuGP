#pragma once
// 车漆反射用赛道上的真实景物。缓存 12 个位置；未完成六面的纹理不会被车身读取。
namespace Probe32 {
constexpr int capacity=12,res=96;
struct Slot{int key=-1,faces=0;};
Slot entries[capacity];
int count=0,serial=-1,skyCode=-1,homeCell=0,captured=0;
GLuint images=0;
PFNGLCOPYTEXSUBIMAGE3DPROC copyFace=nullptr;
void init(){
 copyFace=reinterpret_cast<PFNGLCOPYTEXSUBIMAGE3DPROC>(Guard31::procedure("glCopyTexSubImage3D"));
 if(!copyFace)Guard31::graphics("驱动无法复制反射面。");
 glGenTextures(1,&images);glActiveTexture(GL_TEXTURE9);glBindTexture(GL_TEXTURE_CUBE_MAP_ARRAY,images);
 glTexImage3D(GL_TEXTURE_CUBE_MAP_ARRAY,0,GL_RGB8,res,res,capacity*6,0,GL_RGB,GL_UNSIGNED_BYTE,nullptr);
 for(int t:{GL_TEXTURE_WRAP_S,GL_TEXTURE_WRAP_T,GL_TEXTURE_WRAP_R})glTexParameteri(GL_TEXTURE_CUBE_MAP_ARRAY,t,GL_CLAMP_TO_EDGE);
 glTexParameteri(GL_TEXTURE_CUBE_MAP_ARRAY,GL_TEXTURE_MIN_FILTER,GL_LINEAR_MIPMAP_LINEAR);
 glTexParameteri(GL_TEXTURE_CUBE_MAP_ARRAY,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
 glEnable(GL_TEXTURE_CUBE_MAP_SEAMLESS);glGenerateMipmap(GL_TEXTURE_CUBE_MAP_ARRAY);
 stageProbe33=images;glActiveTexture(GL_TEXTURE0);
}
int cyclic(int k){return (k%count+count)%count;}
int distance(int a,int b){int r=abs(a-b);return min(r,count-r);}
int findKey(int k){
 for(int i=0;i<capacity;i++)if(entries[i].key==k)return i;
 return -1;
}
int reserve(int k){
 int i=findKey(k);if(i>=0)return i;
 int far=-1;
 for(int j=0;j<capacity;j++){
  int d=entries[j].key<0?count:distance(homeCell,entries[j].key);if(d>far){far=d;i=j;}
 }
 entries[i]={k,0};return i;
}
void render(int id){
 auto& a=entries[id];
 const V f[]={{1,0,0},{-1,0,0},{0,1,0},{0,-1,0},{0,0,1},{0,0,-1}};
 const V z[]={{0,-1,0},{0,-1,0},{0,0,1},{0,0,-1},{0,-1,0},{0,-1,0}};
 int j=a.faces;
 auto q=road(a.key*float(N)/count);eye=q.pos(0,1.31f);aim=eye+f[j];upwards=z[j];
 look(90.f);
 glActiveTexture(GL_TEXTURE9);glBindTexture(GL_TEXTURE_CUBE_MAP_ARRAY,images);
 copyFace(GL_TEXTURE_CUBE_MAP_ARRAY,0,0,0,6*id+j,0,0,res,res);
 if(++a.faces==6)glGenerateMipmap(GL_TEXTURE_CUBE_MAP_ARRAY);
 glActiveTexture(GL_TEXTURE0);captured++;
}
void update(){
 if(!images)init();
 glActiveTexture(GL_TEXTURE11);glBindTexture(GL_TEXTURE_2D,Venues32::GPU::shadow);
 glActiveTexture(GL_TEXTURE0);
 int code=activeHour()+8*(activeSky()+8*activeSeason());
 if(serial!=int(sceneSerial32)||skyCode!=code){
  serial=int(sceneSerial32);skyCode=code;
  count=max(16,(N+22)/23);
  for(auto& a:entries)a={};
 }
 int oldW=W,oldH=H;V oldEye=eye,oldAim=aim,oldUp=upwards;
 float cell=localS(me.s)*count/N;
 homeCell=cyclic(int(floor(cell+.5f)));
 if(W<res||H<res)return;
 int direction=me.v<-.2f?-1:1;
 baking=true;W=H=res;
 bool valid=false;
 for(auto&slot:entries)if(slot.faces==6&&distance(homeCell,slot.key)<=2)valid=true;
 int budget=valid?1:6;
 for(int offset:{0,1,-1,2,3,-2,4,-3}){
  int k=cyclic(homeCell+direction*offset),id=reserve(k);
  while(entries[id].faces<6&&budget>0){render(id);budget--;}
  if(!budget)break;
 }
 W=oldW;H=oldH;eye=oldEye;aim=oldAim;upwards=oldUp;baking=false;
}
void zone(float s){
 if(count<1){glUniform3f(uni("zone"),0,0,0);return;}
 float f=localS(s)*count/N;int n=int(floorf(f)),a=-1,b=-1,minDistance=100000,nearIndex=0;
 for(int i=0;i<capacity;i++)if(entries[i].faces==6){
  int k=entries[i].key,d=distance(cyclic(n),k);
  if(k==cyclic(n))a=i;if(k==cyclic(n+1))b=i;
  if(d<minDistance){minDistance=d;nearIndex=i;}
 }
 if(a==-1)a=b<0?nearIndex:b;if(b==-1)b=a;
 float w=f-floorf(f);glUniform3f(uni("zone"),a,b,w*w*(3.f-2.f*w));
}
}
