#pragma once
// 后视镜只重新渲染一次后方视野，三片镜面各取能看到的部分。导航以实际赛道几何为准。
namespace Mirror32 {
GLuint rear=0,nav=0;
int serial=-1,lastSession=-1,bw=0,bh=0,lastCar=-1;
float centerX=0,centerY=0,scale=1,lastFrame=-10,oldYaw=0;
constexpr int nw=512,nh=256;
V chart(V p){return {(p.x-centerX)*scale+.5f*nw,(p.y-centerY)*scale+.5f*nh,0};}
void surface(GLuint &name,int unit,int w,int h,const unsigned char *bytes=nullptr){
 if(!name)glGenTextures(1,&name);
 glActiveTexture(GL_TEXTURE0+unit);glBindTexture(GL_TEXTURE_2D,name);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
 glTexImage2D(GL_TEXTURE_2D,0,GL_RGB8,w,h,0,GL_RGB,GL_UNSIGNED_BYTE,bytes);
 glActiveTexture(GL_TEXTURE0);
}
void paintMap(){
 float x1=1e6f,y1=1e6f,x2=-1e6f,y2=-1e6f;
 for(int i=0;i<N;i++){
  V p=road(i).p;
  x1=min(x1,p.x);x2=max(x2,p.x);y1=min(y1,p.y);y2=max(y2,p.y);
 }
 centerX=(x1+x2)*.5f;centerY=(y1+y2)*.5f;
 scale=min((nw-61)/max(1.f,x2-x1),(nh-46)/max(1.f,y2-y1));
 vector<unsigned char> pixels(nw*nh*3);
 auto mark=[&](int x,int y,int value){
  if(x<0||y<0||x>=nw||y>=nh)return;auto p=&pixels[(y*nw+x)*3];*p++=value>>16;*p++=value>>8;*p=value;
 };
 for(int y=0;y<nh;y++)for(int x=0;x<nw;x++){
  int k=((x+13)%47==0||(y+21)%47==0)?0x1e3640:0x091c23;
  if(y<5||y>nh-7)k=0x132a36;
  mark(x,y,k);
 }
 auto disk=[&](V p,int r,int color){
  for(int x=-r;x<=r;x++)for(int y=-r;y<=r;y++)
   if(x*x+y*y<=r*r)mark(int(p.x+x+.5f),int(p.y+y+.5f),color);
 };
 for(int r:{10,5})for(int i=0;i<N;i++)
   disk(chart(road(i).p),r,r==5?0x9fefe3:0x224451);
 for(int j=0;j<4;j++)disk(chart(road(gates[j]).p),7,0x37bfb9);
 disk(chart(road(0).p),10,0xffdd72);
 surface(nav,14,nw,nh,pixels.data());
 serial=int(sceneSerial32);
}
void update(){
 if(cam!=3||!isGT(pick)||chapter||sortie||eraPage||backwards()||archivePlay||phase==Menu||parade23.on()||W<224||H<128){lastFrame=-10;return;}
 V oldEye=eye,oldAim=aim,oldUp=upwards,oldView=view;
 int ow=W,oh=H;
 bool newWorld=serial!=int(sceneSerial32)||lastCar!=pick;
 if(newWorld)paintMap();
 lastCar=pick;
 int w=min(768,W/4*4),h=w/4;
 bool resize=bw!=w||bh!=h;
 if(resize){bw=w;bh=h;surface(rear,15,w,h);}
 V p=chart(road(me.s).p);
 glUseProgram(program);
 glUniform3f(uni("navCenter32"),p.x/nw,p.y/nh,me.v);
 bool target=Ghost32::shown();
 V g=target?chart(replay().pos()):V{};
 glUniform3f(uni("navGhost32"),g.x/nw,g.y/nh,target?1.f:0.f);
 // 近处车身不能倒映自己的玻璃，按车头方向看向车尾，漂移或掉头时立即跟上转角。
 if(newWorld||resize||clockT-lastFrame>=1.f/46.f||abs(me.yaw-oldYaw)>.037f||clockT<lastFrame||test){
  lastFrame=clockT;oldYaw=me.yaw;
  auto a=road(me.s);
  V f=a.forward()*cosf(me.yaw)+a.right()*sinf(me.yaw);
  eye=me.pos()+Z*(fleet[me.id].h*.82f)-f*.43f;aim=eye-f*15.f-Z*(.82f+14*me.pitch);
  upwards=Z;baking=true;W=w;H=h;
  look(36.f,0,me.lean*14.f,false,.15f);
  for(int j=num-1;j>0;j--){
   V d=grid[j].pos()-eye;
   if(!grid[j].finished&&d.len()<126.f&&d.dot(f)<1.9f)car(grid[j]);
  }
  if(target)Ghost32::circuit();
  glActiveTexture(GL_TEXTURE15);glBindTexture(GL_TEXTURE_2D,rear);
  glCopyTexSubImage2D(GL_TEXTURE_2D,0,0,0,0,0,w,h);
  baking=false;W=ow;H=oh;eye=oldEye;aim=oldAim;upwards=oldUp;view=oldView;
 }
 glActiveTexture(GL_TEXTURE14);glBindTexture(GL_TEXTURE_2D,nav);
 glActiveTexture(GL_TEXTURE15);glBindTexture(GL_TEXTURE_2D,rear);
 glActiveTexture(GL_TEXTURE0);
}
}
