#pragma once
// 第一人称左、右手共用一套索引蒙皮。手指在轮圈局部刚性跟随，前臂沿腕肘之间的
// 弧线分段变形。没有独立插值或滞后，姿态始终来自驱动方向盘的同一角度。
namespace Gloves32 {
struct Sample {
 V p,n;short ao;unsigned char section,palette,rgba[4];
};
struct Vertex {
 V p,n;short ao,pad;unsigned char rgba[4];
};
static_assert(sizeof(V)==12&&sizeof(Sample)==32&&sizeof(Vertex)==32);
struct Basis {
 V center,r,f,t;
 V vector(V a)const{return r*a.x+f*a.y+t*a.z;}
 V point(V a)const{return center+vector(a);}
};
struct Rig {
 static constexpr int count=122;
 Basis section[count];
};
inline V shoulder(int model,int side){
 static constexpr V eye[]={{-.336f,-.377f,1.057f},{-.357f,-.383f,1.147f},
  {-.336f,-.307f,1.180f},{-.333f,-.220f,.959f},{-.358f,-.296f,1.352f},{0,-.218f,.874f}};
 return eye[model]+V{.177f*side,-.026f,-.214f};
}
inline Rig pose(int model,int side,float angle){
 static constexpr V hubs[]={{-.336f,.092f,.716f},{-.357f,.109f,.802f},{-.336f,.178f,.814f},
  {-.333f,.262f,.637f},{-.358f,.203f,1.f},{0,.265f,.562f}};
 static constexpr float radius[]={.165f,.171f,.184f,.152f,.178f,.143f};
 const V X{1,0,0},U=V{0,model==2||model==4?.287f:.213f,1.f}.unit(),D=U.cross(X);
 const float k=float(side);
 const float toe=model==5?.025f:.087f;
 const float az=toe+k*angle;
 const V R=X*(k*cosf(az))+U*sinf(az),T=U*cosf(az)-X*(k*sinf(az));
 Rig rig;
 rig.section[0]={hubs[model]+R*(model==5?.140f:radius[model]),R,D,T};
 const V wrist=rig.section[0].point({.024f,-.084f,-.032f});
 const V root=shoulder(model,side),line=wrist-root,n=line.unit();
 const float length=max(.01f,line.len()),upper=.318f,fore=.262f;
 const float stretch=max(1.f,length/(upper+fore-.002f));
 const float dist=(length*length+(upper*upper-fore*fore)*stretch*stretch)/(2.f*length);
 const float depth=sqrtf(max(.0005f,upper*upper*stretch*stretch-dist*dist));
 const float handHigh=sat((k*angle-.65f)/.98f);
 const V bend{(.28f+.47f*handHigh*handHigh)*k,.086f,-1.f};
 const V elbow=root+n*dist+(bend-n*bend.dot(n)).unit()*depth;
 const V arm=elbow-wrist;
 const V tangent=(D*(-1.f)-T*.58f+R*.068f).unit()*arm.len();
 for(int j=1;j<Rig::count;j++){
  float u=(j-7)*(1.f/96.f);
  float turn=sat(u/.73f);turn=turn*turn*(3-2*turn);
  const float a=az*(1.f-.72f*turn);
  const V across=X*(k*cosf(a))+U*sinf(a),up=U*cosf(a)-X*(k*sinf(a));
  float q=sat(1-u/.43f);
  const V off=(tangent-arm)*.71f;
  const V center=wrist+arm*u+off*(u*q*q);
  const V axis=(arm+off*(q*q-(u>0?2*u*q/.43f:0))).unit();
  // 最小旋转将握持坐标系送到前臂截面，避免双手越过十二点时发生朝向翻转。
  const V base=D*(-1.f),spin=base.cross(axis);
  const float d=1.f/max(.012f,1.f+base.dot(axis));
  auto carry=[&](V h){V first=spin.cross(h);return h+first+spin.cross(first)*d;};
  rig.section[j]={center,carry(across),axis*(-1.f),carry(up)};
 }
 return rig;
}
inline vector<Sample> base;
inline vector<unsigned> order;
inline vector<Vertex> dynamicMesh;
inline int current=-1;
inline float previous=12.f;
inline unsigned colour(int id,int variant){
 static constexpr unsigned accent[]={0xe7492e,0x3283d0,0xdbaf68,0xf8b22b,0xb87b53,0x18c9d2};
 static constexpr unsigned dark[]={0x73281f,0x143965,0x745234,0x784323,0x6f3926,0x134756};
 static constexpr unsigned seam[]={0xf9a178,0xa3c9e8,0xf2e1bc,0xffdc78,0xecd5bb,0xbbf3f5};
 return variant==1?accent[id]:variant==2?dark[id]:seam[id];
}
inline void skin(int id,float angle){
 bool repaint=current!=id;
 for(int k:{-1,1}){
  const Rig rig=pose(id,k,angle);
  Vertex* result=dynamicMesh.data()+(k>0?base.size():0);
  for(size_t j=0;j<base.size();++j){
   const Sample& src=base[j];Vertex& dst=result[j];const auto &f=rig.section[src.section];
   dst.p=f.point(src.p);dst.n=f.vector(src.n);
   if(repaint){
    dst.pad=0;dst.ao=src.ao;memcpy(dst.rgba,src.rgba,4);
    if(src.palette){unsigned c=colour(id,src.palette);dst.rgba[0]=c>>16;dst.rgba[1]=c>>8;dst.rgba[2]=c;}
   }
  }
 }
 current=id;previous=angle;
}
inline void unpack(const vector<unsigned char>& bytes){
 auto invalid=[](){throw runtime_error("车手手套资源损坏，需重新校验游戏文件。");};
 if(bytes.size()<16||memcmp(bytes.data(),"GL32",4))invalid();
 unsigned count=0,total=0,version=0;
 memcpy(&count,bytes.data()+4,4);memcpy(&total,bytes.data()+8,4);memcpy(&version,bytes.data()+12,4);
 if(version!=1||count<160||count>160000||total<90||total%3||total>1000000||
    bytes.size()!=16+sizeof(Sample)*size_t(count)+4*size_t(total))invalid();
 vector<Sample> input(count);vector<unsigned> ix(total*2);
 memcpy(input.data(),bytes.data()+16,count*sizeof(Sample));
 memcpy(ix.data(),bytes.data()+16+count*sizeof(Sample),4*total);
 for(const auto& v:input){
  const float len=v.n.dot(v.n);
  if(v.section>=Rig::count||v.ao<0||v.palette>3||v.rgba[3]<6||v.rgba[3]>17||
    !(v.p.dot(v.p)<.065f&&len>.91f&&len<1.09f))invalid();
 }
 for(size_t j=0;j<total;j+=3){
  for(int v=0;v<3;v++){
   if(ix[j+v]>=count)invalid();
   ix[total+j+v]=ix[j+v]+count;
  }
  swap(ix[j+1],ix[j+2]);
 }
 base.swap(input);order.swap(ix);dynamicMesh.resize(count*2ull);current=-1;previous=12.f;
}
#ifndef GLOVES32_GEOMETRY
inline GLuint vb=0,ib=0;
inline void init(){
 if(vb&&ib)return;
 auto data=readFile<unsigned char>("gloves32.bin");
 unpack(data);
 glGenBuffers(1,&vb);glGenBuffers(1,&ib);
 glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,ib);
 glBufferData(GL_ELEMENT_ARRAY_BUFFER,order.size()*sizeof(unsigned),order.data(),GL_STATIC_DRAW);
 glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,0);
 report<<"GLOVES32 "<<base.size()*2<<" vertices / "<<order.size()/3<<" triangles"<<endl;
}
inline void pointers(GLuint v,GLuint index,bool own){
 glBindBuffer(GL_ARRAY_BUFFER,v);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,index);
 glVertexPointer(3,GL_FLOAT,own?32:24,0);glNormalPointer(own?GL_FLOAT:GL_SHORT,own?32:24,(void*)12);
 glTexCoordPointer(2,GL_SHORT,own?32:24,own?(void*)24:(void*)18);
 glColorPointer(4,GL_UNSIGNED_BYTE,own?32:24,own?(void*)28:(void*)20);
}
// 在 drawCar 的车身局部矩阵内调用。仅驾驶舱、真人驾驶和玩家车辆启用。
inline void draw(int model,float angle,GLuint bodyBuffer,GLuint bodyIndices){
 if(!vb||!ib||model<0||model>=6||!isfinite(angle))return;
 angle=clamp(angle,-1.75f,1.75f);
 if(model!=current||fabsf(previous-angle)>.00003f){
  skin(model,angle);
  glBindBuffer(GL_ARRAY_BUFFER,vb);
  glBufferData(GL_ARRAY_BUFFER,dynamicMesh.size()*sizeof(Vertex),dynamicMesh.data(),GL_STREAM_DRAW);
 }
 pointers(vb,ib,true);
 glDrawElements(GL_TRIANGLES,(GLsizei)order.size(),GL_UNSIGNED_INT,nullptr);
 pointers(bodyBuffer,bodyIndices,false);
}
#endif
}
