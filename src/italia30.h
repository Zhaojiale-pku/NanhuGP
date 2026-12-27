// Blender 索引网格，车漆和后盖玻璃独立。四只卡钳跟随转向，不跟随轮辋滚动。
struct Italia30{
 GLuint vbo=0,ibo=0,studioMap=0,reflection=0,history=0;
 int shot=0,accum=0;
 bool clean=false,rotary=false,s8=false;
 array<float,7> prior{};
 int width=0,height0=0;
 void camera(int k,float &yaw,float &height,float &radius){
  shot=k;accum=0;
  const float pose[][3]={{2.41f,1.24f,5.95f},{-.74f,1.65f,6.04f},{1.87f,.52f,5.7f},{.20f,3.15f,5.72f},{-.20f,1.09f,5.44f}};
  yaw=pose[k][0];height=pose[k][1];radius=pose[k][2];
 }
 void resolve(float alpha){
  glUseProgram(0);glDisable(GL_DEPTH_TEST);glEnable(GL_BLEND);
  glEnable(GL_TEXTURE_2D);glBindTexture(GL_TEXTURE_2D,history);
  glMatrixMode(GL_PROJECTION);glLoadIdentity();glMatrixMode(GL_MODELVIEW);glLoadIdentity();
  glColor4f(1,1,1,alpha);glBegin(GL_QUADS);
  glTexCoord2f(0,0);glVertex2f(-1,-1);glTexCoord2f(1,0);glVertex2f(1,-1);
  glTexCoord2f(1,1);glVertex2f(1,1);glTexCoord2f(0,1);glVertex2f(-1,1);glEnd();
  glDisable(GL_TEXTURE_2D);glDisable(GL_BLEND);
 }
 V center[4];int count[11]={};size_t start[11]={};
 int model=-1,legacy=-1;
 void init(const string& filename="italia30.bin",int id=-1){
  model=id;s8=filename=="s8.bin";
  auto b=readFile<unsigned char>(filename);
  if(b.size()<104||memcmp(b.data(),"458S",4)!=0)Guard31::invalid(filename,"索引车身文件格式错误");
  unsigned vs=0,ix=0;
  memcpy(&vs,b.data()+4,4);memcpy(&ix,b.data()+8,4);
  if(!vs||!ix||vs>4000000||ix>12000000||104+24ull*vs+4ull*ix!=b.size())Guard31::invalid(filename,"车身数据截断");
  memcpy(center,b.data()+12,48);memcpy(count,b.data()+60,44);
  size_t sum=0;for(int i=0;i<11;i++){
   if(count[i]<0||count[i]%3!=0)Guard31::invalid(filename,"车辆子网格无效");
   start[i]=4*sum;sum+=count[i];
  }
  if(sum!=ix)Guard31::invalid(filename,"无效索引数量");
  for(V v:center)if(!(abs(v.x)<2.f&&abs(v.y)<3.f&&v.z>.1f&&v.z<.8f))Guard31::invalid(filename,"轮心坐标异常");
  for(size_t j=0;j<ix;j++){
   unsigned v=0;memcpy(&v,b.data()+104+vs*24ull+j*4,4);
   if(v>=vs)Guard31::invalid(filename,"顶点索引越界");
  }
  if(s8)report<<"NANHU S8 / GPU ";else if(rotary)report<<"RX-7 / GPU ";else if(id>=0)report<<"GT "<<id<<" / GPU ";else if(filename.rfind("works-",0)==0)report<<filename<<" / GPU ";else report<<"458 SPIDER / GPU ";
  report<<vs<<" vertices "<<ix/3<<" triangles"<<endl;
  glGenBuffers(1,&vbo);glBindBuffer(GL_ARRAY_BUFFER,vbo);glBufferData(GL_ARRAY_BUFFER,24*vs,b.data()+104,GL_STATIC_DRAW);
  glGenBuffers(1,&ibo);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,ibo);glBufferData(GL_ELEMENT_ARRAY_BUFFER,4*ix,b.data()+104+24*vs,GL_STATIC_DRAW);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,0);glBindBuffer(GL_ARRAY_BUFFER,0);
  static GLuint sharedMap=0;
  if(!sharedMap){
  auto lightMap=readFile<char>("softbox30.bin");
  if(lightMap.size()!=1024*512*6)throw runtime_error("studio hdr");
  sharedMap=tex(13,1024,512,GL_RGB,GL_HALF_FLOAT,GL_RGB16F,lightMap.data(),true);
  }
  studioMap=sharedMap;
  glGenTextures(1,&reflection);glGenTextures(1,&history);
  glUseProgram(program);glUniform1i(uni("lab30"),13);glUniform1i(uni("reflection30"),14);
  glUseProgram(0);glActiveTexture(GL_TEXTURE0);
 }
 void part(int id){glDrawElements(GL_TRIANGLES,count[id],GL_UNSIGNED_INT,(void*)start[id]);}
 void drawCar(const Driver& d,bool studio=false){
  if(studio&&legacy>=0){
   Driver car;car.id=legacy;car.color=d.color;
   if(Works102::has(legacy))Works102::draw(car,true);else if(isRallyRoad(legacy))Rally::circuit101(car,true);else drawClassic33(car,true);
   return;
  }
  glUniform1i(uni("italia30"),studio?2:1);
  if(rotary){
   int hour=activeHour();
   bool raised=hour==0||hour>=4||activeSky()==2||activeSky()==5;
   glUniform1f(uni("popAngle101"),raised?.43633f:0.f);
  }
#ifdef CHIJING_RETAIL
  bool driverSeat=model>=0&&!studio&& &d==&me&&phase!=Menu&&cam==3&&!keys['B']&&!pad.held(XINPUT_GAMEPAD_LEFT_SHOULDER)&&!archivePlay&&!parade23.on();
  glUniform1i(uni("cockpit32"),driverSeat);
  // 各车匹配其建模坐标。方向盘、表针以各自转轴动画，轮胎滑角不会传给针盘。
  static constexpr V pivot[]={{-.336f,.092f,.716f},{-.357f,.109f,.802f},{-.336f,.178f,.814f},{-.333f,.262f,.637f},{-.358f,.203f,1.f},{0,.265f,.562f}};
  static constexpr float meters[][4]={{-.336f,-.221f,.224901f,.761823f},{-.489f,-.225f,.206118f,.854188f},{-.429f,-.243f,.294901f,.884823f},{-.333f,-.218f,.381901f,.663823f},{-.490f,-.226f,.293118f,1.059188f},{-.143f,.143f,.399634f,.658913f}};
  const int i=clamp(model,0,gtCount-1);V a=pivot[i];auto& m=meters[i];
  glUniform3f(uni("wheel32"),a.x,a.y,a.z);glUniform3f(uni("shaft32"),0,model<0?0:-1,i==2||i==4?.287f:.213f);
  glUniform3f(uni("instrument32"),m[0],m[2],m[3]);glUniform3f(uni("instrumentAlt32"),m[1],m[2],m[3]);
  float response=studio?0.f:clamp(-d.steer*1.38f+sinf(2*d.bodyYaw)*1.6f*abs(d.drift),-1.75f,1.75f);
  float tach=studio?0.f:&d==&me?sat(rev*cars[d.id].rpm/9000.f):sat(.14f+abs(d.v)*.0091f);
  glUniform3f(uni("angles32"),studio?0:-4.712389f*sat(abs(d.v)*.01f),-4.712389f*tach,response);
#endif
  glBindBuffer(GL_ARRAY_BUFFER,vbo);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,ibo);
  glVertexPointer(3,GL_FLOAT,24,0);glNormalPointer(GL_SHORT,24,(void*)12);
  glTexCoordPointer(2,GL_SHORT,24,(void*)18);glColorPointer(4,GL_UNSIGNED_BYTE,24,(void*)20);
  glEnableClientState(GL_VERTEX_ARRAY);glEnableClientState(GL_NORMAL_ARRAY);
  glEnableClientState(GL_TEXTURE_COORD_ARRAY);glEnableClientState(GL_COLOR_ARRAY);
  glPushMatrix();glTranslatef(0,0,d.compression*.52f);glRotatef(d.tilt/D,1,0,0);
  part(0);
#ifdef CHIJING_RETAIL
  if(driverSeat&&Bind31::cfg.gloves)Gloves32::draw(i,response,vbo,ibo);
#endif
  if(!studio&&phase!=Menu&&count[10]&&!(retail31&& &d==&me&&cam==3&&!keys['B']&&!pad.held(XINPUT_GAMEPAD_LEFT_SHOULDER)&&!archivePlay&&!parade23.on())){
   glUniform1i(uni("pilot32"),1);part(10);glUniform1i(uni("pilot32"),0);
  }
  glPopMatrix();
  for(int j=0;j<4;++j){
   V a=center[j];glPushMatrix();
   glTranslatef(a.x,a.y,a.z);
   if(j>=2)glRotatef(clamp(-d.steer*15.f+sinf(2*d.bodyYaw)*33.f*abs(d.drift),-31.f,31.f),0,0,1);
   glPushMatrix();glTranslatef(-a.x,-a.y,-a.z);part(3+j*2);glPopMatrix();
   glRotatef(-d.spin/D,1,0,0);glTranslatef(-a.x,-a.y,-a.z);part(2+j*2);glPopMatrix();
  }
  GLboolean blend=glIsEnabled(GL_BLEND);
  if(!blend)glEnable(GL_BLEND);
  glPushMatrix();glTranslatef(0,0,d.compression*.52f);glRotatef(d.tilt/D,1,0,0);
  part(1);glPopMatrix();
  if(!blend)glDisable(GL_BLEND);
  glDisableClientState(GL_VERTEX_ARRAY);glDisableClientState(GL_NORMAL_ARRAY);
  glDisableClientState(GL_TEXTURE_COORD_ARRAY);glDisableClientState(GL_COLOR_ARRAY);
  glBindBuffer(GL_ARRAY_BUFFER,0);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,0);
  glUniform1i(uni("italia30"),0);
 }
 // 车展摄影棚。先从镜像机位画出真实车底，再叠加地面粗糙反射与四处胎印接触阴影。
 void photo(float yaw,float height,float distance,float titleOffset=0){
  glUseProgram(program);mode(0);
  glUniform1i(uni("climate"),raceWeather());glUniform1i(uni("terrain"),0);
  glUniform1i(uni("carShell"),0);glUniform1i(uni("mirrored"),0);
  glUniform3f(uni("screen"),W,H,0);
  int id=legacy>=0?legacy:rotary?0:s8?nanhuS8:model>=0?gt(model):ferrari458;
  carFinish101(id,{0,0,0});
  V wheels[]={wheelContact101(id,0),wheelContact101(id,1)};
  glUniform3fv(uni("axles101"),2,&wheels[0].x);
  glUniform1i(uni("trophyPaint"),me.color==paints[5]);
  glUniform1f(uni("ghostAlpha"),0);glUniform1f(uni("brake"),0);
  glUniform3f(uni("coat"),(me.color>>16)/255.f,((me.color>>8)&255)/255.f,(me.color&255)/255.f);
  glActiveTexture(GL_TEXTURE13);glBindTexture(GL_TEXTURE_2D,studioMap);
  glActiveTexture(GL_TEXTURE14);glBindTexture(GL_TEXTURE_2D,reflection);
  if(width!=W||height0!=H){
   width=W;height0=H;accum=0;
   glActiveTexture(GL_TEXTURE0);glBindTexture(GL_TEXTURE_2D,history);
   glTexImage2D(GL_TEXTURE_2D,0,GL_RGB8,W,H,0,GL_RGB,GL_UNSIGNED_BYTE,nullptr);
   glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
   glActiveTexture(GL_TEXTURE14);
   glTexImage2D(GL_TEXTURE_2D,0,GL_RGB8,W,H,0,GL_RGB,GL_UNSIGNED_BYTE,nullptr);
   glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR_MIPMAP_LINEAR);
   glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
   glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
   glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
   glGenerateMipmap(GL_TEXTURE_2D);
  }
  glActiveTexture(GL_TEXTURE0);glViewport(0,0,W,H);glEnable(GL_DEPTH_TEST);glDepthMask(true);
  glDisable(GL_BLEND);glDisable(GL_CULL_FACE);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
  // 相机停下后分十二帧积累亚像素细节。移动、换色或换灯时丢弃旧投影。
  array<float,7> now={yaw,height,distance,float(me.color),float(shot),float(raceWeather()),titleOffset};
  if(prior!=now){prior=now;accum=0;}
  if(accum>=12){resolve(1);return;}
  const V targets[]={{0,0,.63f},{0,0,.63f},{.94f,1.16f,.39f},{0,-1.24f,.89f},{-.285f,.44f,.758f}};
  V target=targets[shot];
  if(legacy>=0){
   auto& shape=fleet[legacy];
   target.z=shape.h*.48f;
   if(shot==2)target={wheels[1].x+wheels[1].z*.42f,wheels[1].y,shape.r};
   // 勒芒车尾翼端板超出常规车身，给完整车身预留环绕时的边距。
   if(legacy==16&&shot<2&&!titleOffset)distance*=1.091f;
   if(shot==3)target={0,-shape.L+.22f,shape.h*.48f};
   if(shot==4)target={0,0,shape.h*.43f};
   if(shot<2&&shape.h>1.6f)height+=.24f;
  }
#ifdef CHIJING_RETAIL
  if(model>=0){
   if(shot<2)target.z=fleet[id].h*.477f;
   if(shot==2){target=center[3];target.x=abs(target.x)+fleet[id].tyre*.43f;target.y=max(center[3].y,center[2].y);}
   if(shot==3)target={0,-fleet[id].L+.34f,fleet[id].h*.51f};
  }
#endif
  float factor[]={1,1,.219f,.155f,.145f};
  distance*=legacy>=0&&shot==4?.58f:factor[shot];
  if(legacy>=0&&shot==4)height+=5.25f;
  // 座舱机位的相机放在座椅前，环绕限于驾驶员能转头的范围。
  if(legacy<0&&shot==4){distance=clamp(distance,.50f,.785f);yaw=clamp(yaw,-.47f,.64f);height=clamp(height,.99f,1.215f);}
  for(int k:{-1,1}){
   eye={target.x+distance*sinf(yaw),target.y-distance*cosf(yaw),k*height};
   aim={target.x,target.y,k*target.z};
#ifdef CHIJING_RETAIL
   if(model>=0&&shot==4){
    V p=seatPoint32(model);
    eye=p+V{0,0,(height-1.10f)*.32f};
    aim=eye+V{.044f+sinf(yaw)*.67f,1,-.245f};
    eye.z*=k;aim.z*=k;
   }
#endif
   view=(aim-eye).unit();V r=view.cross(Z).unit(),u=r.cross(view);
   glMatrixMode(GL_PROJECTION);glLoadIdentity();
   if(titleOffset)glTranslatef(titleOffset/max(1.f,W/(1.777778f*H)),0,0);
   if(accum)glTranslatef((2*((accum*5)%12+.5f)/12-1)/W,(2*(accum+.5f)/12-1)/H,0.f);
   float w=.0235f*max(1.f,W/(1.95f*H)),h=w*H/W;float nearPlane=shot==4?.195f:.05f;
#ifdef CHIJING_RETAIL
   if(model>=0&&shot==4){nearPlane=.035f;h=.05f*tanf(31*D);w=h*W/H;}
#endif
   w*=nearPlane/.05f;h*=nearPlane/.05f;glFrustum(-w,w,-h,h,nearPlane,100);
   float m[]={r.x,u.x,-view.x,0,r.y,u.y,-view.y,0,r.z,u.z,-view.z,0,-eye.dot(r),-eye.dot(u),eye.dot(view),1};
   glMultMatrixf(m);glMatrixMode(GL_MODELVIEW);glLoadIdentity();
   glUniform3f(uni("eye"),eye.x,eye.y,eye.z);
   glClearColor(.03,.04,.055,1);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
   if(k>0){
    glUniform1i(uni("italia30"),3);
    glBegin(GL_QUADS);glVertex3f(-50,-50,-.002f);glVertex3f(50,-50,-.002f);glVertex3f(50,50,-.002f);glVertex3f(-50,50,-.002f);glEnd();
   }
   glUniform1i(uni("prototype21"),id==16&&me.color==cars[16].paint);
   drawCar(me,true);
   if(k<0){
    glActiveTexture(GL_TEXTURE14);glCopyTexSubImage2D(GL_TEXTURE_2D,0,0,0,0,0,W,H);
    glGenerateMipmap(GL_TEXTURE_2D);glActiveTexture(GL_TEXTURE0);
   }
  }
  if(accum)resolve(float(accum)/(accum+1));
  glUseProgram(0);glBindTexture(GL_TEXTURE_2D,history);glCopyTexSubImage2D(GL_TEXTURE_2D,0,0,0,0,0,W,H);accum++;
 }
} italia30;
