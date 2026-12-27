// 地下水族长廊、分层天桥和机腹通道。动态模型与物理共用同一份里程。
namespace Stunt {
using namespace Cinema;
void begin(int place){
 compile();glActiveTexture(GL_TEXTURE0);glUseProgram(shader);
 glUniform3f(field("lens"),eye.x,eye.y,eye.z);
 glUniform1i(field("pass"),0);glUniform1i(field("place"),place);glUniform1f(field("tick"),elapsed);
}
void quad(V a,V b,V c,V d,int col,int mat=0){
 V n=(b-a).cross(c-a).unit();if(n.dot(eye-a)<0)n=n*(-1);
 glBegin(GL_QUADS);Cinema::paint(col,mat);glNormal3f(n.x,n.y,n.z);vertex(a);vertex(b);vertex(c);vertex(d);glEnd();
}
#include "ocean21.h"
void tower(float s){
 if(s>680)return;
 begin(3);
 // 保留本车和同屏对手的分层下行桥；同一高度重合时只绘制一次。
 bool lane[3]={};lane[me.deck]=true;
 for(int j=1;j<num;j++)if(grid[j].deck<me.deck&&localS(grid[j].s)>218&&localS(grid[j].s)<540)lane[grid[j].deck]=true;
 for(int k=0;k<3;k++)if(lane[k]){
  int tint=k==0?0x32dcfc:k==1?0xffb233:0xff5184;
  for(int i=420;i<540;i++){
   auto p=[&](int m,float side,float z=0){return road(m).pos(side,z+floorHeight(m,k));};
   quad(p(i,-7.2),p(i,7.2),p(i+1,7.2),p(i+1,-7.2),i%9?0x414651:0x49505a);
   for(float d:{1.f,-1.f}){
    quad(p(i,d*7),p(i,d*7,.82f),p(i+1,d*7,.82f),p(i+1,d*7),0x344253);
    quad(p(i,d*7,.82f),p(i,d*7.16f,.82f),p(i+1,d*7.16f,.82f),p(i+1,d*7,.82f),tint,1);
    quad(p(i,d*6.1f,.02f),p(i,d*6.31f,.02f),p(i+1,d*6.31f,.02f),p(i+1,d*6.1f,.02f),tint,1);
   }
  }
 }
}

float offset(float s){
 // 跑道等候，滑跑合流，爬升巡航，最后让车超出前舱。
 if(s<116)return 177-s;
 if(s<160)return mix(61.f,38.f,(s-116)/44);
 if(s<307)return mix(38.f,3.f,eased((s-160)/147));
 if(s<405)return 3-6*(s-307)/98;
 if(s<579)return mix(-3.f,-47.f,eased((s-405)/174));
 return 532-s;
}
float crane(float s){return s>234&&s<445?1.f:0.f;}
void craneView(float s,V target){
 if(!crane(s))return;
 float u=eased((s-234)/211);
 float pitch=atanf(road(s).slope);
 V mid=road(s).p+V{offset(s),0,offset(s)*tanf(pitch)};
 // 飞行时平稳绕过左翼，保持地平线稳定。
 float phi=2.64f-2.05f*u;
 eye=mid+V{cosf(phi)*105.f,sinf(phi)*106.f,27.f+sin(u*PI)*18.f+28.f*(1-u)};
 aim=mid+V{-1,0,4.85f};
}
struct Airframe{
 GLuint mesh=0;int count[3],first[3];
 void init(string path="freighter.bin"){
  auto data=readFile<char>(path);
  size_t pos=0,bytes=0;
  for(int i=0;i<3;i++){
   if(pos+4>data.size())throw runtime_error("plane header");
   memcpy(&count[i],data.data()+pos,4);pos+=4;
   size_t size=20ull*count[i];if(pos+size>data.size())throw runtime_error("plane mesh");
   memmove(data.data()+bytes,data.data()+pos,size);
   first[i]=bytes/20;pos+=size;bytes+=size;
  }
  glGenBuffers(1,&mesh);glBindBuffer(GL_ARRAY_BUFFER,mesh);glBufferData(GL_ARRAY_BUFFER,bytes,data.data(),GL_STATIC_DRAW);glBindBuffer(GL_ARRAY_BUFFER,0);
 }
 void draw(float open,float gear){
  if(!mesh)init();
  glBindBuffer(GL_ARRAY_BUFFER,mesh);glVertexPointer(3,GL_FLOAT,20,0);glNormalPointer(GL_BYTE,20,(void*)12);glColorPointer(4,GL_UNSIGNED_BYTE,20,(void*)16);
  glEnableClientState(GL_VERTEX_ARRAY);glEnableClientState(GL_NORMAL_ARRAY);glEnableClientState(GL_COLOR_ARRAY);
  glDrawArrays(GL_QUADS,first[0],count[0]);
  glPushMatrix();glTranslatef(39,0,10.14f);glRotatef(-87*open,0,1,0);glTranslatef(-39,0,-10.14f);
  glDrawArrays(GL_QUADS,first[1],count[1]);glPopMatrix();
  if(gear>.01f){
   glPushMatrix();glTranslatef(0,0,(1-gear)*6.42f);glDrawArrays(GL_QUADS,first[2],count[2]);glPopMatrix();
  }
  glDisableClientState(GL_VERTEX_ARRAY);glDisableClientState(GL_NORMAL_ARRAY);glDisableClientState(GL_COLOR_ARRAY);glBindBuffer(GL_ARRAY_BUFFER,0);
 }
}freighter,plateau22;
void cargo(float s){
 if(s>830&&s<N-124)return;
 if(s>N-124)s-=N;
 glUseProgram(program);mode(0);
 float ref=clamp(s,116.f,579.f),delta=offset(ref),theta=atanf(road(ref).slope);
 V root=road(ref).p+V{delta,0,delta*tanf(theta)};
 push(root,0,0,-theta/D);
 freighter.draw(eased((s-445)/53),1-eased((s-167)/53)*eased((564-s)/66));
 pop();
}
void drawStage(){
 if(chapter||course<19)return;
 float s=localS(me.s);
 if(course==19||course==22)reef(s);else if(course==20)tower(s);else if(course==21)cargo(s);
 glUseProgram(program);
}
}
