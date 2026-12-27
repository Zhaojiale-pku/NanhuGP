// 竞技模型以 +Y 为车头，拉力物理用 +X 为车头、+Y 为左。
// 仅在刚体局部转换一次坐标，转向节和卡钳跟随轮心，轮圈单独滚动。
void drawWorks102(const Trace& t,bool shade,V p,float yaw){
 const int id=garage102[showCar102()].garage;
 auto& rig=Works102::rig[id];
 GLint prior=0;glActiveTexture(GL_TEXTURE14);glGetIntegerv(GL_TEXTURE_BINDING_2D,&prior);
 glBindTexture(GL_TEXTURE_2D,Works102::wrap[id]);glActiveTexture(GL_TEXTURE0);
 glUseProgram(program25);glUniform1i(un("group25"),2);glUniform1i(un("workshop25"),1);
 glUniform1i(un("livery32"),boardMode29==int(speedLimit)&&showCar102()==machine102?passport32.finishPaint:0);
 glUniform1f(un("ghost25"),shade);glUniform1f(un("mud25"),a.dirt);glUniform1f(un("stop25"),a.brake+a.hand);
 glBindBuffer(GL_ARRAY_BUFFER,rig.vbo);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,rig.ibo);
 glVertexPointer(3,GL_FLOAT,24,0);glNormalPointer(GL_SHORT,24,(void*)12);
 glTexCoordPointer(2,GL_SHORT,24,(void*)18);glColorPointer(4,GL_UNSIGNED_BYTE,24,(void*)20);
 glEnableClientState(GL_VERTEX_ARRAY);glEnableClientState(GL_NORMAL_ARRAY);
 glEnableClientState(GL_TEXTURE_COORD_ARRAY);glEnableClientState(GL_COLOR_ARRAY);
 const bool wreck=!shade&&wreck28.active;
 glPushMatrix();
 if(wreck){
  auto& b=wreck28;V f=b.front,l=b.left,z=b.up,o=b.center();
  float m[]={f.x,f.y,f.z,0,l.x,l.y,l.z,0,z.x,z.y,z.z,0,o.x,o.y,o.z,1};
  glMultMatrixf(m);glTranslatef(0,0,-.72f);
 }else{
  glTranslatef(p.x,p.y,p.z+.013f);glRotatef(-yaw/D,0,0,1);
 }
 auto frame=[&](int part){
  glPushMatrix();
  if(!wreck){
   glTranslatef(0,0,.451f);glRotatef(-t.pitch/D,0,1,0);glRotatef(t.roll/D,1,0,0);
   glTranslatef(0,0,-.451f);
  }
  glRotatef(-90,0,0,1);
  rig.part(part);if(!part)rig.part(10);
  glPopMatrix();
 };
 frame(0);
 for(int j=0;j<4;j++){
  V center=rig.center[j];float x=center.y,y=-center.x,z=center.z;
  if(!wreck)z+=t.h>.04f?t.pitch*x-.046f:zAt(t.s+x*cosf(t.yaw)+y*sinf(t.yaw),t.x+x*sinf(t.yaw)-y*cosf(t.yaw))-p.z;
  glPushMatrix();glTranslatef(x,y,z);
  if(!wreck&&j>=2)glRotatef(-a.steer*(.072f+.489f/(1+a.v*a.v*.00297f))/D,0,0,1);
  glRotatef(-90,0,0,1);
  glPushMatrix();glTranslatef(-center.x,-center.y,-center.z);rig.part(3+2*j);glPopMatrix();
  glRotatef(-a.spin/D,1,0,0);glTranslatef(-center.x,-center.y,-center.z);
  rig.part(2+2*j);glPopMatrix();
 }
 glPushAttrib(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
 if(!shade){glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glDepthMask(false);}
 frame(1);glPopAttrib();glPopMatrix();
 glDisableClientState(GL_TEXTURE_COORD_ARRAY);glDisableClientState(GL_COLOR_ARRAY);
 glDisableClientState(GL_NORMAL_ARRAY);glDisableClientState(GL_VERTEX_ARRAY);
 glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,0);glBindBuffer(GL_ARRAY_BUFFER,0);
 glUniform1i(un("workshop25"),0);
 glActiveTexture(GL_TEXTURE14);glBindTexture(GL_TEXTURE_2D,prior);glActiveTexture(GL_TEXTURE0);
}
