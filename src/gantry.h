// 双面龙门架。只绘制玩家接近的一面，牌上字向独立于车身漂移姿态。
int roadMessage(int m,int dir){
 for(int t=4;t<=144;t+=4){
  int k=wrap(m+t*dir);
  if(k<=3)return 5;
  if(inGap(k))return 0;
  if(inTunnel(k)&&course<20)return 1;
  if(abs(route[k].curve)>.032f)return 2;
  if(!course)for(int x:jumps)if(abs(k-x)<3)return 0;
 }
 return 3;
}
void drawGantries(){
 if(!showLights||phase==Menu)return;
 static GLuint sets[2]={};auto&letters=sets[onStage33()];
 glUseProgram(0);glActiveTexture(GL_TEXTURE0);
 if(!letters)letters=tex(0,2048,2048,GL_ALPHA,GL_UNSIGNED_BYTE,GL_ALPHA8,readFile<char>(onStage33()?"sea-gantry.bin":"gantry.bin").data(),true);
 glBindTexture(GL_TEXTURE_2D,letters);glDisable(GL_TEXTURE_2D);
 bool night=raceWeather()==3;
 auto ink=terminal();
 for(auto g:gantries){
  auto &r=route[g.meter];
  if((r.p-eye).len()>276||(r.p-eye).dot(view)<-12)continue;
  int dir=(r.p-eye).dot(r.forward())>=0?1:-1;
  V axis=r.forward()*dir;
  auto at=[&](float x,float z,float out){return r.pos(x*dir,z)-axis*out;};
  float distance=remainderf(g.meter-me.s,float(N))*dir;
  float limit=clamp(104.f+abs(me.v)*1.09f,110.f,263.f);
  float live=elapsed-lastMovement<1.55f?sat((limit-distance)/25.f)*sat((distance+10.f)/9):0.f;
  auto face=[&](float x,float y,float w,float h,float z,int tint){
   color(tint);vertex(at(x,y,z));vertex(at(x+w,y,z));vertex(at(x+w,y+h,z));vertex(at(x,y+h,z));
  };
  auto beam=[&](float x,float y,float w,float h,float z,int tint){
   face(x,y,w,h,z,tint);
   for(float edge:{x,x+w}){
    color(night?0x162330:0x52616b);
    vertex(at(edge,y,z));vertex(at(edge,y,-z));vertex(at(edge,y+h,-z));vertex(at(edge,y+h,z));
   }
   color(night?0x111923:0x394956);
   vertex(at(x,y,z));vertex(at(x,y,-z));vertex(at(x+w,y,-z));vertex(at(x+w,y,z));
  };
  glBegin(GL_QUADS);
  for(int sign:{-1,1}){
   float x=sign*7.72f;
   beam(x-.225f,.05f,.45f,8.56f,.38f,night?0x425264:0x8899a1);
   beam(x-.4f,.04f,.8f,1.63f,.55f,0x404854);
   for(int j=0;j<4;j++)face(x-.23f,1.68f+.24f*j,.46f,.096f,.405f,0xf3b950);
  }
  for(float y:{5.36f,8.12f})beam(-8.02f,y,16.04f,.39f,.34f,night?0x55687a:0x7a8e94);
  // 切角边框、终端光标和进度刻度。细节与字形分层，扫光不穿过正文。
  beam(-7.5f,5.42f,15.f,3.45f,.55f,night?0x253040:0x495c69);
  face(-7.39f,5.51f,14.78f,3.27f,.60f,0x050d18);
  int lit=inkMix(0x34465a,ink.main,live),hot=inkMix(0x435262,ink.speed,live);
  auto bar=[&](float x,float y,float w,float h,float tilt,int c){
   color(c);vertex(at(x,y,.698f));vertex(at(x+w,y,.698f));
   vertex(at(x+w+tilt,y+h,.698f));vertex(at(x+tilt,y+h,.698f));
  };
  face(-7.26f,8.63f,14.52f,.054f,.652f,ink.edge);
  for(int hand:{1,-1}){
   float x=hand<0?-7.32f:7.24f;
   face(x,5.63f,.08f,2.99f,.664f,lit);
   for(float z:{5.58f,8.62f})face(hand<0?-7.32f:6.42f,z,.9f,.08f,.675f,lit);
  }
  // 两个箭头在接近车辆时依次向前推进，保留中间视野。
  for(int n=0;n<2;n++){
   float x=-7.06f+n*.77f;
   int c=n==0?ink.edge:lit;
   bar(x,6.57f,.26f,.56f,.46f,c);bar(x+.46f,7.13f,.26f,.56f,-.46f,c);
  }
  bar(1.73f,5.85f,.042f,2.53f,.016f,ink.edge);
  for(int j=0;j<3;j++)bar(.78f+j*.262f,5.76f,.16f,.67f,.22f,lit);
  float approach=live*sat(1-distance/limit);
  for(int j=0;j<21;j++)bar(2.23f+.228f*j,5.76f,.15f,.16f,.049f,j<21*approach?hot:ink.edge);
  if(g.salute){
   float a=live*sat(1.f-distance/min(105.f,.54f*abs(me.v)+35.f));
   for(int side:{-1,1})for(int j=0;j<15;j++)
    face(side*(7.15f-j*.486f)-.19f,5.37f,.38f,.082f,.604f,j<a*15?hot:0x263648);
  }
  glEnd();
  glUseProgram(program);mode(33);glEnable(GL_TEXTURE_2D);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glDepthMask(false);
  glBegin(GL_QUADS);
  auto label=[&](float x,float y,float w,float h,float u,float v,float tw,float th,int ink,float opacity){
   color(ink,opacity);
   auto pt=[&](float a,float b){glTexCoord2f((u+a*tw)/2048,(v+(1-b)*th)/2048);vertex(at(x+a*w,y+b*h,.766f));};
   pt(0,0);pt(1,0);pt(1,1);pt(0,1);
  };
  int id=live>0?roadMessage(g.meter,dir):4;
  label(-5.23f,6.66f,6.67f,1.81f,0,id*256,1024,256,inkMix(ink.main,0xf2ffff,.33f),.54f+.44f*live);
  float width[]={4.5f,3.72f,3.09f,3.47f,4.92f,3.56f};
  label(-5.14f,5.89f,width[id],.53f,1024,id*256,1024,256,ink.code,.46f+.54f*live);
  string speed=live>0?to_string(speedKmh(me.v)):"---";
  float w=min(1.21f,3.65f/speed.size());
  for(int j=0;j<int(speed.size());j++){
   int i=speed[j]=='-'?10:speed[j]-'0';
   label(3.97f+w*(j-speed.size()*.5f),6.18f,w,2.26f,8+160*i,1544,160,240,ink.speed,.35f+.65f*live);
  }
  label(5.92f,6.24f,1.06f,.47f,0,1792,512,256,ink.code,.33f+.67f*live);
  glEnd();glDisable(GL_TEXTURE_2D);glDisable(GL_BLEND);glDepthMask(true);glUseProgram(0);
 }
 glBindTexture(GL_TEXTURE_2D,signs);glUseProgram(program);mode(0);
}
