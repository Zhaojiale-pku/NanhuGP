#pragma once
// 经典车与拉力车使用同一套索引网格、打印层及轮心。展厅复用一对离屏缓冲。
namespace Works102 {
struct Assembly{
 int id;Model shape;
 float x,z,r,reach;
};
constexpr Assembly build[]={
 {29,{.885f,2.175f,2.510f,1.415f,.325f,.203f,.214f}, .545f,.222f,.054f,.009f},
 {30,{.885f,2.170f,2.520f,1.405f,.323f,.211f,.214f},-.547f,.208f,.053f,-.006f},
 {31,{.930f,2.120f,2.224f,1.344f,.325f,.195f,.244f},-.607f,.202f,.052f,.003f},
 {32,{.885f,1.950f,2.48f,1.360f,.314f,.202f,.215f},-.523f,.211f,.047f,.007f},
 {16,{.997f,2.391f,2.662f,1.003f,.338f,.226f,.309f}, .411f,.244f,.049f,-.162f},
 { 9,{.910f,2.1435f,2.718f,1.140f,.323f,.216f,.235f},.066f,.174f,.047f,.036f},
 {15,{.9015f,2.082f,2.224f,1.345f,.315f,.192f,.225f},-.535f,.201f,.044f,.002f},
 { 7,{.8875f,2.1455f,2.272f,1.310f,.314f,.203f,.215f},-.504f,.203f,.049f,-.021f},
 { 2,{.8125f,2.1025f,2.400f,1.335f,.294f,.178f,.192f},-.479f,.201f,.042f,.002f},
 { 1,{.8925f,2.300f,2.665f,1.360f,.329f,.228f,.243f},-.530f,.218f,.061f,.014f},
 { 3,{.905f,2.260f,2.550f,1.275f,.323f,.217f,.235f},-.548f,.219f,.061f,-.033f},
 {18,{.885f,2.1825f,2.520f,1.390f,.322f,.216f,.235f},-.547f,.209f,.053f,-.006f}
};
Italia30 rig[models];
GLuint wrap[models]={};
const Assembly* info[models]={};
GLuint art(int i){
 string file="wrap-"+to_string(i)+".bin";
 auto runs=readFile<unsigned>(file);
 if(runs.size()<4||runs.size()%2||memcmp(runs.data(),"WRP1",4)||(runs[1]!=1024&&runs[1]!=2048))
  Guard31::invalid(file,"涂装头部无效");
 int side=int(runs[1]);vector<unsigned> rgba(size_t(side)*side);
 size_t pos=0;
 for(size_t k=2;k<runs.size();k+=2){
  unsigned n=runs[k],v=runs[k+1],a=v>>24;
  if(!n||n>rgba.size()-pos)Guard31::invalid(file,"涂装长度异常");
  if(a<255){
   unsigned c=a<<24;
   for(int j:{0,8,16})c|=((((v>>j)&255)*a+127)/255)<<j;
   v=c;
  }
  fill_n(rgba.data()+pos,n,v);pos+=n;
 }
 if(pos!=rgba.size())Guard31::invalid(file,"涂装未写完");
 GLuint t=tex(14,side,side,GL_RGBA,GL_UNSIGNED_BYTE,GL_RGBA8,rgba.data(),true);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
 Guard31::anisotropy(8.f);
 return t;
}
void load(){
 for(const auto& m:build){
  int id=m.id;info[id]=&m;fleet[id]=m.shape;
  rig[id].init("works-"+to_string(id)+".bin");
  wrap[id]=art(id);
  Guard31::glCheck("车组 "+to_string(id+1));
 }
 glActiveTexture(GL_TEXTURE14);glBindTexture(GL_TEXTURE_2D,0);glActiveTexture(GL_TEXTURE0);
}
void draw(const Driver& d,bool studio){
 GLint prior=0;glActiveTexture(GL_TEXTURE14);glGetIntegerv(GL_TEXTURE_BINDING_2D,&prior);
 glBindTexture(GL_TEXTURE_2D,wrap[d.id]);glActiveTexture(GL_TEXTURE0);
 glUniform1i(uni("worksStock102"),d.color==cars[d.id].paint);
 glUniform1i(uni("prototype21"),0);
 rig[d.id].drawCar(d,studio);
 glActiveTexture(GL_TEXTURE14);glBindTexture(GL_TEXTURE_2D,prior);glActiveTexture(GL_TEXTURE0);
}
}
