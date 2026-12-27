#pragma once
// 座标空间始终落在 1600 × 900 内，超宽屏只扩展外层背景。
#include <unordered_map>
namespace Ink31 {
constexpr int dark=0x080e15,night=0x101b25,cloud=0xf4f7fa,quiet=0xa9bac5,edge=0x485663;
constexpr int sun=0xffbe52,hot=0xff542e,mint=0x50e6d3,ice=0xade7fc,rose=0xff7066,paper=0xfff4dc;
constexpr int text=0,bold=1,number=2,fast=3,regular=5;
GLuint page=0;
struct Letter{unsigned short x,y,w,h,em;short left,top;float step;};
unordered_map<uint32_t,Letter> font;
int missing=0;
float rangeX=800,rangeY=450;
void init(){
 auto raw=readFile<unsigned char>("ink33.bin");
 uint32_t count=0;
 if(raw.size()<8||memcmp(raw.data(),"UI31",4))throw runtime_error("data/ink33.bin header");
 memcpy(&count,raw.data()+4,4);
 if(count>30000||raw.size()!=8+count*26ull+4096*4096)throw runtime_error("data/ink33.bin length");
 font.reserve(count);
 for(unsigned i=0;i<count;++i){
  auto v=raw.data()+8+i*26;uint32_t face,ch;Letter a{};
  memcpy(&face,v,4);memcpy(&ch,v+4,4);memcpy(&a.x,v+8,14);memcpy(&a.step,v+22,4);
  if(face>5||!a.em||a.x+a.w>4096||a.y+a.h>4096)throw runtime_error("data/ink33.bin glyph");
  font.emplace(ch+face*65536,a);
 }
 glActiveTexture(GL_TEXTURE0);
 glGenTextures(1,&page);glBindTexture(GL_TEXTURE_2D,page);
 glTexImage2D(GL_TEXTURE_2D,0,GL_ALPHA8,4096,4096,0,GL_ALPHA,GL_UNSIGNED_BYTE,raw.data()+8+count*26);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR_MIPMAP_LINEAR);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
 glGenerateMipmap(GL_TEXTURE_2D);glBindTexture(GL_TEXTURE_2D,0);
}
void begin(){
 glActiveTexture(GL_TEXTURE0);glUseProgram(0);glViewport(0,0,W,H);
 glDisable(GL_DEPTH_TEST);glDisable(GL_CULL_FACE);glDisable(GL_TEXTURE_2D);
 glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
 rangeX=max(800.f,450.f*W/H);rangeY=max(450.f,800.f*H/W);
 glMatrixMode(GL_PROJECTION);glLoadIdentity();glOrtho(800-rangeX,800+rangeX,450+rangeY,450-rangeY,-1,1);
 glMatrixMode(GL_MODELVIEW);glLoadIdentity();
}
void end(){glDisable(GL_TEXTURE_2D);glDisable(GL_BLEND);}
void box(float x,float y,float w,float h,int k,float a=1,float lean=0){
 if(w<=0||h<=0||a<=0)return;
 color(k,sat(a));glBegin(GL_QUADS);glVertex2f(x+lean,y);glVertex2f(x+w+lean,y);glVertex2f(x+w,y+h);glVertex2f(x,y+h);glEnd();
}
void wash(int k,float a){box(800-rangeX,450-rangeY,2*rangeX,2*rangeY,k,a);}
void grad(float x,float y,float w,float h,int k,float a,float b,bool vertical=false){
 glBegin(GL_QUADS);color(k,sat(a));glVertex2f(x,y);color(k,sat(vertical?a:b));glVertex2f(x+w,y);
 color(k,sat(b));glVertex2f(x+w,y+h);color(k,sat(vertical?b:a));glVertex2f(x,y+h);glEnd();
}
void stroke(float x,float y,float w,float h,int k,float a=1,float e=1.5){
 box(x,y,w,e,k,a);box(x,y+h-e,w,e,k,a);box(x,y+e,e,h-2*e,k,a);box(x+w-e,y+e,e,h-2*e,k,a);
}
void seg(float x,float y,float u,float v,float thick,int k,float alpha=1){
 float l=max(.01f,hypotf(x-u,y-v));float a=(v-y)*thick*.5f/l,b=(u-x)*thick*.5f/l;
 color(k,sat(alpha));glBegin(GL_QUADS);glVertex2f(x-a,y+b);glVertex2f(x+a,y-b);glVertex2f(u+a,v-b);glVertex2f(u-a,v+b);glEnd();
}
void disk(float x,float y,float r,int k,float a=1){
 color(k,sat(a));glBegin(GL_TRIANGLE_FAN);glVertex2f(x,y);
 for(int i=0;i<=32;i++)glVertex2f(x+r*cosf(i*PI/16),y+r*sinf(i*PI/16));glEnd();
}
void stepArrow(float x,float y,int side,float sz,int tone,float a=1){
 seg(x-.29f*sz*side,y-.5f*sz,x+.24f*sz*side,y,.16f*sz,tone,a);
 seg(x+.24f*sz*side,y,x-.29f*sz*side,y+.5f*sz,.16f*sz,tone,a);
}
inline unsigned next(const unsigned char*& b){
 unsigned c=*b++;if(c<128)return c;
 int n=c>=240?3:c>=224?2:1;c&=(1<<(6-n))-1;
 while(n--){if((*b&192)!=128)return '?';c=(c<<6)|(*b++&63);}
 return c;
}
float compose(const string&s,float x,float y,float h,int style,float space,bool show,float lean=0){
 if(s.empty())return 0;
 const unsigned char* b=(const unsigned char*)s.c_str();float origin=x;
 while(*b){
  unsigned c=next(b);
  bool cn=c>255;int f=cn?(style==regular?5:4):(style==regular?0:style);
  auto i=font.find(f*65536+c);
  if(i==font.end()){
   i=font.find('?');if(i==font.end())return 0;
   if(show&&missing++<12)report<<"missing glyph "<<c<<endl;
  }
  auto &g=i->second;float size=h*(cn?1.055f:style==3||style==2?1.38f:1.335f)/g.em;
  if(show){
   float y0=y+h*(cn?.888f:.971f)+g.top*size,y1=y0+g.h*size,x0=x+g.left*size,x1=x0+g.w*size;
   float l0=(y+h-y0)*lean,l1=(y+h-y1)*lean;
   glTexCoord2f(g.x/4096.f,g.y/4096.f);glVertex2f(x0+l0,y0);
   glTexCoord2f((g.x+g.w)/4096.f,g.y/4096.f);glVertex2f(x1+l0,y0);
   glTexCoord2f((g.x+g.w)/4096.f,(g.y+g.h)/4096.f);glVertex2f(x1+l1,y1);
   glTexCoord2f(g.x/4096.f,(g.y+g.h)/4096.f);glVertex2f(x0+l1,y1);
  }
  x+=g.step*size+space;
 }
 return x-origin-space;
}
float measure(const string&s,float h,int style=text,float space=0){return compose(s,0,0,h,style,space,false);}
void say(const string&s,float x,float y,float h,int rgb=cloud,int style=text,float anchor=0,float alpha=1,float spacing=0,float maxW=0,float lean=0){
 if(h<=0||alpha<=0||s.empty())return;
 float w=anchor||maxW?measure(s,h,style,spacing):0;
 if(maxW>0&&w>maxW){float sc=maxW/w;y+=h*(1-sc)*.5f;h*=sc;spacing*=sc;w=maxW;}
 glEnable(GL_TEXTURE_2D);glBindTexture(GL_TEXTURE_2D,page);color(rgb,sat(alpha));
 glBegin(GL_QUADS);compose(s,x-w*anchor,y,h,style,spacing,true,lean);glEnd();glDisable(GL_TEXTURE_2D);
}
string fmt(double v,int n=2){char b[72];snprintf(b,sizeof(b),"%.*f",n,v);return b;}
string two(int n){return (n<10?"0":"")+to_string(n);}
void mark(float x,float y,float s,int tone=hot){
 // 两条起伏山脊交成向前的箭头。
 auto part=[&](float a,float b,float c,float d,float e,float f,float g,float h,int k){
  color(k);glBegin(GL_QUADS);glVertex2f(x+a*s,y+b*s);glVertex2f(x+c*s,y+d*s);glVertex2f(x+e*s,y+f*s);glVertex2f(x+g*s,y+h*s);glEnd();};
 part(0,1,.54,0,.96,0,.41,1,tone);
 part(.54,1,.97,.21,1.22,.57,1.02,1,tone);
 part(1.10,1,1.65,0,2.08,0,1.52,1,cloud);
}
void brand(float x,float y,float h=29){
 mark(x,y,h);say("南湖飞车",x+h*2.45f,y-.06f*h,h,cloud,bold,0,1,1,0,.17f);
 box(x+h*7.08f,y+1,1,h-2,cloud,.28f);
 say("NANHU GP",x+h*7.63f,y+h*.19f,h*.59f,cloud,bold,0,.94f,1.32f,h*4.23f,.12f);
}
bool over(float x,float y,float w,float h){return pointerX>=x&&pointerY>=y&&pointerX<x+w&&pointerY<y+h;}
void key(string s,float x,float y,float w=39,float h=29,int k=cloud,int base=dark){
 box(x,y,w,h,k,.96f);say(s,x+w*.5f,y+h*.217f,h*.53f,base,text,.5,1,.16f,w-7);
}
void startup(float value,string task){
 begin();wash(dark,1);grad(0,0,1600,900,0x283949,.4f,0,true);
 mark(716,349,81);say("南湖飞车",797,468,57,cloud,bold,.5,1,2,0,.19);
 say("NANHU GP",800,554,16,quiet,bold,.5,1,5);
 box(80,799,1440,2,edge);box(80,798,1440*value,4,hot);
 say(task,80,828,17,cloud,regular);say(two(int(value*100))+" %",1520,824,22,sun,number,1);
 end();SwapBuffers(dc);
}
}
